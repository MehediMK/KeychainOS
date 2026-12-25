#pragma once
// ==========================================
// OLED DRAW
// ==========================================
void oledHeader(const String &title) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(title);
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);
}

void drawHome() {
  oledHeader("KEYCHAIN OS V3");
  display.setCursor(0, 17); display.println("SMART COMPANION");
  display.setCursor(0, 30); display.println("WiFi AP: ACTIVE");
  display.setCursor(0, 42); display.println("IP: 192.168.4.1");
  display.setCursor(0, 54); display.println("WEB - PET - GAMES");
}

void drawClock() {
  oledHeader("DIGITAL CLOCK");
  display.setTextSize(2);
  display.setCursor(12, 24); display.println(clockText.substring(0, 8));
  display.setTextSize(1);
  display.setCursor(20, 48); display.println(dateText.substring(0, 20));
}

void drawNotification() {
  oledHeader("NOTIFICATIONS");
  display.setCursor(0, 20); display.println(notificationText.substring(0, 21));
  if (notificationText.length() > 21) {
    display.setCursor(0, 32); display.println(notificationText.substring(21, 42));
  }
}

void drawSystem() {
  oledHeader("SYSTEM MONITOR");
  display.setCursor(0, 17); display.print("CPU: ");     display.print(ESP.getCpuFreqMHz()); display.println(" MHz");
  display.setCursor(0, 29); display.print("Heap: ");    display.print(ESP.getFreeHeap() / 1024); display.println(" KB");
  display.setCursor(0, 41); display.print("Uptime: ");  display.print((millis() - bootTime) / 1000); display.println(" sec");
  display.setCursor(0, 53); display.print("Clients: "); display.println(WiFi.softAPgetStationNum());
}

void drawTimer() {
  oledHeader("POMODORO TIMER");
  unsigned long elapsed = timerElapsedBeforePause;
  if (timerRunning) elapsed += millis() - timerStartedAtMs;
  unsigned long remaining = (elapsed < timerDuration) ? (timerDuration - elapsed) : 0;
  char buffer[8];
  sprintf(buffer, "%02u:%02u", (unsigned)(remaining / 60000), (unsigned)((remaining % 60000) / 1000));
  display.setTextSize(3); display.setCursor(20, 23); display.println(buffer);
  display.setTextSize(1); display.setCursor(30, 53);
  if      (timerFinished)              display.println("SESSION COMPLETE");
  else if (timerRunning)               display.println("FOCUS IN PROGRESS");
  else if (timerElapsedBeforePause==0) display.println("READY TO FOCUS");
  else                                 display.println("TIMER PAUSED");
}

void drawScanner() {
  oledHeader("WIFI SCANNER");
  if (wifiScanning) { display.setCursor(0, 25); display.println("Scanning..."); }
  else { display.setCursor(0, 20); display.println("Open mobile dashboard"); display.setCursor(0, 35); display.println("to scan networks."); }
}

