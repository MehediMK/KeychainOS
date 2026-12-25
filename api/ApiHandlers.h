#pragma once
// ==========================================
// API
// ==========================================
void handleRoot() {
  size_t total = strlen_P(HTML_P1) + strlen_P(HTML_P2)
               + strlen_P(HTML_P3) + strlen_P(HTML_P4);
  server.sendHeader("Cache-Control", "no-store");
  server.setContentLength(total);
  server.send(200, "text/html; charset=utf-8", "");
  server.sendContent_P(HTML_P1);
  server.sendContent_P(HTML_P2);
  server.sendContent_P(HTML_P3);
  server.sendContent_P(HTML_P4);
}

void handleState() {
  updatePet(); updateTimer();

  unsigned long sec = (millis() - bootTime) / 1000;
  String uptime = String(sec / 3600) + "h " + String((sec % 3600) / 60) + "m";

  String j;
  j.reserve(700);
  j = "{";
  j += "\"cpu\":";    j.concat(ESP.getCpuFreqMHz());     j += ",";
  j += "\"heap\":";   j.concat(ESP.getFreeHeap() / 1024); j += ",";
  j += "\"flash\":";  j.concat(ESP.getFlashChipSize() / 1024 / 1024); j += ",";
  j += "\"clients\":"; j.concat(WiFi.softAPgetStationNum()); j += ",";
  j += "\"uptime\":\""; j += uptime; j += "\",";
  j += "\"happy\":";  j.concat(petHappiness); j += ",";
  j += "\"energy\":"; j.concat(petEnergy);    j += ",";
  j += "\"hunger\":"; j.concat(petHunger);    j += ",";
  j += "\"mood\":\""; j += jsonEscape(petMood); j += "\",";
  j += "\"petAction\":\""; j += jsonEscape(petAction); j += "\",";
  j += "\"petLevel\":"; j.concat(petLevel); j += ",";
  j += "\"petEvolution\":\""; j += petEvolutionStage(); j += "\",";
  j += "\"petEvolutionName\":\""; j += petEvolutionName(); j += "\",";
  j += "\"petNextEvolutionLevel\":"; j.concat(petNextEvolutionLevel()); j += ",";
  j += "\"petXPToEvolution\":"; j.concat(petXPToNextEvolution()); j += ",";
  j += "\"petXP\":"; j.concat(petTotalXP % PET_XP_PER_LEVEL); j += ",";
  j += "\"petXPNext\":"; j.concat(PET_XP_PER_LEVEL); j += ",";
  j += "\"snakeScore\":";    j.concat(snakeScore);      j += ",";
  j += "\"snakeBest\":";     j.concat(snakeHighScore);  j += ",";
  j += "\"snakeRunning\":";  j += (snakeRunning ? "true" : "false"); j += ",";
  j += "\"snakeOver\":";     j += (snakeOver    ? "true" : "false"); j += ",";
  j += "\"shooterScore\":";    j.concat(shooterScore);     j += ",";
  j += "\"shooterBest\":";     j.concat(shooterHighScore); j += ",";
  j += "\"shooterRunning\":";  j += (shooterRunning ? "true" : "false"); j += ",";
  j += "\"shooterOver\":";     j += (shooterOver    ? "true" : "false"); j += ",";
  j += "\"timerRemaining\":\""; j += getRemainingTime(); j += "\",";
  j += "\"timerRunning\":";  j += (timerRunning  ? "true" : "false"); j += ",";
  j += "\"timerFinished\":"; j += (timerFinished ? "true" : "false"); j += ",";
  j += "\"audioLevel\":";    j.concat(audioLevel); j += ",";
  j += "\"theme\":\"";       j += jsonEscape(themeMode); j += "\",";
  j += "\"transition\":";    j += (transitionEnabled ? "true" : "false");
  j += "}";
  sendJson(j);
}

void handleTimer() {
  if (server.hasArg("mode"))   setTimerMode(server.arg("mode"));
  if (server.hasArg("action")) {
    String a = server.arg("action");
    if (a == "start") startTimer();
    else if (a == "pause") pauseTimer();
    else if (a == "reset") resetTimer();
  }
  String j = "{\"remaining\":\"" + getRemainingTime() + "\",\"running\":" + String(timerRunning?"true":"false") + ",\"finished\":" + String(timerFinished?"true":"false") + "}";
  sendJson(j);
}

void handleNotification() {
  if (server.hasArg("clear")) notificationText = "No new notifications";
  else if (server.hasArg("text")) { notificationText = server.arg("text"); notificationText = notificationText.substring(0, 80); }
  if (currentScreen != "snake" && currentScreen != "shooter") currentScreen = "notification";
  sendJson("{\"success\":true}");
}

void handleClock() {
  if (server.hasArg("time")) clockText = server.arg("time");
  if (server.hasArg("date")) dateText  = server.arg("date");
  if (currentScreen != "snake" && currentScreen != "shooter") currentScreen = "clock";
  sendJson("{\"success\":true}");
}

