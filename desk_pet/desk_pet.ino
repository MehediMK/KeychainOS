// Desk Pet v2: ESP32 + 0.96" I2C OLED (SDA 21, SCL 22). Library: U8g2
#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <time.h>
#include <sys/time.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <DNSServer.h>
#include <Update.h>

#define WIFI_SSID ""          // home Wi-Fi (optional)
#define WIFI_PASS ""
#define AP_SSID   "DeskPet"
#define AP_PASS   "12345678"
#define PIN_BTN   0           // BOOT button

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);
WebServer server(80);
Preferences store;

enum { M_FACE, M_CLOCK, M_TIMER, M_WATCH, M_GAME, M_DICE, M_MSG, M_PRAYER, M_WEATHER, M_TODO, M_RATE, M_DINO, M_PAD, M_HABIT, M_COUNTDOWN, M_STATUS, M_MONITOR, M_COUNT };
enum { NORMAL, HAPPY, SAD, ANGRY, SURPRISED, SLEEPY, LOVE, DIZZY, WINK, SUS, MOODS };

int mode = M_FACE, mood = NORMAL, bright = 180;
int food = 80, joy = 80, energy = 90;
bool sleeping = false;
uint32_t moodUntil = 0;

// eye shape per mood: width, height, radius, lid slant (+angry -sad), cheek
const int8_t SHAPE[MOODS][5] = {
  {28,32,9,0,0}, {30,28,10,0,14}, {26,28,8,-12,0}, {30,26,6,14,0}, {32,40,15,0,0},
  {30,7,2,0,0}, {28,28,9,0,0}, {28,28,13,0,0}, {28,32,9,0,0}, {30,14,4,4,0}
};

void centered(const char *s, int y) { oled.drawStr((128 - oled.getStrWidth(s)) / 2, y, s); }

void setMood(int m, uint32_t ms) { mood = constrain(m, 0, MOODS - 1); moodUntil = millis() + ms; }

// ---------- face ----------
extern int eyeStyle;
float ew = 28, eh = 32, er = 9, slant = 0, cheek = 0, gx = 0, gy = 0, tx = 0, ty = 0;

void ease(float &v, float target) { v += (target - v) * 0.3f; }

void heart(int x, int y, int s) {
  oled.drawDisc(x - s / 2, y - s / 3, s / 2);
  oled.drawDisc(x + s / 2, y - s / 3, s / 2);
  oled.drawTriangle(x - s, y - s / 6, x + s, y - s / 6, x, y + s);
}

void eye(int cx, int cy, bool left, float open) {
  int w = ew, h = max(3.0f, eh * open);
  if (mood == WINK && !left) h = 4;
  if (mood == LOVE && open > 0.5f) { heart(cx, cy, 13 + (millis() / 300 % 2) * 2); return; }
  int x = cx - w / 2, y = cy - h / 2;
  int r = min((int)er, min(w, h) / 2 - 1);
  if (eyeStyle == 1 || eyeStyle == 3) r = min(r, 2);
  if (r < 1) oled.drawBox(x, y, w, h);
  else oled.drawRBox(x, y, w, h, r);
  oled.setDrawColor(0);
  int cut = abs((int)slant);
  if (cut > 1) oled.drawTriangle(x - 1, y - 1, x + w + 1, y - 1, (left == (slant > 0)) ? x + w : x, y + cut);
  if (cheek > 2) oled.drawDisc(cx, y + h + 18 - (int)cheek, 18);
  if (eyeStyle == 2 && h > 14) oled.drawFilledEllipse(cx + gx / 4, cy, 3, h / 2 - 4);
  if (eyeStyle == 3 && h > 12) {
    oled.drawFrame(x + 3, y + 3, w - 6, h - 6);
    oled.drawHLine(x, y + millis() / 40 % h, w);           // scan line
  }
  if (mood == DIZZY) {
    float a = millis() / 120.0f;
    oled.drawCircle(cx, cy, 8);
    oled.drawDisc(cx + cos(a) * 6, cy + sin(a) * 6, 3);
  }
  oled.setDrawColor(1);
}

void drawFace() {
  static uint32_t nextLook = 0, nextBlink = 2000, blinkAt = 0;
  uint32_t now = millis();
  if (now > moodUntil) {
    if (sleeping || energy < 15) mood = SLEEPY;
    else if (food < 25) mood = SAD;
    else if (joy < 25) mood = SUS;
    else {
      struct tm t;
      int h = getLocalTime(&t, 0) ? t.tm_hour : 12;
      if (h >= 23 || h < 6) mood = SLEEPY;                  // night
      else if (h >= 14 && h < 16) mood = SUS;               // lazy afternoon
      else mood = (h < 10 || joy > 85) ? HAPPY : NORMAL;    // fresh morning
    }
  }
  if (now > nextLook) {
    tx = random(-14, 15); ty = random(-6, 7);
    if (random(3) == 0) tx = ty = 0;
    nextLook = now + random(900, 3500);
  }
  if (now > nextBlink) { blinkAt = now; nextBlink = now + (random(6) == 0 ? 280 : random(1800, 5000)); }
  float open = 1;
  if (now - blinkAt < 180) open = fabsf((int)(now - blinkAt) - 90) / 90.0f;

  ease(ew, SHAPE[mood][0]); ease(eh, SHAPE[mood][1]); ease(er, SHAPE[mood][2]);
  ease(slant, SHAPE[mood][3]); ease(cheek, SHAPE[mood][4]);
  ease(gx, mood == SLEEPY ? 0 : tx); ease(gy, mood == SLEEPY ? 6 : ty);

  int breathe = sin(now / 600.0f) * 2;
  int y = 32 + gy + breathe;
  // the eye on the side being looked at grows slightly
  eye(40 + gx, y, true, open * (1 - gx / 100));
  eye(88 + gx, y, false, open * (1 + gx / 100));
  if (mood == SLEEPY) {
    oled.setFont(u8g2_font_6x12_tr);
    int p = now / 400 % 4;
    for (int i = 0; i < p; i++) oled.drawStr(104 + i * 7, 20 - i * 7, "z");
  }
}

// ---------- clock, timer, stopwatch ----------
void drawClock() {
  struct tm t;
  oled.setFont(u8g2_font_6x12_tr);
  if (!getLocalTime(&t, 0)) { centered("Open dashboard to sync", 36); return; }
  char b[24];
  strftime(b, sizeof b, "%A, %d %b", &t); centered(b, 11);
  strftime(b, sizeof b, "%I:%M", &t);
  oled.setFont(u8g2_font_logisoso32_tn); centered(b, 52);
  oled.drawBox(0, 61, t.tm_sec * 128 / 59, 3);
}

uint32_t timerLen = 300000, countdownEnd = 0;
bool timerOn = false, timerDone = false, pomo = false, onBreak = false;

void startTimer(int m) {
  timerLen = constrain(m, 1, 99) * 60000UL; countdownEnd = millis() + timerLen;
  timerOn = true; timerDone = false;
}

