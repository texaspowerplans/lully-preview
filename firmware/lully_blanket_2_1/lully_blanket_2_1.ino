/*
  Lully blanket firmware 2.1 (goes with the Lully 2.0 app). Older versions are kept in firmware/lully_blanket_2_0
  and firmware/v1_phone_frames.

  New in 2.1: the blanket can store a light show (the Showcase) and play it all by itself, with no phone needed.
  Save it from the app (Settings > Blanket show), then press "Play on blanket" in the app, or just press the BOOT
  button on the ESP32 once. Hold BOOT for 3 seconds to reset Wi-Fi, as before.

  What's new in 2.0: the blanket draws the fast parts of every scene itself, about 100 times a second.
    - The phone still decides the scene and sends the slow background picture about 10 times a second.
      The board now moves smoothly between those pictures (no more steppy, laggy motion).
    - Flicker (fire), twinkle (stars), rain, snow, fireflies, sparkles, lightning, flashes and bursts are drawn
      right here on the board from short instructions, so they're fast and crisp.
    - Smoother dimming at the very low end (temporal dithering), color balance and a white limit, all on the board.
  It still understands the old app's messages, so the Lully 1 app keeps working with it.

  Arduino IDE setup (once):
    1. Boards Manager: install "esp32 by Espressif Systems". Board: "ESP32 Dev Module".
    2. Library Manager: install "FastLED" (by Daniel Garcia), "WiFiManager" (by tzapu), "PubSubClient" (by Nick O'Leary).
    3. Plug in the ESP32 with a USB data cable, pick its port, click Upload.

  Wi-Fi: at power-up the strip glows dim WHITE for 4 s (press BOOT then to reset Wi-Fi), then dim BLUE while it
  joins the saved Wi-Fi. If none is found it opens a network called "Lully-setup" (password: lullylight; strip
  CYAN). Join it, open 192.168.4.1, pick your Wi-Fi, note the pairing code and type it into the app.
  PURPLE = reaching the relay, WARM = online and waiting for the app.
*/
#include <FastLED.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <PubSubClient.h>
#include <Preferences.h>
#include <LittleFS.h>

// ---------- your blanket ----------
#define DATA_PIN       13          // data wire -> GPIO 13 through a 220-330 ohm resistor
#define LED_COUNT      200         // total LEDs on the chained string(s)
#define LED_TYPE       WS2812B     // BTF 12V pebble strings use WS2812B
#define COLOR_ORDER    RGB         // these 12V pebbles take red, green, blue in that order
#define LED_WATTS      0.1f        // power of ONE LED at full white (12V pebbles: 0.1 W; 5V strip LEDs: about 0.3 W)
#define POWER_BUDGET_W 20.0f       // most watts the LEDs may use. 12V 2A: 20. 12V 3A: 30. 12V 5A: 50
// -----------------------------------
#define FW_VERSION "2.1"

#define FRAME_COLS 16              // very old app versions send a 16 x 20 picture (960 bytes)
#define FRAME_ROWS 20
#define FRAME_BYTES (FRAME_COLS * FRAME_ROWS * 3)
#define RAW_BYTES (2 + LED_COUNT * 3)   // "RW" + one RGB triple per LED, in string order
#define MAP_BYTES (2 + LED_COUNT * 2)   // "MP" + x,y (0-255) for every LED

CRGB leds[LED_COUNT];
float prevB[LED_COUNT * 3], nextB[LED_COUNT * 3], base[LED_COUNT * 3], col[LED_COUNT * 3], dErr[LED_COUNT * 3];
float px[LED_COUNT], py[LED_COUNT], fn[LED_COUNT], fnT[LED_COUNT], spk[LED_COUNT];
uint32_t baseAt = 0, baseGap = 100;

const char* BROKER = "broker.emqx.io";   // free public MQTT relay (the app connects to the same one)
const int   PORT   = 1883;

