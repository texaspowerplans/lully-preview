/*
  Lully blanket firmware v2: any string of addressable LEDs laid out any way in the blanket.

  The phone app does the listening, the AI and the layout. It knows where every LED sits in the
  blanket (you map it once with the app's "Calibrate LEDs" tool) and sends each LED's color directly
  about 10 times a second through a free public MQTT relay. This board glides smoothly between frames.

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

// ---------- your blanket ----------
#define DATA_PIN       13          // data wire -> GPIO 13 through a 220-330 ohm resistor
#define LED_COUNT      200         // total LEDs on the chained string(s)
#define LED_TYPE       WS2812B     // BTF 12V pebble strings use WS2812B. If colors look wrong, see COLOR_ORDER
#define COLOR_ORDER    RGB         // these 12V pebbles take red, green, blue in that order (GRB swapped red and green)
#define LED_WATTS      0.1f        // power of ONE LED at full white (12V pebbles: 0.1 W; 5V strip LEDs: about 0.3 W)
#define POWER_BUDGET_W 20.0f       // most watts the LEDs may use. 12V 2A adapter/power bank: 20. 12V 3A: 30. 12V 5A: 50
// -----------------------------------

#define FRAME_COLS 16              // older app versions send a 16 x 20 picture (960 bytes)
#define FRAME_ROWS 20
#define FRAME_BYTES (FRAME_COLS * FRAME_ROWS * 3)
#define RAW_BYTES (2 + LED_COUNT * 3)   // "RW" + one RGB triple per LED, in string order

CRGB leds[LED_COUNT];
float cur[LED_COUNT * 3], tgt[LED_COUNT * 3];

const char* BROKER = "broker.emqx.io";   // free public MQTT relay (the app connects to the same one)
const int   PORT   = 1883;

WiFiClient net;
PubSubClient mqtt(net);
Preferences prefs;
char code[33] = "", topic[64], statusTopic[64];
uint32_t lastFrameMs = 0, testUntil = 0, dbgFrames = 0, dbgOther = 0, dbgLen = 0;
uint8_t spacing = 1, gammaT[256];
bool powerOff = false;                   // the app's power button: all LEDs off until it's turned back on (or the board restarts)
bool instant = false;                    // calibration frames show immediately (no glide)

void statusColor(CRGB c) { fill_solid(leds, LED_COUNT, c); FastLED.show(); }

void onMessage(char* t, byte* p, unsigned int len) {
  dbgLen = len;
  if (len == RAW_BYTES && p[0] == 'R' && (p[1] == 'W' || p[1] == 'I')) {   // per-LED colors (RI = show instantly)
    for (int i = 0; i < LED_COUNT * 3; i++) tgt[i] = p[2 + i];
    instant = p[1] == 'I'; lastFrameMs = millis(); dbgFrames++;
  } else if (len == FRAME_BYTES) {         // legacy 16x20 picture: lay the string out as a simple snake
    const int rows = 14, per = (LED_COUNT + rows - 1) / rows;
    for (int i = 0; i < LED_COUNT; i++) {
      int r = i / per, c = i % per; if (r & 1) c = per - 1 - c;
      int fx = c * FRAME_COLS / per, fy = r * FRAME_ROWS / rows, s = (fy * FRAME_COLS + fx) * 3;
      tgt[i * 3] = p[s]; tgt[i * 3 + 1] = p[s + 1]; tgt[i * 3 + 2] = p[s + 2];
    }
    instant = false; lastFrameMs = millis();
  } else if (len == 3 && p[0] == 's' && p[1] == 'p') {   // spacing preview: light only every Nth LED
    uint8_t ns = max<int>(1, p[2]); if (ns != spacing) { spacing = ns; prefs.putUChar("spacing", spacing); }   // only write flash when it changes
  } else if (len == 3 && p[0] == 'p' && p[1] == 'w') {   // power: "pw0" off, "pw1" on
    powerOff = p[2] == '0';
  } else if (len == 4 && memcmp(p, "test", 4) == 0) {
    testUntil = millis() + 15000;
  }
}

void connectMqtt() {
  while (!mqtt.connected()) {
    String id = "lully-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    if (mqtt.connect(id.c_str(), statusTopic, 0, true, "offline")) {
      mqtt.subscribe(topic); mqtt.publish(statusTopic, "online", true);
      Serial.printf("Relay connected, listening on %s\n", topic);
      if (lastFrameMs == 0) statusColor(CRGB(40, 18, 6));
    } else { Serial.println("Relay not reachable, retrying..."); delay(2000); }
  }
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 256; i++) gammaT[i] = (uint8_t)(pow(i / 255.0, 2.0) * 255 + 0.5);
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, LED_COUNT);
  FastLED.setBrightness(255);              // power is limited below, in watts, for the actual LEDs
  pinMode(0, INPUT_PULLUP);

  prefs.begin("lully", false);
  spacing = prefs.getUChar("spacing", 1);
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
  Serial.println("Press BOOT within 4 s to reset Wi-Fi");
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
  statusColor(CRGB(25, 0, 30));            // PURPLE: reaching the relay
  Serial.printf("Wi-Fi connected. Pairing code: %s\n", code);

  mqtt.setServer(BROKER, PORT);
  mqtt.setBufferSize(max(RAW_BYTES, FRAME_BYTES) + 128);
  mqtt.setCallback(onMessage);
  mqtt.setKeepAlive(30);
  for (int i = 0; i < LED_COUNT * 3; i++) { cur[i] = 0; tgt[i] = 0; }
}

void loop() {
  static uint32_t bootDown = 0;            // hold BOOT 3 s while running: forget Wi-Fi
  if (digitalRead(0) == LOW) {
    if (!bootDown) bootDown = millis();
    if (millis() - bootDown > 3000) { statusColor(CRGB(0, 0, 60)); WiFiManager wm; wm.resetSettings(); delay(1500); ESP.restart(); }
  } else bootDown = 0;
  static uint32_t lastInfo = 0;
  if (millis() - lastInfo > 10000) { lastInfo = millis(); Serial.printf("Pairing code: %s  (relay %s)  LEDs: %d\n", code, mqtt.connected() ? "connected" : "not connected", LED_COUNT); }
  if (!mqtt.connected()) connectMqtt();
  mqtt.loop();

  static uint32_t lastShow = 0;
  uint32_t now = millis();
  if (now - lastShow < 16) return;
  lastShow = now;

  if (powerOff) { fill_solid(leds, LED_COUNT, CRGB::Black); FastLED.show(); return; }
  if (now < testUntil) {                   // test: rainbow along the whole string, every 10th LED white
    for (int i = 0; i < LED_COUNT; i++) leds[i] = (i % 10 == 0) ? CRGB(90, 90, 90) : CRGB(CHSV((i * 255 / LED_COUNT + now / 40) & 255, 255, 90));
    FastLED.show(); return;
  }
  if (lastFrameMs == 0) return;            // keep the status color until the app sends something

  bool stale = now - lastFrameMs > 20000;  // phone closed: fade to a faint warm glow
  float k = instant ? 1.0f : stale ? 0.01f : 0.3f;   // 0.3: follows flicker and twinkle closely (was 0.12, which softened them)
  for (int i = 0; i < LED_COUNT * 3; i++) {
    float target = stale ? ((i % 3 == 0) ? 60 : (i % 3 == 1) ? 30 : 10) : tgt[i];
    cur[i] += (target - cur[i]) * k;
  }
  float watts = 0;
  for (int i = 0; i < LED_COUNT; i++) {
    if (spacing > 1 && (i % spacing) != 0) { leds[i] = CRGB::Black; continue; }
    leds[i] = CRGB(gammaT[(uint8_t)cur[i * 3]], gammaT[(uint8_t)cur[i * 3 + 1]], gammaT[(uint8_t)cur[i * 3 + 2]]);
    watts += (leds[i].r + leds[i].g + leds[i].b) / 765.0f * LED_WATTS;
  }
  if (watts > POWER_BUDGET_W) {            // never ask more of the power supply than it can give
    uint8_t s = (uint8_t)(255 * POWER_BUDGET_W / watts);
    for (int i = 0; i < LED_COUNT; i++) leds[i].nscale8_video(s);
  }
  static uint32_t lastDbg = 0;               // once a second: what the blanket is receiving and showing (Serial Monitor, 115200)
  if (now - lastDbg > 1000) {
    lastDbg = now; int bi = 0; float bt = -1, bc = 0;
    for (int i = 0; i < LED_COUNT; i++) { float v = tgt[i*3] + tgt[i*3+1] + tgt[i*3+2]; if (v > bt) { bt = v; bi = i; } }
    bc = cur[bi*3] + cur[bi*3+1] + cur[bi*3+2];
    Serial.printf("frames/s %u  last msg %u bytes  brightest LED %d  wants %.0f  showing %.0f  sent %d,%d,%d  spacing %d  watts %.1f%s\n",
      dbgFrames, dbgLen, bi + 1, bt / 3, bc / 3, leds[bi].r, leds[bi].g, leds[bi].b, spacing, watts, stale ? "  STALE" : "");
    dbgFrames = 0;
  }
  FastLED.show();
}