void drawTimer() {
  int32_t left = timerOn ? (int32_t)(countdownEnd - millis()) : (int32_t)timerLen;
  if (timerOn && left <= 0) {
    if (pomo) { onBreak = !onBreak; startTimer(onBreak ? 5 : 25); return; }
    timerOn = false; timerDone = true;
  }
  if (timerDone) {
    oled.setFont(u8g2_font_helvB18_tr);
    if (millis() % 800 < 500) centered("TIME UP", 42);
    return;
  }
  char b[8];
  unsigned s = (left + 999) / 1000;
  snprintf(b, sizeof b, "%02u:%02u", s / 60, s % 60);
  oled.setFont(u8g2_font_6x12_tr);
  centered(pomo ? (onBreak ? "BREAK" : "FOCUS") : "TIMER", 11);
  oled.setFont(u8g2_font_logisoso32_tn); centered(b, 50);
  oled.drawFrame(0, 57, 128, 7);
  oled.drawBox(2, 59, (uint64_t)max(left, (int32_t)0) * 124 / timerLen, 3);
}

uint32_t watchStart = 0, watchTotal = 0;
bool watchOn = false;

void watchPress() {
  if (watchOn) watchTotal += millis() - watchStart; else watchStart = millis();
  watchOn = !watchOn;
}

void drawWatch() {
  uint32_t t = watchTotal + (watchOn ? millis() - watchStart : 0);
  char b[16];
  snprintf(b, sizeof b, "%02lu:%02lu.%lu", (unsigned long)(t / 60000 % 100), (unsigned long)(t / 1000 % 60), (unsigned long)(t / 100 % 10));
  oled.setFont(u8g2_font_6x12_tr); centered("STOPWATCH", 11);
  oled.setFont(u8g2_font_logisoso24_tn); centered(b, 46);
}

// ---------- game, dice, message ----------
float birdY = 30, vel = 0;
int pipeX = 128, gapY = 20, score = 0, best = 0;
bool over = false;

void gameReset() { birdY = 30; vel = 0; pipeX = 128; gapY = random(6, 32); score = 0; over = false; }

void flap() { if (over) gameReset(); else vel = -3.0f; }

void drawGame() {
  if (!over) {
    vel += 0.35f; birdY += vel; pipeX -= 3;
    if (pipeX < -12) { pipeX = 128; gapY = random(6, 32); score++; joy = min(joy + 2, 100); }
    bool at = pipeX < 27 && pipeX + 12 > 17;
    if (birdY < 3 || birdY > 61 || (at && (birdY - 3 < gapY || birdY + 3 > gapY + 28))) {
      over = true;
      if (score > best) { best = score; store.putInt("best", best); }
    }
  }
  oled.drawBox(pipeX, 0, 12, gapY);
  oled.drawBox(pipeX, gapY + 28, 12, 36 - gapY);
  oled.drawDisc(22, constrain((int)birdY, 3, 60), 3);
  char b[24];
  oled.setFont(u8g2_font_6x12_tr);
  snprintf(b, sizeof b, "%d", score); oled.drawStr(110, 10, b);
  if (over) { snprintf(b, sizeof b, "Over! Best %d", best); centered(b, 34); }
}

int dice = 1;
uint32_t rollUntil = 0;

void drawDice() {
  if (millis() < rollUntil) dice = random(1, 7);
  oled.drawRFrame(40, 8, 48, 48, 8);
  if (dice % 2) oled.drawDisc(64, 32, 4);
  if (dice > 1) { oled.drawDisc(52, 20, 4); oled.drawDisc(76, 44, 4); }
  if (dice > 3) { oled.drawDisc(76, 20, 4); oled.drawDisc(52, 44, 4); }
  if (dice == 6) { oled.drawDisc(52, 32, 4); oled.drawDisc(76, 32, 4); }
}

String message = "Hello!";

void drawMsg() {
  oled.setFont(u8g2_font_helvB18_tr);
  int w = oled.getStrWidth(message.c_str());
  int x = w <= 128 ? (128 - w) / 2 : 128 - (int)(millis() / 25 % (w + 128));
  oled.drawStr(x, 42, message.c_str());
}

// ---------- daily features ----------
#define LAT "23.8103"      // your location (default: Dhaka)
#define LON "90.4125"

const char *PRAYER[5] = {"Fajr", "Dhuhr", "Asr", "Maghrib", "Isha"};
volatile int prayerMin[5] = {-1, -1, -1, -1, -1};
volatile float tempC = -100, usdBdt = 0;
volatile int humid = 0, wcode = 0;
String todoText, alarmText, alertText;
uint32_t alertUntil = 0;
int waterEvery = 60, breakEvery = 50, eyeEvery = 20;   // minutes, 0 = off

// value that follows "key": after the anchor
String pick(const String &body, const char *anchor, const char *key) {
  int a = body.indexOf(anchor);
  if (a < 0) return "";
  String k = String("\"") + key + "\":";
  int i = body.indexOf(k, a);
  if (i < 0) return "";
  i += k.length();
  if (body[i] == '"') i++;
  int e = i;
  while (e < (int)body.length() && body[e] != ',' && body[e] != '"' && body[e] != '}') e++;
  return body.substring(i, e);
}

String httpGet(const String &url) {
  WiFiClientSecure client;
  client.setInsecure();               // public read-only data
  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  String body;
  if (http.begin(client, url)) {
    if (http.GET() == 200) body = http.getString();
    http.end();
  }
  return body;
}

void extraNet();

// runs on core 0 so the face never freezes while downloading
void netTask(void *) {
  for (;;) {
    struct tm t;
    bool ready = WiFi.status() == WL_CONNECTED && getLocalTime(&t, 0);
    static uint32_t nextFetch = 0;
    if (ready && millis() >= nextFetch) {
      nextFetch = millis() + 1800000;
      String b = httpGet("https://api.open-meteo.com/v1/forecast?latitude=" LAT "&longitude=" LON
                         "&current=temperature_2m,relative_humidity_2m,weather_code&timezone=auto");
      String v = pick(b, "\"current\":{", "temperature_2m");
      if (v.length()) {
        tempC = v.toFloat();
        humid = pick(b, "\"current\":{", "relative_humidity_2m").toInt();
        wcode = pick(b, "\"current\":{", "weather_code").toInt();
      }
      char date[12];
      strftime(date, sizeof date, "%d-%m-%Y", &t);
      b = httpGet(String("https://api.aladhan.com/v1/timings/") + date +
                  "?latitude=" LAT "&longitude=" LON "&method=1&school=1");
      for (int i = 0; i < 5; i++) {
        v = pick(b, "\"timings\":{", PRAYER[i]);
        if (v.length() >= 5) prayerMin[i] = v.substring(0, 2).toInt() * 60 + v.substring(3, 5).toInt();
      }
      v = pick(httpGet("https://open.er-api.com/v6/latest/USD"), "\"rates\":{", "BDT");
      if (v.length()) usdBdt = v.toFloat();
    }
    if (ready) extraNet();
    vTaskDelay(pdMS_TO_TICKS(5000));
  }
}

void showAlert(const String &text) { alertText = text; alertUntil = millis() + 20000; }

void findSpecial(const struct tm &t);