void handleDisplay() {
  if (server.hasArg("state")) {
    screenEnabled = (server.arg("state") == "on");
    if (!screenEnabled) { display.clearDisplay(); display.display(); }
  }
  if (server.hasArg("brightness")) {
    brightness = constrain(server.arg("brightness").toInt(), 0, 100);
    saveBrightness(brightness);
    oledContrast = map(brightness, 0, 100, 0, 255);
    display.ssd1306_command(SSD1306_SETCONTRAST); display.ssd1306_command(oledContrast);
  }
  if (server.hasArg("contrast")) {
    oledContrast = constrain(server.arg("contrast").toInt(), 0, 255);
    brightness = map(oledContrast, 0, 255, 0, 100);
    saveBrightness(brightness);
    display.ssd1306_command(SSD1306_SETCONTRAST); display.ssd1306_command(oledContrast);
  }
  sendJson("{\"success\":true}");
}

void handleScan() {
  wifiScanning = true; currentScreen = "scanner"; renderOLED();
  int count = WiFi.scanNetworks(false, true);
  wifiScanning = false;

  if (count < 0) {
    sendJson("{\"networks\":[],\"error\":\"Scan failed - try again in a few seconds\"}");
    return;
  }

  String j;
  j.reserve(1500);
  j = "{\"networks\":[";
  bool first = true;
  for (int i = 0; i < count && i < 20; i++) {
    if (!first) j += ","; first = false;
    String ssid = jsonEscape(WiFi.SSID(i));
    String encStr;
    switch (WiFi.encryptionType(i)) {
      case WIFI_AUTH_OPEN:            encStr = "Open";    break;
      case WIFI_AUTH_WEP:             encStr = "WEP";     break;
      case WIFI_AUTH_WPA_PSK:         encStr = "WPA";     break;
      case WIFI_AUTH_WPA2_PSK:        encStr = "WPA2";    break;
      case WIFI_AUTH_WPA_WPA2_PSK:    encStr = "WPA/2";   break;
      case WIFI_AUTH_WPA2_ENTERPRISE: encStr = "WPA2-E";  break;
      case WIFI_AUTH_WPA3_PSK:        encStr = "WPA3";    break;
      case WIFI_AUTH_WPA2_WPA3_PSK:   encStr = "WPA2/3";  break;
      default:                        encStr = "Unknown"; break;
    }
    j += "{\"ssid\":\"" + ssid + "\",\"rssi\":"; j.concat(WiFi.RSSI(i));
    j += ",\"ch\":"; j.concat(WiFi.channel(i));
    j += ",\"enc\":\"" + encStr + "\"}";
  }
  j += "]}";
  WiFi.scanDelete();
  sendJson(j);
}

void handleShowWifi() {
  if (server.hasArg("ssid")) { wifiDetailSSID = server.arg("ssid"); wifiDetailSSID = wifiDetailSSID.substring(0, 21); }
  if (server.hasArg("rssi")) { wifiDetailRSSI = server.arg("rssi").toInt(); }
  currentScreen = "wifidetail";
  sendJson("{\"ok\":true}");
}

void handlePixelArt() {
  if (server.hasArg("data")) {
    String hex = server.arg("data");
    int len = hex.length();
    for (int i = 0; i < 64; i++) {
      pixelArt[i] = 0;
      int idx = i * 2;
      if (idx + 1 < len) pixelArt[i] = (hexVal(hex[idx]) << 4) | hexVal(hex[idx + 1]);
    }
    currentScreen = "pixelart";
    sendJson("{\"ok\":true}");
  } else {
    String hex;
    hex.reserve(129);
    char buf[3];
    for (int i = 0; i < 64; i++) { sprintf(buf, "%02x", pixelArt[i]); hex += buf; }
    sendJson("{\"data\":\"" + hex + "\"}");
  }
}

void handleQR() {
#if !QR_LIB_AVAILABLE
  sendJson("{\"ok\":false,\"error\":\"QRCode library not installed. Install 'QRCode' by Richard Moore from Library Manager.\"}");
  return;
#else
  if (!server.hasArg("text")) { sendJson("{\"ok\":false,\"error\":\"No text\"}"); return; }
  String text = server.arg("text");
  if (text.length() == 0) { sendJson("{\"ok\":false,\"error\":\"Empty text\"}"); return; }
  if (text.length() > 106) text = text.substring(0, 106);
  generateQR(text);
  currentScreen = "qr";

  String j;
  j.reserve(2000);
  j = "{\"ok\":true,\"size\":"; j.concat(qrSize); j += ",\"grid\":[";
  for (int y = 0; y < qrSize; y++) {
    if (y > 0) j += ",";
    j += "\"";
    for (int x = 0; x < qrSize; x++) j += (qrGrid[y][x] ? "1" : "0");
    j += "\"";
  }
  j += "]}";
  sendJson(j);
#endif
}