void drawPetCharacter(int cx, int cy) {
  const bool sleeping = petAction == "sleep" || petMood == "Sleepy";
  const bool eating = petAction == "feed";
  const bool playing = petAction == "play";
  const bool celebrating = petAction == "levelup";
  const bool blink = (petFrame % 9 == 0);
  const bool evolving = (long)(petEvolutionAnimUntil - millis()) > 0;
  const int bounce = (playing || celebrating || evolving) ? ((petFrame & 1) ? -3 : 2) : ((petFrame & 3) == 0 ? 1 : 0);
  cy += bounce;

  // Pixel-style companion body and ears.
  display.fillRoundRect(cx - 19, cy - 15, 38, 31, 9, SSD1306_WHITE);
  display.fillCircle(cx - 13, cy - 13, 5, SSD1306_WHITE);
  display.fillCircle(cx + 13, cy - 13, 5, SSD1306_WHITE);
  display.fillCircle(cx - 13, cy - 13, 2, SSD1306_BLACK);
  display.fillCircle(cx + 13, cy - 13, 2, SSD1306_BLACK);

  if (sleeping) {
    display.drawLine(cx - 11, cy - 3, cx - 5, cy - 3, SSD1306_BLACK);
    display.drawLine(cx + 5, cy - 3, cx + 11, cy - 3, SSD1306_BLACK);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(cx + 22, cy - 19); display.print("zZ");
  } else if (blink) {
    display.drawLine(cx - 11, cy - 3, cx - 5, cy - 3, SSD1306_BLACK);
    display.drawLine(cx + 5, cy - 3, cx + 11, cy - 3, SSD1306_BLACK);
  } else {
    display.fillCircle(cx - 8, cy - 3, 2, SSD1306_BLACK);
    display.fillCircle(cx + 8, cy - 3, 2, SSD1306_BLACK);
  }

  if (petMood == "Sad" || petMood == "Hungry") {
    display.drawLine(cx - 5, cy + 9, cx, cy + 6, SSD1306_BLACK);
    display.drawLine(cx, cy + 6, cx + 5, cy + 9, SSD1306_BLACK);
  } else {
    display.drawLine(cx - 5, cy + 5, cx, cy + 9, SSD1306_BLACK);
    display.drawLine(cx, cy + 9, cx + 5, cy + 5, SSD1306_BLACK);
  }

  // Evolution silhouette: baby has small ears, teen gains a crest,
  // adult gains a small crown/antenna. All are monochrome OLED primitives.
  if (petLevel >= 5 && petLevel < 10) {
    display.fillTriangle(cx - 5, cy - 15, cx, cy - 24, cx + 5, cy - 15, SSD1306_WHITE);
    display.drawPixel(cx - 24, cy + 13, SSD1306_WHITE);
    display.drawPixel(cx + 24, cy + 13, SSD1306_WHITE);
  } else if (petLevel >= 10) {
    display.drawLine(cx - 8, cy - 16, cx - 8, cy - 23, SSD1306_WHITE);
    display.drawLine(cx - 8, cy - 23, cx - 3, cy - 19, SSD1306_WHITE);
    display.drawLine(cx - 3, cy - 19, cx + 2, cy - 25, SSD1306_WHITE);
    display.drawLine(cx + 2, cy - 25, cx + 7, cy - 16, SSD1306_WHITE);
  }

  if (petMood == "Bored") {
    display.drawPixel(cx - 8, cy - 3, SSD1306_BLACK);
    display.drawPixel(cx + 8, cy - 3, SSD1306_BLACK);
    display.drawLine(cx - 4, cy + 7, cx + 4, cy + 7, SSD1306_BLACK);
  }

  if (evolving) {
    const int sparkle = (petFrame & 1) ? 3 : 0;
    display.drawPixel(cx - 28, cy - 20 - sparkle, SSD1306_WHITE);
    display.drawPixel(cx + 28, cy - 17 + sparkle, SSD1306_WHITE);
    display.drawPixel(cx, cy - 27 - sparkle, SSD1306_WHITE);
  }

  if (petMood == "Bored") {
    display.drawPixel(cx - 8, cy - 3, SSD1306_BLACK);
    display.drawPixel(cx + 8, cy - 3, SSD1306_BLACK);
    display.drawLine(cx - 4, cy + 7, cx + 4, cy + 7, SSD1306_BLACK);
  }

  if (evolving) {
    const int sparkle = (petFrame & 1) ? 3 : 0;
    display.drawPixel(cx - 28, cy - 20 - sparkle, SSD1306_WHITE);
    display.drawPixel(cx + 28, cy - 17 + sparkle, SSD1306_WHITE);
    display.drawPixel(cx, cy - 27 - sparkle, SSD1306_WHITE);
  }

  if (eating) {
    display.drawCircle(cx + 25, cy + 5, 4, SSD1306_WHITE);
    display.drawLine(cx + 25, cy + 1, cx + 27, cy - 3, SSD1306_WHITE);
  } else if (playing) {
    display.drawLine(cx - 18, cy + 2, cx - 25, cy - 4, SSD1306_WHITE);
    display.drawLine(cx + 18, cy + 2, cx + 25, cy - 4, SSD1306_WHITE);
  } else if (celebrating) {
    display.drawPixel(cx - 27, cy - 18, SSD1306_WHITE);
    display.drawPixel(cx + 27, cy - 18, SSD1306_WHITE);
    display.drawPixel(cx, cy - 23, SSD1306_WHITE);
  }
}