void checkDaily() {
  static int lastMin = -1;
  static int water = 0, rest = 0, eyes = 0;
  struct tm t;
  if (!getLocalTime(&t, 0)) return;
  int m = t.tm_hour * 60 + t.tm_min;
  findSpecial(t);
  if (m == lastMin) return;
  lastMin = m;

  if (t.tm_hour >= 8 && t.tm_hour < 22) {
    if (eyeEvery && ++eyes >= eyeEvery) { eyes = 0; showAlert("Rest your eyes"); }
    if (waterEvery && ++water >= waterEvery) { water = 0; showAlert("Drink water"); }
    if (breakEvery && ++rest >= breakEvery) { rest = 0; showAlert("Take a break"); }
  }
  for (int i = 0; i < 5; i++)
    if (prayerMin[i] == m) showAlert(String(PRAYER[i]) + " time");

  char now[6];
  snprintf(now, sizeof now, "%02d:%02d", t.tm_hour, t.tm_min);
  int from = 0;                       // alarm lines look like: 07:30 Wake up
  while (from < (int)alarmText.length()) {
    int end = alarmText.indexOf('\n', from);
    if (end < 0) end = alarmText.length();
    String line = alarmText.substring(from, end);
    line.trim();
    if (line.startsWith(now)) showAlert(line.length() > 6 ? line.substring(6) : String("Alarm"));
    from = end + 1;
  }
}

void drawAlert() {
  if (millis() % 1000 < 700) oled.drawRFrame(0, 0, 128, 64, 6);
  oled.setFont(u8g2_font_helvB12_tr);
  if (oled.getStrWidth(alertText.c_str()) > 120) oled.setFont(u8g2_font_6x12_tr);
  centered(alertText.c_str(), 38);
}

void drawPrayer() {
  oled.setFont(u8g2_font_6x12_tr);
  if (prayerMin[0] < 0) { centered("Waiting for internet", 36); return; }
  struct tm t;
  int m = getLocalTime(&t, 0) ? t.tm_hour * 60 + t.tm_min : 0;
  int next = 0;
  for (int i = 4; i >= 0; i--) if (prayerMin[i] > m) next = i;
  int left = (prayerMin[next] - m + 1440) % 1440;
  char b[24];
  for (int i = 0; i < 5; i++) {
    int h = prayerMin[i] / 60 % 12;
    snprintf(b, sizeof b, "%c%-7s %2d:%02d", i == next ? '>' : ' ', PRAYER[i], h ? h : 12, prayerMin[i] % 60);
    oled.drawStr(0, 9 + i * 11, b);
  }
  snprintf(b, sizeof b, "%dh%02dm", left / 60, left % 60);
  oled.drawStr(90, 64, b);
}

bool raining() { return (wcode >= 51 && wcode <= 67) || (wcode >= 80 && wcode <= 99); }

void drawRain() {
  for (int i = 0; i < 8; i++) {
    int x = i * 17 + 4, y = (millis() / 12 + i * 23) % 64;
    oled.drawLine(x, y, x - 1, y + 3);
  }
}

void drawWeather() {
  oled.setFont(u8g2_font_6x12_tr);
  if (tempC < -90) { centered("Waiting for internet", 36); return; }
  char b[24];
  centered(raining() ? "Take an umbrella" : tempC > 32 ? "Very hot" : tempC < 18 ? "Cold" : "Nice weather", 11);
  snprintf(b, sizeof b, "%.0f C", tempC);
  oled.setFont(u8g2_font_logisoso24_tr); centered(b, 44);
  snprintf(b, sizeof b, "Humidity %d%%", humid);
  oled.setFont(u8g2_font_6x12_tr); centered(b, 62);
  if (raining()) drawRain();
}

void drawTodo() {
  oled.setFont(u8g2_font_6x12_tr);
  centered("TO-DO", 10);
  oled.drawHLine(0, 13, 128);
  if (!todoText.length()) { centered("Nothing to do", 38); return; }
  int from = 0, row = 0, total = 1;
  for (char c : todoText) if (c == '\n') total++;
  int skip = total > 4 ? millis() / 4000 % ((total + 3) / 4) * 4 : 0;   // 4 per page
  while (from < (int)todoText.length() && row < skip + 4) {
    int end = todoText.indexOf('\n', from);
    if (end < 0) end = todoText.length();
    if (row >= skip) oled.drawStr(0, 25 + (row - skip) * 12, ("- " + todoText.substring(from, end)).c_str());
    row++; from = end + 1;
  }
}

void drawRate() {
  oled.setFont(u8g2_font_6x12_tr);
  centered("1 USD in BDT", 12);
  if (usdBdt <= 0) { centered("Waiting for internet", 40); return; }
  char b[16];
  snprintf(b, sizeof b, "%.2f", (float)usdBdt);
  oled.setFont(u8g2_font_logisoso24_tn); centered(b, 48);
}

// ---------- fun and personality ----------
int eyeStyle = 0;                    // 0 round, 1 square, 2 cat, 3 robot
uint8_t pad[256];                    // 64x32 drawing, 1 bit per dot
String dayList, specialName;         // lines look like: 25-12 Happy Birthday

void findSpecial(const struct tm &t) {
  char today[6];
  snprintf(today, sizeof today, "%02d-%02d", t.tm_mday, t.tm_mon + 1);
  specialName = "";
  int from = 0;
  while (from < (int)dayList.length()) {
    int end = dayList.indexOf('\n', from);
    if (end < 0) end = dayList.length();
    String line = dayList.substring(from, end);
    line.trim();
    if (line.startsWith(today)) specialName = line.substring(min(6, (int)line.length()));
    from = end + 1;
  }
}

void drawParty() {
  for (int i = 0; i < 18; i++) {
    int x = (i * 37 + millis() / 90) % 128, y = (i * 29 + millis() / 25) % 64;
    if (y < 18 || y > 46) oled.drawBox(x, y, 2, 2);
  }
  oled.setFont(u8g2_font_helvB12_tr);
  if (oled.getStrWidth(specialName.c_str()) > 126) oled.setFont(u8g2_font_6x12_tr);
  centered(specialName.c_str(), 38);
}

void loadPad(const String &hex) {
  if (hex.length() != 512) return;
  for (int i = 0; i < 256; i++) pad[i] = strtol(hex.substring(i * 2, i * 2 + 2).c_str(), nullptr, 16);
}

void drawPad() {
  for (int i = 0; i < 2048; i++)
    if (pad[i / 8] & (1 << (i % 8))) oled.drawBox(i % 64 * 2, i / 64 * 2, 2, 2);
}

float dinoY = 0, dinoV = 0, cactusX = 128;
int run = 0;
bool dinoOver = false;

void jump() {
  if (dinoOver) { dinoOver = false; cactusX = 128; run = 0; dinoY = 0; dinoV = 0; }
  else if (dinoY == 0) dinoV = 5.2f;
}

