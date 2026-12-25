#pragma once
// ==========================================
// SETUP
// ==========================================
void setup() {
  Serial.begin(115200);
  delay(400);
  bootTime = millis();
  randomSeed(esp_random());

  Wire.begin(SDA_PIN, SCL_PIN);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED initialization failed!");
    while (true) delay(1000);
  }

  // Load persisted settings BEFORE first render
  loadSettings();

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 20);
  display.println("KEYCHAIN OS V3");
  display.println("STAGE 1-4 START");
  display.display();

  // Apply persisted brightness
  oledContrast = map(brightness, 0, 100, 0, 255);
  display.ssd1306_command(SSD1306_SETCONTRAST);
  display.ssd1306_command(oledContrast);

  WiFi.mode(WIFI_AP_STA);
  WiFi.setSleep(false);
  if (!WiFi.softAP(AP_SSID, AP_PASSWORD)) Serial.println("WiFi AP start failed!");

  resetPet(); petLastUpdate = millis(); petLastAnim = millis();
  resetSnake();
  resetShooter();

  setupRoutes();
  server.begin();

  currentScreen = "home";
  lastScreen    = "home";
  renderOLED();

  Serial.println();
  Serial.println("KEYCHAIN OS V3 PRO - STAGE 1-4 MERGED (PATCHED)");
  Serial.println("-----------------------------------------------");
  Serial.print("SSID: ");        Serial.println(AP_SSID);
  Serial.print("Password: ");    Serial.println(AP_PASSWORD);
  Serial.print("IP Address: ");  Serial.println(WiFi.softAPIP());
  Serial.print("QR lib: ");      Serial.println(QR_LIB_AVAILABLE ? "INSTALLED" : "NOT INSTALLED - install 'QRCode' by Richard Moore");
  Serial.print("Theme: ");       Serial.println(themeMode);
  Serial.print("Transitions: "); Serial.println(transitionEnabled ? "ON" : "OFF");
  Serial.print("Brightness: ");  Serial.println(brightness);
  Serial.print("Snake best: ");  Serial.println(snakeHighScore);
  Serial.print("Shooter best: "); Serial.println(shooterHighScore);
  Serial.println("Web server started.");
}

// ==========================================
// LOOP
// ==========================================
void loop() {
  server.handleClient();
  updatePet();
  updateSnake();
  updateShooter();
  updateTimer();

  if (millis() - lastOledUpdate >= 70) {
    lastOledUpdate = millis();
    renderOLED();
  }
  delay(1);
}