void drawPet() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0); display.print("PIXEL PET "); display.print(petEvolutionName());
  display.setCursor(100, 0); display.print("L"); display.print(petLevel);
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  drawPetCharacter(64, 31);

  display.setCursor(0, 49); display.print("H"); display.print(petHappiness);
  display.setCursor(43, 49); display.print("E"); display.print(petEnergy);
  display.setCursor(86, 49); display.print("F"); display.print(100 - petHunger);
  display.drawRect(0, 59, 128, 4, SSD1306_WHITE);
  int xpWidth = (int)((petTotalXP % PET_XP_PER_LEVEL) * 124UL / PET_XP_PER_LEVEL);
  if (xpWidth > 0) display.fillRect(2, 60, xpWidth, 2, SSD1306_WHITE);
}
void drawSnake() {
  display.clearDisplay();
  display.setCursor(0, 0); display.print("SNAKE  SCORE:"); display.print(snakeScore);
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.fillRect(foodX * CELL, 12 + foodY * CELL, CELL, CELL, SSD1306_WHITE);
  for (int i = 0; i < snakeLength; i++)
    display.fillRect(snakeX[i] * CELL, 12 + snakeY[i] * CELL, CELL - 1, CELL - 1, SSD1306_WHITE);
  if (!snakeRunning) {
    display.fillRect(18, 25, 92, 23, SSD1306_BLACK);
    display.drawRect(18, 25, 92, 23, SSD1306_WHITE);
    display.setCursor(25, 29); display.print(snakeOver ? "GAME OVER" : "PRESS START");
    display.setCursor(25, 38); display.print("BEST:"); display.print(snakeHighScore);
  }
}

void drawShooter() {
  display.clearDisplay();
  display.setCursor(0, 0); display.print("SPACE SCORE:"); display.print(shooterScore);
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.drawTriangle(playerX, 48, playerX - 5, 59, playerX + 5, 59, SSD1306_WHITE);
  for (int i = 0; i < 5; i++) {
    if (enemyActive[i]) {
      display.drawRect(enemyX[i] - 4, enemyY[i] - 3, 9, 7, SSD1306_WHITE);
      display.drawPixel(enemyX[i] - 2, enemyY[i], SSD1306_WHITE);
      display.drawPixel(enemyX[i] + 2, enemyY[i], SSD1306_WHITE);
    }
    if (bulletActive[i]) display.drawFastVLine(bulletX[i], bulletY[i], 4, SSD1306_WHITE);
  }
  if (!shooterRunning) {
    display.fillRect(15, 24, 98, 19, SSD1306_BLACK);
    display.drawRect(15, 24, 98, 19, SSD1306_WHITE);
    display.setCursor(24, 30); display.print(shooterOver ? "GAME OVER" : "PRESS START");
  }
}

void drawWifiDetail() {
  oledHeader("WIFI SIGNAL");
  display.setCursor(0, 15); display.print(wifiDetailSSID.substring(0, 21));
  display.setCursor(0, 26); display.print("RSSI: "); display.print(wifiDetailRSSI); display.print(" dBm");
  drawSignalBars(10, 58, wifiDetailRSSI);
  String q;
  if      (wifiDetailRSSI > -60) q = "EXCELLENT";
  else if (wifiDetailRSSI > -70) q = "GOOD";
  else if (wifiDetailRSSI > -80) q = "FAIR";
  else if (wifiDetailRSSI > -90) q = "POOR";
  else                           q = "WEAK";
  display.setCursor(50, 50); display.print(q);
}

void drawPixelArt() {
  display.clearDisplay();
  for (int y = 0; y < 16; y++)
    for (int x = 0; x < 32; x++) {
      int idx = y * 32 + x;
      if (pixelArt[idx / 8] & (1 << (idx % 8)))
        display.fillRect(x * 4, y * 4, 4, 4, SSD1306_WHITE);
    }
}