WiFiClient net;
PubSubClient mqtt(net);
Preferences prefs;
char code[33] = "", topic[64], statusTopic[64], replyTopic[64];
uint32_t lastMsgMs = 0, lastFrameMs = 0, testUntil = 0, dbgFrames = 0, dbgMsgs = 0, dbgShows = 0;
uint8_t spacing = 1;
bool powerOff = false, instant = false;
float gainR = 1, gainG = 1, gainB = 1, whiteCap = 765;   // color balance and the most r+g+b any one LED may use

// ---- the animations the board draws itself (set by the app's "AM" message) ----
struct Ambient { float flick, twinkle, rain, snow, flies, sparkle; float twC[3], rainC[3]; } am = {0};
struct Drop { float x, y, v; bool on; } drops[24], flakes[16], flies[8];
float flashA = 0, flashTau = .18f, flashC[3] = {0};
struct Bolt { float x0, life; uint8_t seed; } bolt = {0, 0, 0};
struct Burst { float x, y, r, dur, age, c[3]; bool on; } bursts[6];

static inline float frand() { return (esp_random() & 0xFFFF) / 65535.0f; }
static inline float hash01(uint32_t n) { n = (n << 13) ^ n; return ((n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff) / 2147483647.0f; }

void statusColor(CRGB c) { fill_solid(leds, LED_COUNT, c); FastLED.show(); }

void defaultMap() {   // until the app sends the calibrated map: 14 up-and-down legs from the top-left
  for (int i = 0; i < LED_COUNT; i++) {
    float t = (i + .5f) * 14 / LED_COUNT; int c = min(13, (int)t); float f = t - c;
    px[i] = t / 14; py[i] = (c & 1) ? 1 - f : f;
  }
}

// ---- the stored light show ----
// File /show.bin: "LS1", fps, frames (2 bytes), events (2 bytes), then frames x (LED_COUNT*3) background pictures,
// then events x 24 bytes: time in ms (4 bytes), length (1 byte), the message itself (up to 19 bytes).
#define CHUNK 1000
#define MAX_CHUNKS 600
bool upHave[MAX_CHUNKS]; uint16_t upChunks = 0; uint32_t upTotal = 0;
bool playing = false, playLoop = false, fromShow = false; uint32_t playStart = 0; uint8_t showFps = 4;
uint16_t showFrames = 0, showEvents = 0, nextFrame = 0, nextEvent = 0; File showFile;
void onMessage(char* t, byte* p, unsigned int len);
void reply(const char* s) { mqtt.publish(replyTopic, s); }
bool openShow() {
  if (showFile) showFile.close();
  showFile = LittleFS.open("/show.bin", "r"); if (!showFile) return false;
  uint8_t h[8]; if (showFile.read(h, 8) != 8 || h[0] != 'L' || h[1] != 'S' || h[2] != '1') { showFile.close(); return false; }
  showFps = max(1, (int)h[3]); showFrames = h[4] | (h[5] << 8); showEvents = h[6] | (h[7] << 8); return showFrames > 0;
}
void startShow(uint8_t delaySec, bool loopIt) {
  if (!openShow()) { reply("noshow"); Serial.println("No show saved yet"); return; }
  am = Ambient{0}; flashA = 0; bolt.life = 0;
  playing = true; playLoop = loopIt; playStart = millis() + delaySec * 1000UL; nextFrame = 0; nextEvent = 0; powerOff = false;
  for (int i = 0; i < LED_COUNT * 3; i++) prevB[i] = nextB[i] = base[i];
  if (lastFrameMs == 0) lastFrameMs = 1;
  reply("playing"); Serial.printf("Playing the saved show in %d s (%d pictures, %d moments)\n", delaySec, showFrames, showEvents);
}
void stopShow() { playing = false; if (showFile) showFile.close(); am = Ambient{0}; for (int i = 0; i < LED_COUNT * 3; i++) prevB[i] = base[i], nextB[i] = 0; baseAt = millis(); baseGap = 1500; }
void showTick(uint32_t now) {
  if (now < playStart) { for (int i = 0; i < LED_COUNT * 3; i++) prevB[i] = nextB[i] = 0; return; }   // dark countdown
  uint32_t t = now - playStart, period = 1000 / showFps;
  while (nextFrame < showFrames && t >= nextFrame * period) {
    uint8_t px3[LED_COUNT * 3];
    showFile.seek(8 + (uint32_t)nextFrame * LED_COUNT * 3); showFile.read(px3, LED_COUNT * 3);
    for (int i = 0; i < LED_COUNT * 3; i++) { prevB[i] = base[i]; nextB[i] = px3[i]; }
    baseAt = now; baseGap = period; instant = false; nextFrame++;
  }
  while (nextEvent < showEvents) {
    uint8_t rec[24]; showFile.seek(8 + (uint32_t)showFrames * LED_COUNT * 3 + (uint32_t)nextEvent * 24); showFile.read(rec, 24);
    uint32_t et = rec[0] | (rec[1] << 8) | (rec[2] << 16) | ((uint32_t)rec[3] << 24);
    if (et > t) break;
    fromShow = true; onMessage(nullptr, rec + 5, min(19, (int)rec[4])); fromShow = false; nextEvent++;
  }
  if (nextFrame >= showFrames && t > showFrames * period + 1500) {
    if (playLoop) { nextFrame = 0; nextEvent = 0; playStart = now; } else { stopShow(); reply("done"); }
  }
}

void onMessage(char* t, byte* p, unsigned int len) {
  if (!fromShow) { dbgMsgs++; lastMsgMs = millis(); }
  // show controls and upload
  if (len >= 2 && p[0] == 'S') {
    if (p[1] == 'B' && len == 12) {                                       // begin upload: total bytes (4)
      upTotal = p[2] | (p[3] << 8) | (p[4] << 16) | ((uint32_t)p[5] << 24);
      upChunks = (upTotal + CHUNK - 1) / CHUNK;
      if (upChunks > MAX_CHUNKS || upTotal > LittleFS.totalBytes() - 16384) { reply("toobig"); return; }
      if (playing) stopShow();
      File f = LittleFS.open("/show.tmp", "w"); uint8_t z[256] = {0};
      for (uint32_t k = 0; k < upTotal; k += 256) f.write(z, min<uint32_t>(256, upTotal - k));
      f.close(); memset(upHave, 0, sizeof(upHave)); reply("ready"); Serial.printf("Receiving a show: %u bytes\n", upTotal); return;
    }
    if (p[1] == 'C' && len > 4) {                                         // a chunk: index (2) + data
      uint16_t idx = p[2] | (p[3] << 8); if (idx >= upChunks) return;
      File f = LittleFS.open("/show.tmp", "r+"); if (!f) return;
      f.seek((uint32_t)idx * CHUNK); f.write(p + 4, len - 4); f.close(); upHave[idx] = true; return;
    }
    if (p[1] == 'E') {                                                    // end: list what's missing, or save
      char msg[220] = "need"; int n = 0, missing = 0;
      for (int k = 0; k < upChunks; k++) if (!upHave[k]) { missing++; if (n < 40) { snprintf(msg + strlen(msg), sizeof(msg) - strlen(msg), " %d", k); n++; } }
      if (missing) { reply(msg); return; }
      LittleFS.remove("/show.bin"); LittleFS.rename("/show.tmp", "/show.bin");
      reply(openShow() ? "saved" : "bad"); if (showFile) showFile.close(); Serial.println("Show saved"); return;
    }
    if (p[1] == 'P' && len == 4) { startShow(p[2], p[3] == 1); return; } // play: delay seconds, loop
    if (p[1] == 'S' && len == 2) { if (playing) { stopShow(); reply("stopped"); } return; }
    if (p[1] == 'Q' && len == 2) { reply(LittleFS.exists("/show.bin") && openShow() ? "hasshow" : "noshow"); if (showFile && !playing) showFile.close(); return; }
  }
  // while the saved show plays, it alone drives the lights (power and test still work)
  if (playing && !fromShow && !(len == 3 && p[0] == 'p') && !(len == 4 && memcmp(p, "test", 4) == 0)) return;
  if (len == RAW_BYTES && p[0] == 'R' && (p[1] == 'W' || p[1] == 'I')) {   // background picture: one RGB per LED
    uint32_t now = millis();
    for (int i = 0; i < LED_COUNT * 3; i++) prevB[i] = base[i];          // move on smoothly from wherever we are now
    for (int i = 0; i < LED_COUNT * 3; i++) nextB[i] = p[2 + i];
    instant = p[1] == 'I';
    baseGap = constrain((int)(now - baseAt), 50, 400); baseAt = now; lastFrameMs = now; dbgFrames++;
  } else if (len == MAP_BYTES && p[0] == 'M' && p[1] == 'P') {           // where every LED sits (from the app's calibration)
    for (int i = 0; i < LED_COUNT; i++) { px[i] = p[2 + i * 2] / 255.0f; py[i] = p[3 + i * 2] / 255.0f; }
    prefs.putBytes("map", p + 2, LED_COUNT * 2);
  } else if (len == 18 && p[0] == 'A' && p[1] == 'M') {                  // what to animate right now
    am.flick = p[2] / 255.0f; am.twinkle = p[3] / 255.0f; am.rain = p[4] / 255.0f; am.snow = p[5] / 255.0f;
    am.flies = p[6] / 255.0f; am.sparkle = p[7] / 255.0f;
    for (int c = 0; c < 3; c++) { am.twC[c] = p[8 + c]; am.rainC[c] = p[11 + c]; }
  } else if (len == 12 && p[0] == 'E' && p[1] == 'V') {                  // one-off moments
    uint8_t type = p[2]; float x = p[3] / 255.0f, y = p[4] / 255.0f, a = p[8] / 255.0f;
    if (type == 1) { for (int c = 0; c < 3; c++) flashC[c] = p[5 + c]; flashA = max(flashA, a); flashTau = max(.05f, p[10] / 100.0f); }
    else if (type == 2) { bolt.x0 = x; bolt.life = a; bolt.seed = esp_random(); for (int c = 0; c < 3; c++) flashC[c] = 230; flashA = max(flashA, a * .5f); flashTau = .2f; }
    else if (type == 3) { for (auto& b : bursts) if (!b.on) { b.on = true; b.x = x; b.y = y; b.r = max(.05f, p[9] / 100.0f); b.dur = max(.2f, p[10] / 50.0f); b.age = 0; for (int c = 0; c < 3; c++) b.c[c] = p[5 + c] * a; break; } }
    else if (type == 4) { int n = max(1, (int)p[9]); for (int k = 0; k < n; k++) spk[esp_random() % LED_COUNT] = 1; }
  } else if (len == 5 && p[0] == 'C' && p[1] == 'B') {                   // color balance (128 = unchanged)
    gainR = p[2] / 128.0f; gainG = p[3] / 128.0f; gainB = p[4] / 128.0f;
    prefs.putUChar("gr", p[2]); prefs.putUChar("gg", p[3]); prefs.putUChar("gb", p[4]);
  } else if (len == 3 && p[0] == 'W' && p[1] == 'C') {                   // white limit: most r+g+b per LED, sent as value/3
    whiteCap = p[2] * 3.0f; prefs.putUChar("wc", p[2]);
  } else if (len == FRAME_BYTES) {                                        // very old app: 16x20 picture on a simple snake
    const int rows = 14, per = (LED_COUNT + rows - 1) / rows;
    for (int i = 0; i < LED_COUNT * 3; i++) prevB[i] = base[i];
    for (int i = 0; i < LED_COUNT; i++) {
      int r = i / per, c = i % per; if (r & 1) c = per - 1 - c;
      int fx = c * FRAME_COLS / per, fy = r * FRAME_ROWS / rows, s = (fy * FRAME_COLS + fx) * 3;
      nextB[i * 3] = p[s]; nextB[i * 3 + 1] = p[s + 1]; nextB[i * 3 + 2] = p[s + 2];
    }
    baseAt = millis(); baseGap = 100; instant = false; lastFrameMs = millis();
  } else if (len == 3 && p[0] == 's' && p[1] == 'p') {                    // spacing preview: light only every Nth LED
    uint8_t ns = max<int>(1, p[2]); if (ns != spacing) { spacing = ns; prefs.putUChar("spacing", spacing); }
  } else if (len == 3 && p[0] == 'p' && p[1] == 'w') {                    // power: "pw0" off, "pw1" on
    powerOff = p[2] == '0';
  } else if (len == 4 && memcmp(p, "test", 4) == 0) {
    testUntil = millis() + 15000;
  }
}

void connectMqtt() {
  while (!mqtt.connected()) {
    String id = "lully-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    if (mqtt.connect(id.c_str(), statusTopic, 0, true, "offline")) {
      mqtt.subscribe(topic); mqtt.publish(statusTopic, "online " FW_VERSION, true); snprintf(replyTopic, sizeof(replyTopic), "lully/%s/reply", code);   // the app reads the version from this
      Serial.printf("Relay connected, listening on %s\n", topic);
      if (lastFrameMs == 0) statusColor(CRGB(40, 18, 6));
    } else { Serial.println("Relay not reachable, retrying..."); delay(2000); }
  }
}