void drawDino() {
  if (!dinoOver) {
    dinoY += dinoV; dinoV -= 0.55f;
    if (dinoY <= 0) { dinoY = 0; dinoV = 0; }
    cactusX -= 3.5f + min(run, 20) * 0.15f;
    if (cactusX < -6) { cactusX = 128 + random(0, 50); run++; }
    if (cactusX < 24 && cactusX + 6 > 12 && dinoY < 12) dinoOver = true;
  }
  int y = 44 - (int)dinoY;
  oled.drawBox(12, y, 9, 10);            // body
  oled.drawBox(17, y - 6, 9, 7);         // head
  int leg = dinoY == 0 && millis() / 100 % 2 ? 3 : 0;
  oled.drawBox(13 + leg, y + 10, 2, 4); oled.drawBox(18 - leg, y + 10, 2, 4);
  oled.drawBox((int)cactusX, 46, 6, 12);
  oled.drawHLine(0, 58, 128);
  char b[16];
  oled.setFont(u8g2_font_6x12_tr);
  snprintf(b, sizeof b, "%d", run); oled.drawStr(108, 10, b);
  if (dinoOver) centered("Game over", 26);
}

// ---------- product: Wi-Fi setup, OTA, night mode ----------
#define ADMIN_USER "admin"
#define ADMIN_PASS "change-me-123"   // change before giving it to anyone

DNSServer dns;
String apName;
int nightFrom = 23, nightTo = 6, nightMode = 1;   // 0 off, 1 dim, 2 screen off
uint32_t restartAt = 0, wakeUntil = 0;
bool otaOk = false;