void drawQR() {
  display.clearDisplay();
  if (qrSize == 0) {
    display.setTextSize(1); display.setCursor(20, 28);
    display.print(QR_LIB_AVAILABLE ? "No QR yet" : "QR lib missing");
    return;
  }
  int total = qrSize * qrScale;
  int ox = (128 - total) / 2, oy = (64 - total) / 2;
  if (ox < 0) ox = 0; if (oy < 0) oy = 0;
  for (int y = 0; y < qrSize; y++)
    for (int x = 0; x < qrSize; x++)
      if (qrGrid[y][x])
        display.fillRect(ox + x * qrScale, oy + y * qrScale, qrScale, qrScale, SSD1306_WHITE);
}

void drawEqualizer() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("AUDIO  LVL ");
  display.print(audioLevel);
  display.print("%");
  display.drawFastHLine(0, 8, 128, SSD1306_WHITE);

  static unsigned long lastEqUpdate = 0;
  if (millis() - lastEqUpdate > 55) {
    lastEqUpdate = millis();
    unsigned long t = millis();
    for (int i = 0; i < EQ_BARS; i++) {
      int wave   = (int)(12 * sin(t * 0.008 + i * 0.7));
      int target = audioLevel + wave + (int)random(-8, 9);
      target = constrain(target, 0, 100);
      if (target > eqBarHeight[i]) eqBarHeight[i] = min(100, eqBarHeight[i] + 10);
      else                         eqBarHeight[i] = max(0,   eqBarHeight[i] - 6);
      if (eqBarHeight[i] > eqPeakHeight[i]) eqPeakHeight[i] = eqBarHeight[i];
      else                                  eqPeakHeight[i] = max(0, eqPeakHeight[i] - 2);
    }
  }

  const int BAR_WIDTH = 6, BAR_GAP = 2, BASE_Y = 63, MAX_HEIGHT = 51;
  for (int i = 0; i < EQ_BARS; i++) {
    int bx = i * (BAR_WIDTH + BAR_GAP);
    int h  = (eqBarHeight[i]  * MAX_HEIGHT) / 100;
    int ph = (eqPeakHeight[i] * MAX_HEIGHT) / 100;
    if (h  > 0) display.fillRect(bx, BASE_Y - h,  BAR_WIDTH, h,  SSD1306_WHITE);
    if (ph > h) display.drawFastHLine(bx, BASE_Y - ph, BAR_WIDTH, SSD1306_WHITE);
  }
}

// ==========================================
// RENDER DISPATCHER
// ==========================================
void renderOLED() {
  if (!screenEnabled) {
    display.clearDisplay();
    display.display();
    return;
  }

  if (currentScreen != lastScreen) {
    lastScreen = currentScreen;
    if (transitionEnabled && currentScreen != "snake" && currentScreen != "shooter") {
      transitionActive   = true;
      transitionProgress = 33;
    }
  }

  if      (currentScreen == "pet")          drawPet();
  else if (currentScreen == "snake")        drawSnake();
  else if (currentScreen == "shooter")      drawShooter();
  else if (currentScreen == "clock")        drawClock();
  else if (currentScreen == "notification") drawNotification();
  else if (currentScreen == "system")       drawSystem();
  else if (currentScreen == "timer")        drawTimer();
  else if (currentScreen == "scanner")      drawScanner();
  else if (currentScreen == "wifidetail")   drawWifiDetail();
  else if (currentScreen == "pixelart")     drawPixelArt();
  else if (currentScreen == "qr")           drawQR();
  else if (currentScreen == "equalizer")    drawEqualizer();
  else                                      drawHome();

  if (transitionActive) {
    int revealWidth = (transitionProgress * 128) / 100;
    if (revealWidth < 128) display.fillRect(revealWidth, 0, 128 - revealWidth, 64, SSD1306_BLACK);
    transitionProgress += 33;
    if (transitionProgress >= 100) transitionActive = false;
  }

  display.display();
}

