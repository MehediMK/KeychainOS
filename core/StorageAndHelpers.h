#pragma once
// ==========================================
// PERSISTENCE (NVS)
// ==========================================
void loadSettings() {
  prefs.begin("keychain", true);
  themeMode         = prefs.getString("theme", "dark");
  transitionEnabled = prefs.getBool("transition", true);
  brightness        = prefs.getInt("bright", 100);
  snakeHighScore    = prefs.getUInt("snakeBest", 0);
  shooterHighScore  = prefs.getUInt("shooterBest", 0);
  prefs.end();
}

void saveTheme(String v)         { prefs.begin("keychain", false); prefs.putString("theme", v);          prefs.end(); }
void saveTransition(bool v)      { prefs.begin("keychain", false); prefs.putBool("transition", v);        prefs.end(); }
void saveBrightness(int v)       { prefs.begin("keychain", false); prefs.putInt("bright", v);             prefs.end(); }
void saveSnakeBest(uint32_t v)   { prefs.begin("keychain", false); prefs.putUInt("snakeBest", v);         prefs.end(); }
void saveShooterBest(uint32_t v) { prefs.begin("keychain", false); prefs.putUInt("shooterBest", v);       prefs.end(); }

// ==========================================
// HELPERS
// ==========================================
String jsonEscape(String s) {
  s.replace("\\", "\\\\");
  s.replace("\"", "\\\"");
  s.replace("\n", "\\n");
  s.replace("\r", "");
  return s;
}

void sendJson(const String& body) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", body);
}

int hexVal(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return 0;
}

void drawSignalBars(int x, int y, int rssi) {
  int bars = 0;
  if      (rssi > -60) bars = 4;
  else if (rssi > -70) bars = 3;
  else if (rssi > -80) bars = 2;
  else if (rssi > -90) bars = 1;
  for (int i = 0; i < 4; i++) {
    int h  = 6 + i * 4;
    int bx = x + i * 6;
    if (i < bars) display.fillRect(bx, y - h, 5, h, SSD1306_WHITE);
    else          display.drawRect(bx, y - h, 5, h, SSD1306_WHITE);
  }
}

