/*
  Lully blanket firmware 2.4 (goes with the Lully 2.0 app, v77 or newer). Older versions are kept in
  firmware/lully_blanket_2_3, firmware/lully_blanket_2_2, firmware/lully_blanket_2_1, firmware/lully_blanket_2_0 and firmware/v1_phone_frames.

  New in 2.4 (for testing light shows): the laptop can drive the lights straight down the USB cable.
  Open Lully in Chrome or Edge on the computer the ESP32 is plugged into, Settings > Test shows > Connect over USB,
  pick the ESP32's port, then play. Nothing is saved on the board; every picture arrives live over the cable.
    - USB pictures win: while they are arriving, pictures from the Wi-Fi relay are ignored (and a saved show stops).
    - The USB speed is now 460800 baud: set the Arduino Serial Monitor to 460800 to read the board's messages,
      and close the Serial Monitor before connecting from the browser (only one program can use the port).
    - Packets on the cable: A5 5A, length (2 bytes, low first), the same bytes as a relay message, XOR of those bytes.
    - The board no longer stops everything while it retries an unreachable relay, so USB keeps working without it.
  Wi-Fi is still joined at power-up as before.

  New in 2.3: a USB power limit you set from the app (Settings > LEDs and the real blanket > USB limit).
  It imitates a blanket on a 5V USB charger: whenever a picture would draw more than the charger can give,
  the whole picture dims evenly until it fits. The app works out the limit as a share of "every LED at full
  white" (so it means the same on this test string as on the full blanket) and sends it as "PL". 0 = off.
  It is saved on the board, so stored shows and stories play with it too.

  New in 2.2: Lully stories. The blanket keeps several stories' light tracks (slot 1, 2, 3 ...; the Showcase stays
  in slot 0) and plays one in step with the phone reading the story out loud:
    - The board sets its clock from the internet (NTP), like the phone does. The phone says "this story's 0:00 is
      at exactly 7:31:05.200", so the time the message spends on the relay doesn't matter.
    - Every few seconds the phone says where the narrator is; the board nudges itself if it is off by more than
      a few hundredths of a second. Pause and skip work the same way.
    - If the phone locks or the relay drops a message, the board just keeps going on its own clock.
    - Light tracks only store a picture when it changes (format LS2), so a story takes far less space.
  A short press of BOOT plays the last story again (lights only); hold 3 s to reset Wi-Fi, as before.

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
#include <time.h>
#include <sys/time.h>

// ---------- your blanket ----------
#define DATA_PIN       13          // data wire -> GPIO 13 through a 220-330 ohm resistor
#define LED_COUNT      200         // total LEDs on the chained string(s)
#define LED_TYPE       WS2812B     // BTF 12V pebble strings use WS2812B
#define COLOR_ORDER    RGB         // these 12V pebbles take red, green, blue in that order
#define LED_WATTS      0.36f       // power of ONE LED at full white (BTF 12V pebbles: 36 W per 100 = 0.36 W; 5V strip LEDs: about 0.3 W)
#define POWER_BUDGET_W 27.0f       // most watts the LEDs may use: your 12V adapter's amps x 12, minus a little. Your Innov 12V 2.5A adapter: 27. 12V 2A: 20. 12V 3A: 30. 12V 5A: 50
// -----------------------------------
#define FW_VERSION "2.4"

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
float usbDim = 1;
float usbShare = 0;                // USB power limit: most average drive as a share of every LED at full white (0 = off)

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

// ---- stored light shows and stories ----
// Slot 0 = /show.bin (the Showcase, from app v73), slots 1..15 = /st1.bin ... (Lully stories).
// LS1 (old): "LS1", fps, frames (2), events (2), then frames x (LED_COUNT*3) pictures at a fixed rate, then events.
// LS2: "LS2", 0, frames (2), events (2), length in ms (4), 4 spare bytes, then frames x (time in ms (4) + LED_COUNT*3)
//      pictures, stored only when the picture changes, then events.
// Events (both): time in ms (4), length (1), the message itself (up to 19 bytes) = 24 bytes each.
#define CHUNK 1000
#define MAX_CHUNKS 1400
#define MAX_SLOTS 16
#define MAX_FRAMES 6000
#define MAX_EVENTS 4000
bool upHave[MAX_CHUNKS]; uint16_t upChunks = 0; uint32_t upTotal = 0, upHash = 0; uint8_t upSlot = 0;
bool playing = false, paused = false, playLoop = false, fromShow = false;
bool fromUsb = false; uint32_t usbAt = 0;   // 2.4: pictures arriving over the USB cable
uint8_t playSlot = 0, lastSlot = 0; File showFile;
bool ls2 = false; uint16_t showFrames = 0, showEvents = 0, nextFrame = 0, nextEvent = 0; uint32_t showDur = 0;
uint32_t* fT = nullptr; uint32_t* eT = nullptr;   // when each picture and each moment happens (ms), kept in memory for quick seeking
int seg = -2;                                     // which gap between pictures we are gliding through
// the story clock: position (ms into the story) = anchorPos + (millis() - anchorMs)
int32_t anchorPos = 0, pausedPos = 0; uint32_t anchorMs = 0;
void onMessage(char* t, byte* p, unsigned int len);
void reply(const char* s) { mqtt.publish(replyTopic, s); }

bool timeOk() { struct timeval tv; gettimeofday(&tv, nullptr); return tv.tv_sec > 1700000000; }
int64_t epochMs() { struct timeval tv; gettimeofday(&tv, nullptr); return (int64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000; }
int32_t storyPos() { return paused ? pausedPos : anchorPos + (int32_t)(millis() - anchorMs); }
void slotPath(uint8_t slot, char* out) { if (slot == 0) strcpy(out, "/show.bin"); else sprintf(out, "/st%u.bin", slot); }
static inline uint32_t rd32(const uint8_t* b) { return b[0] | (b[1] << 8) | (b[2] << 16) | ((uint32_t)b[3] << 24); }
uint32_t frameOff(uint16_t k) { return ls2 ? 16 + (uint32_t)k * (4 + LED_COUNT * 3) + 4 : 8 + (uint32_t)k * LED_COUNT * 3; }
uint32_t eventOff(uint16_t e) { return (ls2 ? 16 + (uint32_t)showFrames * (4 + LED_COUNT * 3) : 8 + (uint32_t)showFrames * LED_COUNT * 3) + (uint32_t)e * 24; }

void closeShow() { if (showFile) showFile.close(); free(fT); free(eT); fT = eT = nullptr; showFrames = showEvents = 0; }
bool openShow(uint8_t slot) {
  closeShow(); char path[16]; slotPath(slot, path);
  if (!LittleFS.exists(path)) return false;
  showFile = LittleFS.open(path, "r"); if (!showFile) return false;
  uint8_t h[16]; if (showFile.read(h, 8) != 8 || h[0] != 'L' || h[1] != 'S' || (h[2] != '1' && h[2] != '2')) { closeShow(); return false; }
  ls2 = h[2] == '2'; showFrames = min<int>(MAX_FRAMES, h[4] | (h[5] << 8)); showEvents = min<int>(MAX_EVENTS, h[6] | (h[7] << 8));
  uint32_t period = 1000 / max(1, (int)h[3]);
  if (ls2) { showFile.read(h + 8, 8); showDur = rd32(h + 8); }
  if (!showFrames) { closeShow(); return false; }
  fT = (uint32_t*)malloc(showFrames * 4); eT = (uint32_t*)malloc(max(1, (int)showEvents) * 4);
  if (!fT || !eT) { closeShow(); return false; }
  uint8_t b[4];
  for (uint16_t k = 0; k < showFrames; k++) { if (ls2) { showFile.seek(frameOff(k) - 4); showFile.read(b, 4); fT[k] = rd32(b); } else fT[k] = k * period; }
  for (uint16_t e = 0; e < showEvents; e++) { showFile.seek(eventOff(e)); showFile.read(b, 4); eT[e] = rd32(b); }
  if (!ls2) showDur = showFrames * period;
  return true;
}
void loadFrameInto(uint16_t k, float* dst) {
  uint8_t px3[LED_COUNT * 3]; showFile.seek(frameOff(k)); showFile.read(px3, LED_COUNT * 3);
  for (int i = 0; i < LED_COUNT * 3; i++) dst[i] = px3[i];
}
void applyEvent(uint16_t e) {
  uint8_t rec[24]; showFile.seek(eventOff(e)); showFile.read(rec, 24);
  fromShow = true; onMessage(nullptr, rec + 5, min(19, (int)rec[4])); fromShow = false;
}
// jump to a position: find the right picture, and set the board's own animations (fire, stars, rain...) to what they were then
void seekTo(int32_t pos) {
  nextFrame = 0; while (nextFrame < showFrames && (int32_t)fT[nextFrame] <= pos) nextFrame++;
  nextEvent = 0; while (nextEvent < showEvents && (int32_t)eT[nextEvent] <= pos) nextEvent++;
  am = Ambient{0};
  for (int e = nextEvent - 1; e >= 0; e--) {            // the latest "what to animate" message before this moment
    uint8_t rec[7]; showFile.seek(eventOff(e)); showFile.read(rec, 7);
    if (rec[5] == 'A' && rec[6] == 'M') { applyEvent(e); break; }
  }
  seg = -2;
}
void startStory(uint8_t slot, uint32_t startInMs, int32_t pos, bool loopIt) {
  if (!openShow(slot)) { char m[16]; sprintf(m, "noshow %u", slot); reply(slot == 0 ? "noshow" : m); Serial.printf("Nothing saved in slot %u\n", slot); return; }
  flashA = 0; bolt.life = 0;
  playing = true; paused = false; playLoop = loopIt; playSlot = slot; powerOff = false;
  anchorPos = pos; anchorMs = millis() + startInMs;
  seekTo(pos);
  if (lastFrameMs == 0) lastFrameMs = 1;
  if (slot != lastSlot) { lastSlot = slot; prefs.putUChar("last", slot); }
  char m[24]; sprintf(m, "playing %u", slot); reply(slot == 0 ? "playing" : m);
  Serial.printf("Playing slot %u from %.1f s (%u pictures, %u moments, %.1f s long)\n", slot, pos / 1000.0f, showFrames, showEvents, showDur / 1000.0f);
}
void stopShow() { playing = false; paused = false; closeShow(); am = Ambient{0}; for (int i = 0; i < LED_COUNT * 3; i++) prevB[i] = base[i], nextB[i] = 0; baseAt = millis(); baseGap = 1500; instant = false; }
void showTick(uint32_t now) {
  if (paused) { for (int i = 0; i < LED_COUNT * 3; i++) prevB[i] = nextB[i] = base[i]; return; }   // hold the picture; fire and stars keep moving
  int32_t pos = storyPos();
  // pictures: glide from wherever we are toward the next stored picture, arriving exactly on its time
  while (nextFrame < showFrames && (int32_t)fT[nextFrame] <= pos) nextFrame++;
  int s = (int)nextFrame - 1;
  if (s != seg) {
    seg = s; uint16_t tgt = min<int>(showFrames - 1, s + 1);
    for (int i = 0; i < LED_COUNT * 3; i++) prevB[i] = base[i];
    loadFrameInto(tgt, nextB);
    int32_t gap = (int32_t)fT[tgt] - pos;
    baseAt = now; baseGap = constrain(gap, 40, 20000); instant = false;
  }
  // moments (flashes, lightning, what to animate); ones that are long past are skipped, except "what to animate"
  while (nextEvent < showEvents && (int32_t)eT[nextEvent] <= pos) {
    if (pos - (int32_t)eT[nextEvent] < 1500) applyEvent(nextEvent);
    else { uint8_t rec[7]; showFile.seek(eventOff(nextEvent)); showFile.read(rec, 7); if (rec[5] == 'A' && rec[6] == 'M') applyEvent(nextEvent); }
    nextEvent++;
  }
  if (pos > (int32_t)showDur + 1500 && nextFrame >= showFrames) {
    if (playLoop) { anchorPos = 0; anchorMs = now; seekTo(0); }
    else { uint8_t sl = playSlot; stopShow(); char m[16]; sprintf(m, "done %u", sl); reply(sl == 0 ? "done" : m); }
  }
}
// "ST": play (or keep playing) a slot so that story position posMs happens at targetEpoch (both from the phone)
void timedPlay(uint8_t slot, bool loopIt, int64_t targetEpoch, int32_t posMs, int64_t sendEpoch) {
  int64_t nowE = timeOk() ? epochMs() : sendEpoch + 150;    // no internet time yet: assume the relay took about 0.15 s
  int32_t startIn = (int32_t)(targetEpoch - nowE);         // positive: posMs is still in the future
  if (playing && playSlot == slot) {
    int32_t want = posMs - startIn, have = storyPos();       // where the story should be right now vs where we are
    int32_t diff = want - have;
    if (paused || abs(diff) > 45) {
      paused = false; anchorPos = posMs; anchorMs = millis() + startIn; seg = -2;
      if (diff < 0 || diff > 1500) seekTo(storyPos());          // big jump or going back: find the right picture and moments again
      Serial.printf("Story clock nudged by %d ms\n", (int)diff);
    }
    return;
  }
  if (startIn > 0) startStory(slot, startIn, posMs, loopIt);
  else startStory(slot, 0, posMs - startIn, loopIt);
}

void onMessage(char* t, byte* p, unsigned int len) {
  // 2.4: while the laptop drives the lights over USB, pictures and animations from the relay are ignored
  if (!fromUsb && !fromShow && usbAt && millis() - usbAt < 3000 && len >= 2 &&
      ((p[0] == 'R' && (p[1] == 'W' || p[1] == 'I')) || (p[0] == 'A' && p[1] == 'M'))) return;
  if (!fromShow) { dbgMsgs++; lastMsgMs = millis(); }
  // show controls and upload
  if (len >= 2 && p[0] == 'S' && !fromShow) {
    if (p[1] == 'B' && len == 12) {                                       // begin upload: total bytes (4), slot (1), fingerprint (4)
      upTotal = rd32(p + 2); upSlot = p[6] < MAX_SLOTS ? p[6] : 0; upHash = rd32(p + 7);
      upChunks = (upTotal + CHUNK - 1) / CHUNK;
      char path[16]; slotPath(upSlot, path); size_t had = 0;
      if (LittleFS.exists(path)) { File o = LittleFS.open(path, "r"); if (o) { had = o.size(); o.close(); } }
      if (playing) stopShow();
      LittleFS.remove("/show.tmp");
      size_t room = LittleFS.totalBytes() - LittleFS.usedBytes() + had;
      if (upChunks > MAX_CHUNKS || upTotal + 24576 > room) { char m[48]; sprintf(m, "toobig %u", (unsigned)room); reply(m); return; }
      File f = LittleFS.open("/show.tmp", "w"); uint8_t z[256] = {0};
      for (uint32_t k = 0; k < upTotal; k += 256) f.write(z, min<uint32_t>(256, upTotal - k));
      f.close(); memset(upHave, 0, sizeof(upHave)); reply("ready"); Serial.printf("Receiving slot %u: %u bytes\n", upSlot, upTotal); return;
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
      char path[16]; slotPath(upSlot, path);
      LittleFS.remove(path); LittleFS.rename("/show.tmp", path);
      bool ok = openShow(upSlot); closeShow();
      if (ok) { char key[6]; sprintf(key, "h%u", upSlot); prefs.putUInt(key, upHash); }
      reply(ok ? "saved" : "bad"); Serial.printf("Slot %u saved\n", upSlot); return;
    }
    if (p[1] == 'P' && len == 4) { startStory(0, p[2] * 1000UL, 0, p[3] == 1); return; }        // old app: play the Showcase in N s
    if (p[1] == 'S' && len == 2) { if (playing) { stopShow(); reply("stopped"); } return; }
    if (p[1] == 'Q' && len == 2) {                                         // old app: is the Showcase saved?
      bool has = false; if (playing) has = true; else { has = openShow(0); closeShow(); }
      reply(has ? "hasshow" : "noshow"); return;
    }
    if (p[1] == 'L' && len == 2) {                                         // list: what each slot holds (fingerprint:size)
      char m[400]; int o = snprintf(m, sizeof(m), "list %s ntp=%d free=%u", FW_VERSION, timeOk() ? 1 : 0, (unsigned)(LittleFS.totalBytes() - LittleFS.usedBytes()));
      for (uint8_t sl = 0; sl < MAX_SLOTS; sl++) {
        char path[16]; slotPath(sl, path); if (!LittleFS.exists(path)) continue;
        File f = LittleFS.open(path, "r"); size_t sz = f ? f.size() : 0; if (f) f.close();
        char key[6]; sprintf(key, "h%u", sl);
        o += snprintf(m + o, sizeof(m) - o, " %u:%08x:%u", sl, (unsigned)prefs.getUInt(key, 0), (unsigned)sz);
      }
      if (playing) snprintf(m + o, sizeof(m) - o, " now=%u@%d%s", playSlot, (int)storyPos(), paused ? "p" : "");
      reply(m); return;
    }
    if (p[1] == 'T' && len == 24) {                                        // timed play / keep in step
      int64_t target = 0, sent = 0; for (int i = 7; i >= 0; i--) { target = (target << 8) | p[4 + i]; sent = (sent << 8) | p[16 + i]; }
      timedPlay(p[2], p[3] & 1, target, (int32_t)rd32(p + 12), sent); return;
    }
    if (p[1] == 'Z' && len == 7) {                                         // pause at a position
      if (playing && playSlot == p[2] && !paused) { pausedPos = (int32_t)rd32(p + 3); paused = true; seekTo(pausedPos); reply("paused"); }
      return;
    }
    if (p[1] == 'X' && len == 3) {                                         // delete a slot
      if (playing && playSlot == p[2]) stopShow();
      char path[16]; slotPath(p[2] < MAX_SLOTS ? p[2] : 0, path); LittleFS.remove(path); reply("deleted"); return;
    }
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
  } else if (len == 4 && p[0] == 'P' && p[1] == 'L') {                   // USB power limit, share of full white x 10000 (0 = off)
    uint16_t v = p[2] | (p[3] << 8); usbShare = v / 10000.0f; prefs.putUShort("pl", v);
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

void connectMqtt() {             // 2.4: one try every 2 s instead of waiting here, so USB and the lights keep running
  static uint32_t lastTry = 0;
  if (WiFi.status() != WL_CONNECTED || (lastTry && millis() - lastTry < 2000)) return;
  lastTry = millis();
  {
    String id = "lully-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    if (mqtt.connect(id.c_str(), statusTopic, 0, true, "offline")) {
      mqtt.subscribe(topic); mqtt.publish(statusTopic, "online " FW_VERSION, true); snprintf(replyTopic, sizeof(replyTopic), "lully/%s/reply", code);   // the app reads the version from this
      Serial.printf("Relay connected, listening on %s\n", topic);
      if (lastFrameMs == 0) statusColor(CRGB(40, 18, 6));
    } else Serial.println("Relay not reachable, retrying...");
  }
}

// 2.4: read packets from the USB cable: A5 5A, length (2), message bytes, XOR of the message bytes
uint8_t usbBuf[RAW_BYTES + 64]; uint16_t usbLen = 0, usbN = 0; uint8_t usbState = 0, usbX = 0;
void pollUsb() {
  int budget = 6000;
  while (Serial.available() > 0 && budget-- > 0) {
    uint8_t b = Serial.read();
    switch (usbState) {
      case 0: if (b == 0xA5) usbState = 1; break;
      case 1: usbState = b == 0x5A ? 2 : (b == 0xA5 ? 1 : 0); break;
      case 2: usbLen = b; usbState = 3; break;
      case 3: usbLen |= (uint16_t)b << 8; usbN = 0; usbX = 0; usbState = (usbLen > 0 && usbLen <= sizeof(usbBuf)) ? 4 : 0; break;
      case 4: usbBuf[usbN++] = b; usbX ^= b; if (usbN >= usbLen) usbState = 5; break;
      case 5: {
        usbState = 0;
        if (b != usbX) break;                                            // damaged on the way: skip it
        bool pic = usbLen >= 2 && usbBuf[0] == 'R' && (usbBuf[1] == 'W' || usbBuf[1] == 'I');
        if (pic && usbLen != RAW_BYTES) break;
        usbAt = millis(); if (!usbAt) usbAt = 1;
        if (pic && playing) stopShow();
        fromUsb = true; onMessage(nullptr, usbBuf, usbLen); fromUsb = false;
        break;
      }
    }
  }
}

void setup() {
  Serial.setRxBufferSize(8192);            // 2.4: room for a few pictures arriving over USB
  Serial.begin(460800);
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, LED_COUNT);
  FastLED.setBrightness(255);
  FastLED.setDither(DISABLE_DITHER);       // we do our own, finer dithering below
  pinMode(0, INPUT_PULLUP);

  prefs.begin("lully", false);
  if (!LittleFS.begin(true)) Serial.println("Storage not available (saved shows and stories will not work)");
  lastSlot = prefs.getUChar("last", 0);
  spacing = prefs.getUChar("spacing", 1);
  gainR = prefs.getUChar("gr", 128) / 128.0f; gainG = prefs.getUChar("gg", 128) / 128.0f; gainB = prefs.getUChar("gb", 128) / 128.0f;
  whiteCap = prefs.getUChar("wc", 255) * 3.0f;
  usbShare = prefs.getUShort("pl", 0) / 10000.0f;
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
  configTime(0, 0, "pool.ntp.org", "time.google.com", "time.nist.gov");   // the story clock (UTC, like the phone's)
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
    if (held > 40 && held < 1500) { if (playing) stopShow(); else startStory(lastSlot, 0, 0, false); }
  }
  static uint32_t lastInfo = 0;
  if (millis() - lastInfo > 10000) { lastInfo = millis(); Serial.printf("Lully %s  pairing code: %s  (relay %s)  LEDs: %d\n", FW_VERSION, code, mqtt.connected() ? "connected" : "not connected", LED_COUNT); }
  pollUsb();
  bool usbLive = usbAt && millis() - usbAt < 5000;
  if (!mqtt.connected() && !usbLive) connectMqtt();   // reaching the relay can take seconds: not while USB is driving
  if (mqtt.connected()) mqtt.loop();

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
  float watts = 0, drive = 0; int lit = 0;
  for (int i = 0; i < LED_COUNT; i++) {
    if (spacing > 1 && (i % spacing) != 0) { leds[i] = CRGB::Black; continue; }
    lit++;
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
    drive += (o[0] + o[1] + o[2]) / 765.0f;
  }
  float scale = 1;
  if (watts > POWER_BUDGET_W) scale = POWER_BUDGET_W / watts;                     // protects this board's own supply
  usbDim = 1;
  if (usbShare > 0 && lit > 0 && drive / lit > usbShare) { usbDim = usbShare / (drive / lit); scale = min(scale, usbDim); }   // imitates the USB charger
  if (scale < .999f) {
    uint8_t s = (uint8_t)max(1.0f, 255 * scale);
    for (int i = 0; i < LED_COUNT; i++) leds[i].nscale8_video(s);
  }
  FastLED.show(); dbgShows++;

  static uint32_t lastDbg = 0;             // once a second in the Serial Monitor (115200): is the blanket keeping up?
  if (now - lastDbg > 1000) {
    lastDbg = now;
    Serial.printf("pictures drawn/s %u  backgrounds received/s %u  messages/s %u  flicker %.2f twinkle %.2f rain %.2f snow %.2f  watts %.1f  usb limit %.0f%% dim %.0f%%%s%s\n",
      dbgShows, dbgFrames, dbgMsgs, am.flick, am.twinkle, am.rain, am.snow, watts, usbShare * 100, (1 - usbDim) * 100, stale ? "  STALE" : "", powerOff ? "  OFF" : "");
    dbgShows = dbgFrames = dbgMsgs = 0;
  }
}