const char SETUP[] PROGMEM = R"HTML(<!doctype html><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<style>body{margin:0;font-family:system-ui,sans-serif;background:#0b1023;color:#eef;padding:16px;max-width:460px;margin:auto}
section{background:#ffffff12;border-radius:18px;padding:14px;margin:12px 0}
input,select,button{box-sizing:border-box;width:100%;font:inherit;padding:12px;margin:4px 0;border:0;border-radius:12px;background:#222a4a;color:#fff}
button{background:linear-gradient(135deg,#7c5cff,#00c2d1)}a{color:#7ef9ff}</style>
<a href="/">&larr; Dashboard</a>
<section><h3>Wi-Fi (2.4 GHz)</h3><div>Home network IP: %IP%</div>
<form method="post" action="/wifi"><select name="s" id="s"><option value="">Scanning...</option></select>
<input name="p" type="password" placeholder="Wi-Fi password"><button>Save and restart</button></form>
<form method="post" action="/forget"><button>Forget Wi-Fi</button></form></section>
<section><h3>Night mode</h3><form method="post" action="/night">From hour<input name="f" type="number" min="0" max="23" value="%NF%">
To hour<input name="t" type="number" min="0" max="23" value="%NT%">
<select name="m" id="m"><option value="0">Off</option><option value="1">Dim</option><option value="2">Screen off</option></select><button>Save</button></form></section>
<section><h3>Firmware update (.bin)</h3><form method="post" action="/update" enctype="multipart/form-data"><input type="file" name="fw" accept=".bin" required><button>Update</button></form></section>
<script>
m.value="%NM%";
fetch('/scan').then(r=>r.text()).then(t=>{s.innerHTML='';t.split('\n').filter(n=>n).forEach(n=>s.add(new Option(n,n)))});
</script>)HTML";

// hotspot users already know the hotspot password; others must log in
bool allowed() {
  if (server.client().localIP() == WiFi.softAPIP()) return true;
  if (server.authenticate(ADMIN_USER, ADMIN_PASS)) return true;
  server.requestAuthentication();
  return false;
}

void done(const char *text) { server.send(200, "text/plain", text); }

void productRoutes() {
  server.on("/setup", [] {
    if (!allowed()) return;
    String h = FPSTR(SETUP);
    h.replace("%IP%", WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : String("not connected"));
    h.replace("%NF%", String(nightFrom));
    h.replace("%NT%", String(nightTo));
    h.replace("%NM%", String(nightMode));
    server.send(200, "text/html", h);
  });
  server.on("/scan", [] {
    if (!allowed()) return;
    bool offline = WiFi.status() != WL_CONNECTED;
    if (offline) WiFi.disconnect();          // a pending connect blocks scanning
    int n = WiFi.scanNetworks();
    String list;
    for (int i = 0; i < n; i++) list += WiFi.SSID(i) + "\n";
    WiFi.scanDelete();
    if (offline) WiFi.reconnect();
    server.send(200, "text/plain; charset=utf-8", list);
  });
  server.on("/wifi", HTTP_POST, [] {
    if (!allowed()) return;
    if (!server.arg("s").length()) return done("Pick a network first");
    store.putString("ssid", server.arg("s"));
    store.putString("pass", server.arg("p"));
    done("Saved. Restarting...");
    restartAt = millis() + 1500;
  });
  server.on("/forget", HTTP_POST, [] {
    if (!allowed()) return;
    store.putString("ssid", ""); store.putString("pass", "");
    done("Forgotten. Restarting...");
    restartAt = millis() + 1500;
  });
  server.on("/night", HTTP_POST, [] {
    if (!allowed()) return;
    nightFrom = constrain(server.arg("f").toInt(), 0, 23);
    nightTo = constrain(server.arg("t").toInt(), 0, 23);
    nightMode = constrain(server.arg("m").toInt(), 0, 2);
    store.putInt("nf", nightFrom); store.putInt("nt", nightTo); store.putInt("nm", nightMode);
    done("Night mode saved");
  });
  server.on("/update", HTTP_POST, [] {
    if (!server.authenticate(ADMIN_USER, ADMIN_PASS)) return server.requestAuthentication();
    done(otaOk ? "Updated. Restarting..." : "Update failed");
    if (otaOk) restartAt = millis() + 1500;
  }, [] {
    static bool authed = false;
    HTTPUpload &u = server.upload();
    if (u.status == UPLOAD_FILE_START) {
      otaOk = false;
      authed = server.authenticate(ADMIN_USER, ADMIN_PASS);
      if (authed) Update.begin(UPDATE_SIZE_UNKNOWN);
    } else if (!authed) return;
    else if (u.status == UPLOAD_FILE_WRITE) Update.write(u.buf, u.currentSize);
    else if (u.status == UPLOAD_FILE_END) otaOk = Update.end(true);
    else if (u.status == UPLOAD_FILE_ABORTED) Update.abort();
  });
  server.onNotFound([] {            // captive portal: open setup automatically
    server.sendHeader("Location", "http://192.168.4.1/setup");
    server.send(302, "text/plain", "");
  });
}

// returns false when the screen should stay off
bool screenOn() {
  static int applied = -1;
  struct tm t;
  bool night = false;
  if (nightMode && nightFrom != nightTo && getLocalTime(&t, 0))
    night = nightFrom < nightTo ? (t.tm_hour >= nightFrom && t.tm_hour < nightTo)
                                : (t.tm_hour >= nightFrom || t.tm_hour < nightTo);
  bool awake = !night || millis() < wakeUntil || millis() < alertUntil;
  int level = awake ? bright : (nightMode == 1 ? 1 : 0);
  if (level != applied) {
    applied = level;
    oled.setPowerSave(level == 0);
    if (level) oled.setContrast(level);
  }
  return level > 0;
}

// ---------- extras: growth, productivity, developer, social, product ----------
#define FW_VERSION "6.0"
#define UPDATE_URL ""        // text file holding the latest version number

int xp = 0, streak = 0, lastDay = 0, apps = 0x7FFFFFFF;
String habits, countdowns, statusText = "Available", token;
int habitDay[4], habitRun[4];
char urls[3][96], pairCode[40], outbox[64], inbox[64], myId[12];
volatile bool sendNow = false, gotMsg = false, newVersion = false;
volatile int urlState[3], downFlag = 0;   // 0 unknown, 1 up, 2 down

int level() { return xp / 100 + 1; }
int today() { time_t n = time(nullptr); return n > 1700000000 ? (n + 21600) / 86400 : 0; }

void reward(int points) {
  xp += points; store.putInt("xp", xp);
  int d = today();
  if (d && d != lastDay) {
    streak = (d == lastDay + 1) ? streak + 1 : 1; lastDay = d;
    store.putInt("streak", streak); store.putInt("lastDay", d);
  }
}

String lineAt(const String &text, int index) {
  int from = 0;
  while (from < (int)text.length()) {
    int end = text.indexOf('\n', from);
    if (end < 0) end = text.length();
    if (index-- == 0) { String l = text.substring(from, end); l.trim(); return l; }
    from = end + 1;
  }
  return "";
}

void setUrls(const String &text) {
  for (int i = 0; i < 3; i++) { strlcpy(urls[i], lineAt(text, i).c_str(), sizeof urls[i]); urlState[i] = 0; }
}

// called from netTask (core 0) every 5 s
void extraNet() {
  static uint32_t nextPoll = 0, nextCheck = 0, nextVersion = 0;
  static String lastId = "30s";
  if (sendNow && pairCode[0]) {
    WiFiClientSecure c; c.setInsecure(); HTTPClient h;
    if (h.begin(c, String("https://ntfy.sh/") + pairCode)) { h.POST(String(myId) + ":" + outbox); h.end(); }
    sendNow = false;
  }
  if (pairCode[0] && millis() > nextPoll) {
    nextPoll = millis() + 30000;
    String b = httpGet(String("https://ntfy.sh/") + pairCode + "/json?poll=1&since=" + lastId);
    for (int i = 0; lineAt(b, i).length(); i++) {
      String l = lineAt(b, i), id = pick(l, "{", "id"), m = pick(l, "{", "message");
      if (id.length()) lastId = id;
      int colon = m.indexOf(':');
      if (colon > 0 && m.substring(0, colon) != myId) { strlcpy(inbox, m.c_str() + colon + 1, sizeof inbox); gotMsg = true; }
    }
  }
  if (millis() > nextCheck) {
    nextCheck = millis() + 60000;
    for (int i = 0; i < 3; i++) {
      if (!urls[i][0]) continue;
      WiFiClientSecure secure; secure.setInsecure(); WiFiClient plain; HTTPClient h;
      bool https = !strncmp(urls[i], "https", 5);
      int code = -1;
      if (https ? h.begin(secure, urls[i]) : h.begin(plain, urls[i])) { h.setTimeout(5000); code = h.GET(); h.end(); }
      int state = (code > 0 && code < 400) ? 1 : 2;
      if (state == 2 && urlState[i] != 2) downFlag = i + 1;
      urlState[i] = state;
    }
  }
  if (strlen(UPDATE_URL) && millis() > nextVersion) {
    nextVersion = millis() + 86400000UL;
    String v = httpGet(UPDATE_URL); v.trim();
    newVersion = v.length() && v != FW_VERSION;
  }
}

void extraEvents() {
  if (gotMsg) { gotMsg = false; setMood(LOVE, 20000); showAlert(inbox); }
  if (downFlag) { int i = downFlag - 1; downFlag = 0; showAlert("Site " + String(i + 1) + " is DOWN"); }
  if (newVersion) { newVersion = false; showAlert("Update available"); }
}

// sneeze, yawn, hiccup now and then
bool drawMoment() {
  static uint32_t next = 60000, until = 0;
  static int kind = 0;
  uint32_t now = millis();
  if (now > next) { kind = random(3); until = now + 1600; next = now + random(60000, 240000); }
  if (now > until) return false;
  const char *word[3] = {"achoo!", "yaaawn", "hic!"};
  int jump = kind == 2 && now % 500 < 120 ? -6 : 0;
  if (kind == 1) { oled.drawBox(26, 24, 26, 4); oled.drawBox(76, 24, 26, 4); oled.drawDisc(64, 44, 9); }
  else { oled.drawRBox(28, 18 + jump, 24, kind ? 26 : 6, 2); oled.drawRBox(76, 18 + jump, 24, kind ? 26 : 6, 2); }
  oled.setFont(u8g2_font_6x12_tr); centered(word[kind], 62);
  return true;
}

void drawHabits() {
  oled.setFont(u8g2_font_6x12_tr);
  char b[32];
  snprintf(b, sizeof b, "Lv %d  XP %d  Day %d", level(), xp, streak);
  centered(b, 10);
  for (int i = 0; i < 4; i++) {
    String n = lineAt(habits, i);
    if (!n.length()) continue;
    snprintf(b, sizeof b, "[%c] %-10.10s %dd", habitDay[i] == today() ? 'x' : ' ', n.c_str(), habitRun[i]);
    oled.drawStr(0, 25 + i * 12, b);
  }
}

void drawCountdown() {
  oled.setFont(u8g2_font_6x12_tr);
  int total = 0;
  while (lineAt(countdowns, total).length()) total++;
  if (!total || !today()) { centered("No countdown", 36); return; }
  String l = lineAt(countdowns, millis() / 4000 % total);   // 2027-03-10 Eid
  struct tm t = {};
  t.tm_year = l.substring(0, 4).toInt() - 1900;
  t.tm_mon = l.substring(5, 7).toInt() - 1;
  t.tm_mday = l.substring(8, 10).toInt();
  t.tm_hour = 12;
  int days = (mktime(&t) + 21600) / 86400 - today();
  char b[16];
  snprintf(b, sizeof b, "%d", max(days, 0));
  centered(l.length() > 11 ? l.c_str() + 11 : "Deadline", 11);
  oled.setFont(u8g2_font_logisoso32_tn); centered(b, 50);
  oled.setFont(u8g2_font_6x12_tr); centered("days left", 63);
}

void drawStatus() {
  oled.drawRFrame(0, 0, 128, 64, 8);
  oled.setFont(u8g2_font_helvB12_tr);
  if (oled.getStrWidth(statusText.c_str()) > 120) oled.setFont(u8g2_font_6x12_tr);
  centered(statusText.c_str(), 38);
}

void drawMonitor() {
  oled.setFont(u8g2_font_6x12_tr);
  centered("MONITOR", 10);
  for (int i = 0; i < 3; i++) {
    if (!urls[i][0]) continue;
    const char *host = strstr(urls[i], "//");
    char b[32];
    snprintf(b, sizeof b, "%-4s %.15s", urlState[i] == 1 ? "UP" : urlState[i] == 2 ? "DOWN" : "...", host ? host + 2 : urls[i]);
    oled.drawStr(0, 28 + i * 14, b);
  }
}

const char MORE[] PROGMEM = R"HTML(<!doctype html><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<style>body{font-family:system-ui;background:#0b1023;color:#eef;padding:16px;max-width:460px;margin:auto}a{color:#7ef9ff}
textarea,input,button{box-sizing:border-box;width:100%;font:inherit;padding:11px;margin:4px 0;border:0;border-radius:12px;background:#222a4a;color:#fff}
button{background:linear-gradient(135deg,#7c5cff,#00c2d1)}</style><a href="/">&larr; Dashboard</a><div id="box"></div>
<script>
const x=(a,v='')=>fetch('/x?a='+a+'&v='+encodeURIComponent(v),{method:'POST'}).then(r=>r.text()).then(t=>{if(t!='ok')alert(t)});
const el=(tag,p)=>box.appendChild(Object.assign(document.createElement(tag),p));
const area=(key,title)=>{el('h3',{textContent:title});const a=el('textarea',{id:key,rows:3});el('button',{textContent:'Save',onclick:()=>x(key,a.value)})};
area('habits','Habits (max 4, one per line)');
[0,1,2,3].forEach(i=>el('button',{textContent:'Done today: habit '+(i+1),onclick:()=>x('check',i)}));
area('count','Countdowns (YYYY-MM-DD name)');
area('status','Screen status (e.g. Busy, do not disturb)');
area('urls','Monitor URLs (max 3)');
area('pair','Pair code (same long secret on both pets)');
area('love','Send to friend');
area('apps','Apps to show (numbers 0-16, comma separated)');
area('restore','Backup / restore');
el('button',{textContent:'Factory reset',onclick:()=>confirm('Erase everything?')&&x('reset')});
const hook=el('p',{});
fetch('/backup').then(r=>r.text()).then(t=>{restore.value=t;t.split('\n').forEach(l=>{const i=l.indexOf('='),k=l.slice(0,i),v=l.slice(i+1).replace(/\t/g,'\n');
if(['habits','count','status','urls','pair'].includes(k))document.getElementById(k).value=v;
if(k=='tok')hook.textContent='Webhook: '+location.origin+'/notify?token='+v+'&text=Hello'})});
</script>)HTML";

const char *TEXT_KEYS[] = {"todo", "alarms", "days", "habits", "count", "status", "urls", "pair", "tok"};
const char *INT_KEYS[] = {"water", "break", "eyes", "style", "bright", "nf", "nt", "nm", "apps", "xp", "streak", "lastDay"};

void extraCommand() {
  if (!allowed()) return;
  String a = server.arg("a"), v = server.arg("v").substring(0, 900);
  v.replace("\r", "");
  if (a == "habits") { habits = v; store.putString("habits", v); mode = M_HABIT; }
  else if (a == "check") {
    int i = constrain(v.toInt(), 0, 3), d = today();
    if (d && habitDay[i] != d) {
      habitRun[i] = habitDay[i] == d - 1 ? habitRun[i] + 1 : 1; habitDay[i] = d;
      store.putInt(("hd" + String(i)).c_str(), d); store.putInt(("hr" + String(i)).c_str(), habitRun[i]);
      reward(15);
    }
    mode = M_HABIT;
  }
  else if (a == "count") { countdowns = v; store.putString("count", v); mode = M_COUNTDOWN; }
  else if (a == "status") { statusText = v.substring(0, 30); store.putString("status", statusText); mode = M_STATUS; }
  else if (a == "urls") { store.putString("urls", v); setUrls(v); mode = M_MONITOR; }
  else if (a == "pair") {
    v.trim();
    if (v.length() < 12) return done("Use 12+ letters or numbers");
    for (char ch : v) if (!isalnum(ch)) return done("Letters and numbers only");
    strlcpy(pairCode, v.c_str(), sizeof pairCode); store.putString("pair", pairCode);
  }
  else if (a == "love") {
    if (!pairCode[0]) return done("Set a pair code first");
    strlcpy(outbox, v.length() ? v.c_str() : "<3", sizeof outbox); sendNow = true;
  }
  else if (a == "apps") {
    apps = 1;                                  // face always stays
    int from = 0;
    while (from < (int)v.length()) {
      int end = v.indexOf(',', from);
      if (end < 0) end = v.length();
      apps |= 1 << constrain(v.substring(from, end).toInt(), 0, M_COUNT - 1);
      from = end + 1;
    }
    store.putInt("apps", apps);
  }
  else if (a == "restore") {
    for (int i = 0; lineAt(v, i).length(); i++) {
      String l = lineAt(v, i);
      int eq = l.indexOf('=');
      String k = l.substring(0, eq), val = l.substring(eq + 1);
      val.replace("\t", "\n");
      for (const char *n : TEXT_KEYS) if (k == n) store.putString(n, val);
      for (const char *n : INT_KEYS) if (k == n) store.putInt(n, val.toInt());
    }
    restartAt = millis() + 1500;
  }
  else if (a == "reset") { store.clear(); restartAt = millis() + 1500; }
  done("ok");
}

void extraSetup() {
  snprintf(myId, sizeof myId, "%08x", (unsigned)(ESP.getEfuseMac() >> 16));
  xp = store.getInt("xp", 0); streak = store.getInt("streak", 0); lastDay = store.getInt("lastDay", 0);
  apps = store.getInt("apps", 0x7FFFFFFF);
  habits = store.getString("habits", ""); countdowns = store.getString("count", "");
  statusText = store.getString("status", "Available");
  setUrls(store.getString("urls", ""));
  strlcpy(pairCode, store.getString("pair", "").c_str(), sizeof pairCode);
  for (int i = 0; i < 4; i++) {
    habitDay[i] = store.getInt(("hd" + String(i)).c_str(), 0);
    habitRun[i] = store.getInt(("hr" + String(i)).c_str(), 0);
  }
  token = store.getString("tok", "");
  if (!token.length()) { token = String((uint32_t)esp_random(), HEX); store.putString("tok", token); }

  server.on("/more", [] { if (allowed()) server.send_P(200, "text/html", MORE); });
  server.on("/x", HTTP_POST, extraCommand);
  server.on("/backup", [] {
    if (!allowed()) return;
    String out;
    for (const char *k : TEXT_KEYS) { String v = store.getString(k, ""); v.replace("\n", "\t"); out += String(k) + "=" + v + "\n"; }
    for (const char *k : INT_KEYS) if (store.isKey(k)) out += String(k) + "=" + store.getInt(k) + "\n";
    server.send(200, "text/plain; charset=utf-8", out);
  });
  server.on("/notify", [] {          // webhook for Odoo, GitHub Actions, scripts
    if (server.arg("token") != token) return server.send(403, "text/plain", "bad token");
    showAlert(server.arg("text").substring(0, 40));
    done("ok");
  });
}

// ---------- web dashboard ----------
const char PAGE[] PROGMEM = R"HTML(<!doctype html><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<style>
*{box-sizing:border-box}body{margin:0;font-family:system-ui,sans-serif;color:#eef;background:linear-gradient(160deg,#1b1145,#0b1023 55%,#062a35);min-height:100vh;padding:16px}
main{max-width:460px;margin:auto}h1{margin:4px 0;font-size:28px;background:linear-gradient(90deg,#7ef9ff,#c58bff);-webkit-background-clip:text;color:transparent}
section{background:#ffffff12;border:1px solid #ffffff22;border-radius:20px;padding:14px;margin:12px 0}
h3{margin:0 0 10px;font-size:13px;letter-spacing:2px;color:#9fb}
.g{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
button,input{font:inherit;border:0;border-radius:14px;padding:12px 6px;background:#ffffff1c;color:#fff}
button:active{transform:scale(.94);background:#7c5cff}.on{background:linear-gradient(135deg,#7c5cff,#00c2d1)}
textarea{width:100%;font:inherit;border:0;border-radius:14px;padding:12px;background:#ffffff1c;color:#fff}input{width:100%;margin-bottom:8px}.bar{height:10px;background:#0006;border-radius:9px;margin:4px 0 10px;overflow:hidden}
.bar i{display:block;height:100%;background:linear-gradient(90deg,#ff6ad5,#7ef9ff);transition:width .5s}
</style><main><h1>Desk Pet</h1><a href="/setup" style="color:#7ef9ff">⚙ Setup</a> · <a href="/more" style="color:#7ef9ff">✨ More</a><div id="sub">connecting...</div>
<section><h3>VITALS</h3>Food<div class="bar"><i id="food"></i></div>Joy<div class="bar"><i id="joy"></i></div>Energy<div class="bar"><i id="energy"></i></div>
<div class="g"><button onclick="c('feed')">🍎<br>Feed</button><button onclick="c('play')">🎾<br>Play</button><button onclick="c('pet')">💗<br>Pet</button><button onclick="c('sleep')">🌙<br>Sleep</button></div></section>
<section><h3>MOOD</h3><div class="g" id="moods"></div></section>
<section><h3>APPS</h3><div class="g" id="modes"></div></section>
<section><h3>MESSAGE</h3><input id="msg" maxlength="60" placeholder="Type in English"><button onclick="c('msg',msg.value)">Show on screen</button></section>
<section><h3>FOCUS</h3><input id="min" type="number" value="10" min="1" max="99"><div class="g"><button onclick="c('timer',min.value)">Timer</button><button onclick="c('pomo')">Pomodoro</button><button onclick="c('press')">Start / Stop</button><button onclick="c('press')">Roll / Jump</button></div></section>
<section><h3>TO-DO (one per line)</h3><textarea id="todo" rows="4"></textarea><button onclick="c('todo',todo.value)">Save list</button></section>
<section><h3>ALARMS (HH:MM name, 24h)</h3><textarea id="alarms" rows="3" placeholder="07:30 Wake up"></textarea><button onclick="c('alarms',alarms.value)">Save alarms</button></section>
<section><h3>REMINDERS (minutes, 0 = off)</h3>Water<input type="number" min="0" onchange="c('water',this.value)" placeholder="60">Break<input type="number" min="0" onchange="c('break',this.value)" placeholder="50">Eyes<input type="number" min="0" onchange="c('eyes',this.value)" placeholder="20"></section>
<section><h3>EYE STYLE</h3><div class="g" id="styles"></div></section>
<section><h3>DRAWING PAD</h3><canvas id="cv" width="64" height="32" style="width:100%;background:#000;border-radius:12px;touch-action:none;image-rendering:pixelated"></canvas><button onclick="wipe()">Clear</button></section>
<section><h3>SPECIAL DAYS (DD-MM greeting)</h3><textarea id="days" rows="3"></textarea><button onclick="c('days',days.value)">Save days</button></section>
<section><h3>BRIGHTNESS</h3><input type="range" min="1" max="255" onchange="c('bright',this.value)"></section></main>
<script>
const c=(a,v='')=>fetch('/c?a='+a+'&v='+encodeURIComponent(v),{method:'POST'}).then(load);
const fill=(box,list,a)=>list.forEach((n,i)=>{const b=document.createElement('button');b.innerHTML=n;b.onclick=()=>c(a,i);box.appendChild(b)});
fill(moods,['🙂','😄','😢','😠','😲','😴','😍','😵','😉','🤨'],'mood');
fill(modes,['Face','Clock','Timer','Watch','Game','Dice','Text','Namaz','Weather','To-do','Dollar','Dino','Draw','Habits','Count','Status','Monitor'],'mode');
const load=()=>fetch('/s').then(r=>r.json()).then(s=>{
['food','joy','energy'].forEach(k=>document.getElementById(k).style.width=s[k]+'%');
[...modes.children].forEach((b,i)=>{b.className=i==s.mode?'on':'';b.style.display=s.apps>>i&1?'':'none'});
sub.textContent=(s.sleep?'Sleeping':'Awake')+' · Best score '+s.best});
['todo','alarms','days'].forEach(k=>fetch('/'+k).then(r=>r.text()).then(t=>document.getElementById(k).value=t));
fill(styles,['Round','Square','Cat','Robot'],'style');
const x=cv.getContext('2d'),bits=new Uint8Array(256);let down=false,last=0;
const send=()=>c('draw',[...bits].map(b=>b.toString(16).padStart(2,'0')).join(''));
const dot=e=>{const r=cv.getBoundingClientRect(),i=Math.floor((e.clientX-r.left)*64/r.width),j=Math.floor((e.clientY-r.top)*32/r.height);
if(i<0||j<0||i>63||j>31)return;const n=j*64+i;bits[n>>3]|=1<<(n%8);x.fillStyle='#7ef9ff';x.fillRect(i,j,1,1)};
const wipe=()=>{bits.fill(0);x.clearRect(0,0,64,32);send()};
cv.onpointerdown=e=>{down=true;cv.setPointerCapture(e.pointerId);dot(e)};
cv.onpointermove=e=>{if(!down)return;dot(e);if(Date.now()-last>300){last=Date.now();send()}};
cv.onpointerup=()=>{down=false;send()};
c('time',Math.floor(Date.now()/1000));setInterval(load,3000);
</script>)HTML";

void press();

void command() {
  String a = server.arg("a");
  int v = server.arg("v").toInt();
  if (a == "feed" || a == "play" || a == "pet") reward(10);
  if (a == "mode") { mode = constrain(v, 0, M_COUNT - 1); if (mode == M_GAME) gameReset(); }
  else if (a == "mood") { mode = M_FACE; setMood(v, 8000); }
  else if (a == "feed") { mode = M_FACE; food = min(food + 20, 100); setMood(HAPPY, 3000); }
  else if (a == "play") { mode = M_FACE; joy = min(joy + 20, 100); energy = max(energy - 5, 0); setMood(WINK, 3000); }
  else if (a == "pet") { mode = M_FACE; joy = min(joy + 10, 100); setMood(LOVE, 4000); }
  else if (a == "sleep") { mode = M_FACE; sleeping = !sleeping; moodUntil = 0; }
  else if (a == "msg") { message = server.arg("v").substring(0, 60); mode = M_MSG; }
  else if (a == "timer") { pomo = false; startTimer(v); mode = M_TIMER; }
  else if (a == "pomo") { pomo = true; onBreak = false; startTimer(25); mode = M_TIMER; }
  else if (a == "press") press();
  else if (a == "style") { eyeStyle = constrain(v, 0, min(3, level() - 1)); store.putInt("style", eyeStyle); mode = M_FACE; }
  else if (a == "draw") { loadPad(server.arg("v")); mode = M_PAD; }
  else if (a == "days") { dayList = server.arg("v").substring(0, 300); store.putString("days", dayList); struct tm t; if (getLocalTime(&t, 0)) findSpecial(t); }
  else if (a == "todo") { todoText = server.arg("v").substring(0, 400); todoText.trim(); store.putString("todo", todoText); mode = M_TODO; }
  else if (a == "alarms") { alarmText = server.arg("v").substring(0, 300); store.putString("alarms", alarmText); }
  else if (a == "water") { waterEvery = max(v, 0); store.putInt("water", waterEvery); }
  else if (a == "break") { breakEvery = max(v, 0); store.putInt("break", breakEvery); }
  else if (a == "eyes") { eyeEvery = max(v, 0); store.putInt("eyes", eyeEvery); }
  else if (a == "bright") { bright = constrain(v, 1, 255); oled.setContrast(bright); store.putInt("bright", bright); }
  else if (a == "time" && v > 1700000000) { timeval tv = { (time_t)v, 0 }; settimeofday(&tv, nullptr); }
  server.send(200, "text/plain", "ok");
}

void status() {
  char j[160];
  snprintf(j, sizeof j, "{\"food\":%d,\"joy\":%d,\"energy\":%d,\"mode\":%d,\"sleep\":%d,\"best\":%d,\"apps\":%d}",
           food, joy, energy, mode, sleeping, best, apps);
  server.send(200, "application/json", j);
}

// ---------- button and main ----------
void press() {
  if (mode == M_FACE) { joy = min(joy + 3, 100); setMood(random(MOODS), 3000); }
  else if (mode == M_TIMER) {
    if (timerOn || timerDone) { timerOn = false; timerDone = false; }
    else startTimer(timerLen / 60000);
  }
  else if (mode == M_WATCH) watchPress();
  else if (mode == M_GAME) flap();
  else if (mode == M_DINO) jump();
  else if (mode == M_DICE) rollUntil = millis() + 800;
}

void handleButton() {
  static bool wasDown = false, longDone = false;
  static uint32_t since = 0;
  bool down = digitalRead(PIN_BTN) == LOW;
  uint32_t now = millis();
  if (down && !wasDown && now < alertUntil) { alertUntil = 0; wasDown = true; longDone = true; return; }
  if (down && !wasDown) { since = now; longDone = false; if (mode == M_GAME) flap(); if (mode == M_DINO) jump(); }
  if (down && !longDone && now - since > 700) {
    longDone = true;
    do mode = (mode + 1) % M_COUNT; while (!(apps >> mode & 1));
    if (mode == M_GAME) gameReset();
  }
  if (!down && wasDown && !longDone && now - since > 30 && mode != M_GAME && mode != M_DINO) press();
  wasDown = down;
}

void setup() {
  pinMode(PIN_BTN, INPUT_PULLUP);
  Wire.begin(21, 22);
  oled.setBusClock(400000);
  oled.begin();
  store.begin("pet");
  food = store.getInt("food", 80); joy = store.getInt("joy", 80);
  energy = store.getInt("energy", 90); best = store.getInt("best", 0);
  bright = store.getInt("bright", 180);
  oled.setContrast(bright);

  WiFi.mode(WIFI_AP_STA);
  apName = String(AP_SSID) + "-" + String((uint16_t)(ESP.getEfuseMac() >> 32), HEX);
  WiFi.softAP(apName.c_str(), AP_PASS);
  dns.start(53, "*", WiFi.softAPIP());
  String ssid = store.getString("ssid", WIFI_SSID), pass = store.getString("pass", WIFI_PASS);
  if (ssid.length()) WiFi.begin(ssid.c_str(), pass.c_str());
  nightFrom = store.getInt("nf", 23); nightTo = store.getInt("nt", 6); nightMode = store.getInt("nm", 1);
  productRoutes();
  extraSetup();
  configTzTime("<+06>-6", "pool.ntp.org");
  server.on("/", [] { server.send_P(200, "text/html", PAGE); });
  server.on("/c", HTTP_POST, command);
  server.on("/s", status);
  server.on("/days", [] { server.send(200, "text/plain; charset=utf-8", dayList); });
  dayList = store.getString("days", "14-04 Shubho Noboborsho");
  eyeStyle = store.getInt("style", 0);
  server.on("/todo", [] { server.send(200, "text/plain; charset=utf-8", todoText); });
  server.on("/alarms", [] { server.send(200, "text/plain; charset=utf-8", alarmText); });
  todoText = store.getString("todo", ""); alarmText = store.getString("alarms", "");
  waterEvery = store.getInt("water", 60); breakEvery = store.getInt("break", 50); eyeEvery = store.getInt("eyes", 20);
  xTaskCreatePinnedToCore(netTask, "net", 12288, nullptr, 1, nullptr, 0);
  server.begin();

  oled.clearBuffer();
  oled.setFont(u8g2_font_6x12_tr);
  centered(apName.c_str(), 18);
  centered("Pass: " AP_PASS, 34);
  centered("192.168.4.1", 52);
  oled.sendBuffer();
  delay(4000);
}

void loop() {
  static uint32_t lastFrame = 0, lastTick = 0, lastSave = 0;
  static bool announced = false;
  server.handleClient();
  dns.processNextRequest();
  handleButton();
  if (digitalRead(PIN_BTN) == LOW) wakeUntil = millis() + 30000;
  if (restartAt && millis() > restartAt) ESP.restart();
  if (!announced && WiFi.status() == WL_CONNECTED) { announced = true; showAlert(WiFi.localIP().toString()); }
  uint32_t now = millis();
  if (now - lastTick > 60000) {
    lastTick = now;
    food = max(food - 2, 0); joy = max(joy - 1, 0);
    energy = sleeping ? min(energy + 5, 100) : max(energy - 1, 0);
  }
  if (now - lastSave > 300000) {   // every 5 min, to spare the flash
    lastSave = now;
    store.putInt("food", food); store.putInt("joy", joy); store.putInt("energy", energy);
  }
  if (now - lastFrame < 33) return;
  lastFrame = now;
  checkDaily();
  extraEvents();
  if (!screenOn()) return;
  oled.clearBuffer();
  if (now < alertUntil) { drawAlert(); oled.sendBuffer(); return; }
  switch (mode) {
    case M_CLOCK: drawClock(); break;
    case M_TIMER: drawTimer(); break;
    case M_WATCH: drawWatch(); break;
    case M_GAME:  drawGame();  break;
    case M_DICE:  drawDice();  break;
    case M_MSG:   drawMsg();   break;
    case M_PRAYER:  drawPrayer();  break;
    case M_WEATHER: drawWeather(); break;
    case M_TODO:    drawTodo();    break;
    case M_RATE:    drawRate();    break;
    case M_DINO:    drawDino();    break;
    case M_PAD:     drawPad();     break;
    case M_HABIT:   drawHabits();    break;
    case M_COUNTDOWN: drawCountdown(); break;
    case M_STATUS:  drawStatus();    break;
    case M_MONITOR: drawMonitor();   break;
    default:
      if (specialName.length() && now % 30000 < 8000) drawParty();
      else if (!drawMoment()) { drawFace(); if (raining()) drawRain(); }
      break;
  }
  oled.sendBuffer();
}