void setup() {
  Serial.begin(115200);
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, LED_COUNT);
  FastLED.setBrightness(255);
  FastLED.setDither(DISABLE_DITHER);       // we do our own, finer dithering below
  pinMode(0, INPUT_PULLUP);

  prefs.begin("lully", false);
  if (!LittleFS.begin(true)) Serial.println("Storage not available (the saved show will not work)");
  spacing = prefs.getUChar("spacing", 1);
  gainR = prefs.getUChar("gr", 128) / 128.0f; gainG = prefs.getUChar("gg", 128) / 128.0f; gainB = prefs.getUChar("gb", 128) / 128.0f;
  whiteCap = prefs.getUChar("wc", 255) * 3.0f;
  defaultMap();
  uint8_t mp[LED_COUNT * 2];
  if (prefs.getBytes("map", mp, sizeof(mp)) == sizeof(mp)) for (int i = 0; i < LED_COUNT; i++) { px[i] = mp[i * 2] / 255.0f; py[i] = mp[i * 2 + 1] / 255.0f; }
  for (auto& d : drops) { d.x = frand(); d.y = frand(); d.v = .7f + .5f * frand(); }
  for (auto& d : flakes) { d.x = frand(); d.y = frand(); d.v = .06f + .06f * frand(); }
  for (auto& d : flies) { d.x = frand(); d.y = frand(); d.v = frand() * 6.28f; }

  String saved = prefs.getString("code", "");
  if (saved.length() == 0) {
    const char* al = "abcdefghjkmnpqrstuvwxyz23456789"; saved = "lully-";
    for (int i = 0; i < 8; i++) saved += al[esp_random() % 31];
  }
  saved.toCharArray(code, sizeof(code));

  WiFiManager wm;
  WiFiManagerParameter pcode("code", "Pairing code (type this into the app)", code, 32);
  wm.addParameter(&pcode);
  wm.setConfigPortalTimeout(600);
  wm.setAPCallback([](WiFiManager*) { statusColor(CRGB(0, 30, 30)); Serial.println("Setup mode: join Lully-setup (password lullylight)"); });

  statusColor(CRGB(20, 20, 20));           // WHITE: press BOOT within 4 s to reset Wi-Fi
  Serial.println("Lully firmware " FW_VERSION ". Press BOOT within 4 s to reset Wi-Fi");
  bool forceSetup = false;
  for (uint32_t t0 = millis(); millis() - t0 < 4000; delay(10)) if (digitalRead(0) == LOW) { forceSetup = true; break; }

  bool online = false;
  if (forceSetup) { Serial.println("BOOT pressed: forgetting Wi-Fi"); wm.resetSettings(); }
  else {
    statusColor(CRGB(0, 0, 30));           // BLUE: joining saved Wi-Fi
    WiFi.mode(WIFI_STA); WiFi.begin();
    for (uint32_t t0 = millis(); millis() - t0 < 25000 && WiFi.status() != WL_CONNECTED; delay(200)) {}
    online = WiFi.status() == WL_CONNECTED;
    Serial.println(online ? "Joined saved Wi-Fi" : "Saved Wi-Fi not found");
  }
  if (!online && !wm.startConfigPortal("Lully-setup", "lullylight")) ESP.restart();

  strncpy(code, pcode.getValue(), sizeof(code) - 1);
  prefs.putString("code", code);
  snprintf(topic, sizeof(topic), "lully/%s/frame", code);
  snprintf(statusTopic, sizeof(statusTopic), "lully/%s/status", code);
  snprintf(replyTopic, sizeof(replyTopic), "lully/%s/reply", code);
  statusColor(CRGB(25, 0, 30));            // PURPLE: reaching the relay
  Serial.printf("Wi-Fi connected. Pairing code: %s\n", code);

  mqtt.setServer(BROKER, PORT);
  mqtt.setBufferSize(max(max(RAW_BYTES, FRAME_BYTES), CHUNK + 4) + 128);
  mqtt.setCallback(onMessage);
  mqtt.setKeepAlive(30);
  WiFi.setSleep(false);                    // keeps messages arriving promptly
  for (int i = 0; i < LED_COUNT * 3; i++) { prevB[i] = nextB[i] = base[i] = col[i] = 0; dErr[i] = frand() - .5f; }
}