void handleTerminal() {
  String cmd = server.arg("cmd"); cmd.trim(); cmd.toLowerCase();
  String out;
  if (cmd == "help") out = "AVAILABLE COMMANDS\nhelp\nstatus\nuptime\nheap\nrestart";
  else if (cmd == "status") {
    out  = "KEYCHAIN OS V3 PRO\n";
    out += "CPU: " + String(ESP.getCpuFreqMHz()) + " MHz\n";
    out += "HEAP: " + String(ESP.getFreeHeap()) + " bytes\n";
    out += "WIFI CLIENTS: " + String(WiFi.softAPgetStationNum());
  }
  else if (cmd == "uptime") out = "UPTIME: " + String((millis() - bootTime) / 1000) + " seconds";
  else if (cmd == "heap") out = "FREE HEAP: " + String(ESP.getFreeHeap()) + " bytes";
  else if (cmd == "restart") { sendJson("{\"output\":\"Restarting device...\"}"); delay(500); ESP.restart(); return; }
  else out = "Unknown command. Type help.";
  out.replace("\\", "\\\\"); out.replace("\"", "\\\""); out.replace("\n", "\\n");
  sendJson("{\"output\":\"" + out + "\"}");
}

void handlePet() {
  bool accepted = true;
  if (server.hasArg("action")) accepted = petActionDo(server.arg("action"));
  currentScreen = "pet";
  String j = "{\"ok\":" + String(accepted ? "true" : "false") + ",\"happy\":" + String(petHappiness)
           + ",\"energy\":" + String(petEnergy) + ",\"hunger\":" + String(petHunger)
           + ",\"level\":" + String(petLevel) + ",\"xp\":" + String(petTotalXP % PET_XP_PER_LEVEL)
           + ",\"evolution\":\"" + String(petEvolutionStage()) + "\",\"evolutionName\":\"" + String(petEvolutionName())
           + "\",\"nextEvolutionLevel\":" + String(petNextEvolutionLevel()) + ",\"xpToEvolution\":" + String(petXPToNextEvolution())
           + ",\"mood\":\"" + jsonEscape(petMood) + "\",\"action\":\"" + jsonEscape(petAction) + "\"}";
  sendJson(j);
}

void handleGame() {
  String name = server.arg("name"), cmd = server.arg("cmd");
  if (name == "snake") {
    currentScreen = "snake";
    if (cmd == "start") { if (snakeOver) resetSnake(); snakeRunning = true; snakeLastStep = millis(); }
    else if (cmd == "pause") snakeRunning = false;
    else if (cmd == "reset") resetSnake();
    else if (cmd == "up" || cmd == "down" || cmd == "left" || cmd == "right") snakeTurn(cmd);
  } else if (name == "shooter") {
    currentScreen = "shooter";
    if (cmd == "start") { if (shooterOver) resetShooter(); shooterRunning = true; shooterLastStep = millis(); }
    else if (cmd == "pause") shooterRunning = false;
    else if (cmd == "reset") resetShooter();
    else if (cmd == "left" || cmd == "right") shooterMove(cmd);
    else if (cmd == "fire") shooterFire();
  }
  sendJson("{\"ok\":true}");
}

void handleMode() {
  String n = server.arg("name"); n.toLowerCase();

  // Auto-pause games when navigating away
  if (n != "snake"   && currentScreen == "snake")   snakeRunning   = false;
  if (n != "shooter" && currentScreen == "shooter") shooterRunning = false;

  if      (n == "home")         currentScreen = "home";
  else if (n == "clock")        currentScreen = "clock";
  else if (n == "notification") currentScreen = "notification";
  else if (n == "system")       currentScreen = "system";
  else if (n == "timer")        currentScreen = "timer";
  else if (n == "scanner")      currentScreen = "scanner";
  else if (n == "pet")          currentScreen = "pet";
  else if (n == "snake")        currentScreen = "snake";
  else if (n == "shooter")      currentScreen = "shooter";
  else if (n == "pixelart")     currentScreen = "pixelart";
  else if (n == "qr")           currentScreen = "qr";
  else if (n == "equalizer")    currentScreen = "equalizer";
  sendJson("{\"ok\":true}");
}

void handleAudio() {
  if (server.hasArg("level")) {
    audioLevel = constrain(server.arg("level").toInt(), 0, 100);
    // NOTE: do NOT change currentScreen here.
    // The /api/mode endpoint controls which screen is shown.
    // Otherwise the mic would hijack the OLED every 140 ms.
  }
  String j = "{\"ok\":true,\"level\":"; j.concat(audioLevel); j += "}";
  sendJson(j);
}

void handleTheme() {
  if (server.hasArg("mode")) {
    themeMode = server.arg("mode");
    saveTheme(themeMode);
  }
  sendJson("{\"ok\":true,\"theme\":\"" + jsonEscape(themeMode) + "\"}");
}

void handleTransition() {
  if (server.hasArg("state")) {
    transitionEnabled = (server.arg("state") == "on");
    saveTransition(transitionEnabled);
  }
  sendJson("{\"ok\":true,\"transition\":" + String(transitionEnabled ? "true" : "false") + "}");
}