static inline void addC(int i, const float* c, float a) { col[i * 3] += c[0] * a; col[i * 3 + 1] += c[1] * a; col[i * 3 + 2] += c[2] * a; }

void loop() {
  static uint32_t bootDown = 0;            // BOOT: a short press plays (or stops) the saved show; hold 3 s to forget Wi-Fi
  if (digitalRead(0) == LOW) {
    if (!bootDown) bootDown = millis();
    if (millis() - bootDown > 3000) { statusColor(CRGB(0, 0, 60)); WiFiManager wm; wm.resetSettings(); delay(1500); ESP.restart(); }
  } else if (bootDown) {
    uint32_t held = millis() - bootDown; bootDown = 0;
    if (held > 40 && held < 1500) { if (playing) stopShow(); else startShow(0, false); }
  }
  static uint32_t lastInfo = 0;
  if (millis() - lastInfo > 10000) { lastInfo = millis(); Serial.printf("Lully %s  pairing code: %s  (relay %s)  LEDs: %d\n", FW_VERSION, code, mqtt.connected() ? "connected" : "not connected", LED_COUNT); }
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();

  static uint32_t lastShow = 0;
  uint32_t now = millis();
  if (now - lastShow < 9) return;          // about 100 pictures a second
  float dt = min(.05f, (now - lastShow) / 1000.0f); lastShow = now; float T = now / 1000.0f;

  if (powerOff) { fill_solid(leds, LED_COUNT, CRGB::Black); FastLED.show(); return; }
  if (now < testUntil) {                   // test: rainbow along the whole string, every 10th LED white
    for (int i = 0; i < LED_COUNT; i++) leds[i] = (i % 10 == 0) ? CRGB(90, 90, 90) : CRGB(CHSV((i * 255 / LED_COUNT + now / 40) & 255, 255, 90));
    FastLED.show(); return;
  }
  if (playing) { showTick(now); lastMsgMs = now; }
  if (lastFrameMs == 0) return;            // keep the status color until the app sends something
  bool stale = now - lastMsgMs > 20000;    // phone closed: fade to a faint warm glow, stop animating
  if (stale) { am = Ambient{0}; }

  // 1) background: glide in a straight line from the last picture to the new one over the time between pictures
  float f = instant ? 1 : min(1.0f, (now - baseAt) / (float)baseGap);
  for (int i = 0; i < LED_COUNT * 3; i++) {
    float want = stale ? ((i % 3 == 0) ? 60 : (i % 3 == 1) ? 30 : 10) : prevB[i] + (nextB[i] - prevB[i]) * f;
    base[i] = stale ? base[i] + (want - base[i]) * .01f : want;
    col[i] = base[i];
  }

  // 2) firelight: every LED flickers on its own, plus a shared flicker so the whole blanket breathes like a fire
  static float fShared = .5f, fSharedT = .5f; static uint32_t nextShared = 0;
  if (am.flick > .01f) {
    if (now > nextShared) { fSharedT = frand(); nextShared = now + 50 + esp_random() % 110; }
    fShared += (fSharedT - fShared) * min(1.0f, dt * 18);
    for (int i = 0; i < LED_COUNT; i++) {
      if (frand() < dt * 9) fnT[i] = frand();
      fn[i] += (fnT[i] - fn[i]) * min(1.0f, dt * 22);
      float m = 1 - am.flick * (.55f * fn[i] + .45f * fShared);
      col[i * 3] *= m; col[i * 3 + 1] *= m * m; col[i * 3 + 2] *= m * m;   // dimmer flicker is also redder, like real flames
    }
  }

  // 3) twinkling stars: about one LED in six is a star
  if (am.twinkle > .01f)
    for (int i = 0; i < LED_COUNT; i++) {
      if (hash01(i * 7 + 3) > .17f) continue;
      float s = sinf(T * (1.1f + 1.6f * hash01(i + 99)) + hash01(i) * 6.28f);
      float a = s > 0 ? s * s * s * s : 0;
      if (hash01(i * 13 + (uint32_t)(T * 2)) > .985f) a = 1;               // the odd bright glint
      addC(i, am.twC, am.twinkle * (.04f + 1.1f * a));
    }

  // 4) rain, snow and fireflies move in blanket space (the LED map), so they fall straight down the real blanket
  int nr = (int)(24 * am.rain), ns = (int)(16 * am.snow), nf = (int)(8 * am.flies + .5f);
  for (int k = 0; k < 24; k++) { auto& d = drops[k]; d.y += d.v * dt; if (d.y > 1.1f) { d.y = -.1f; d.x = frand(); } }
  for (int k = 0; k < 16; k++) { auto& d = flakes[k]; d.y += d.v * dt; if (d.y > 1.1f) { d.y = -.1f; d.x = frand(); } }
  for (int k = 0; k < 8; k++) { auto& d = flies[k]; d.v += (frand() - .5f) * dt * 3; d.x += cosf(d.v) * .05f * dt; d.y += sinf(d.v) * .05f * dt;
    if (d.x < 0) d.x += 1; if (d.x > 1) d.x -= 1; if (d.y < 0) d.y += 1; if (d.y > 1) d.y -= 1; }
  static const float snowC[3] = {235, 242, 255}, flyC[3] = {215, 255, 70}, whiteC[3] = {255, 255, 255}, sparkC[3] = {255, 225, 255};
  if (nr || ns || nf)
    for (int i = 0; i < LED_COUNT; i++) {
      for (int k = 0; k < nr; k++) { float dx = (px[i] - drops[k].x) / .03f, dy = (py[i] - drops[k].y) / .07f; float q = dx * dx + dy * dy; if (q < 4) addC(i, am.rainC, .9f * expf(-q)); }
      for (int k = 0; k < ns; k++) { float sx = flakes[k].x + .03f * sinf(T * .6f + k); float dx = (px[i] - sx) / .045f, dy = (py[i] - flakes[k].y) / .045f; float q = dx * dx + dy * dy; if (q < 4) addC(i, snowC, .6f * expf(-q)); }
      for (int k = 0; k < nf; k++) { float b = sinf(T * 1.3f + k * 2.1f); if (b <= 0) continue; float dx = (px[i] - flies[k].x) / .04f, dy = (py[i] - flies[k].y) / .04f; float q = dx * dx + dy * dy; if (q < 4) addC(i, flyC, 1.3f * b * b * expf(-q)); }
    }

  // 5) sparkles, lightning, flashes and bursts
  if (am.sparkle > .01f && frand() < dt * 6 * am.sparkle) spk[esp_random() % LED_COUNT] = 1;
  if (bolt.life > .02f) {
    for (int i = 0; i < LED_COUNT; i++) {
      float y = py[i], bx = bolt.x0 + .08f * sinf(y * 9 + bolt.seed) + .05f * sinf(y * 23 + bolt.seed * 3);
      float d = fabsf(px[i] - bx); if (d < .05f) addC(i, whiteC, bolt.life * (1 - d / .05f));
    }
    bolt.life *= expf(-dt / .12f);
    if (bolt.life < .25f && bolt.life > .2f && (bolt.seed & 1)) { bolt.life = .8f; bolt.seed >>= 1; }   // a second strike, like real lightning
  }
  for (int i = 0; i < LED_COUNT; i++) if (spk[i] > .01f) { addC(i, sparkC, spk[i]); spk[i] *= expf(-dt / .35f); }
  for (auto& b : bursts) if (b.on) {
    b.age += dt; float p = b.age / b.dur; if (p >= 1) { b.on = false; continue; }
    float rr = b.r * sqrtf(p), fade = 1 - p;
    for (int i = 0; i < LED_COUNT; i++) {
      float d = sqrtf((px[i] - b.x) * (px[i] - b.x) + (py[i] - b.y) * (py[i] - b.y)) - rr;
      float a = fade * expf(-d * d / .004f) + (p < .15f ? (1 - p / .15f) * expf(-((px[i] - b.x) * (px[i] - b.x) + (py[i] - b.y) * (py[i] - b.y)) / .006f) : 0);
      if (a > .01f) addC(i, b.c, a);
    }
  }
  if (flashA > .003f) { for (int i = 0; i < LED_COUNT; i++) addC(i, flashC, flashA); flashA *= expf(-dt / flashTau); }

  // 6) color balance, white limit, gamma with fine dithering, power limit
  float watts = 0;
  for (int i = 0; i < LED_COUNT; i++) {
    if (spacing > 1 && (i % spacing) != 0) { leds[i] = CRGB::Black; continue; }
    float r = col[i * 3] * gainR, g = col[i * 3 + 1] * gainG, b = col[i * 3 + 2] * gainB;
    r = r < 0 ? 0 : r; g = g < 0 ? 0 : g; b = b < 0 ? 0 : b;
    float m = max(r, max(g, b)); if (m > 255) { r *= 255 / m; g *= 255 / m; b *= 255 / m; }
    float s = r + g + b; if (s > whiteCap) { r *= whiteCap / s; g *= whiteCap / s; b *= whiteCap / s; }
    float v[3] = {r, g, b}; uint8_t o[3];
    for (int c = 0; c < 3; c++) {
      float lin = v[c] / 255.0f; lin = lin * lin * 255.0f;     // gamma 2.0, kept as a fraction
      float q = lin + dErr[i * 3 + c]; int qi = (int)(q + .5f); qi = constrain(qi, 0, 255);
      if (lin < .2f) { o[c] = 0; dErr[i * 3 + c] = 0; continue; }   // below a fifth of a step: off (avoids a faint shimmer)
      dErr[i * 3 + c] = constrain(q - qi, -1.0f, 1.0f);         // carry the rounding into the next picture
      o[c] = qi;
    }
    leds[i] = CRGB(o[0], o[1], o[2]);
    watts += (o[0] + o[1] + o[2]) / 765.0f * LED_WATTS;
  }
  if (watts > POWER_BUDGET_W) {
    uint8_t s = (uint8_t)(255 * POWER_BUDGET_W / watts);
    for (int i = 0; i < LED_COUNT; i++) leds[i].nscale8_video(s);
  }
  FastLED.show(); dbgShows++;

  static uint32_t lastDbg = 0;             // once a second in the Serial Monitor (115200): is the blanket keeping up?
  if (now - lastDbg > 1000) {
    lastDbg = now;
    Serial.printf("pictures drawn/s %u  backgrounds received/s %u  messages/s %u  flicker %.2f twinkle %.2f rain %.2f snow %.2f  watts %.1f%s%s\n",
      dbgShows, dbgFrames, dbgMsgs, am.flick, am.twinkle, am.rain, am.snow, watts, stale ? "  STALE" : "", powerOff ? "  OFF" : "");
    dbgShows = dbgFrames = dbgMsgs = 0;
  }
}
