#pragma once
// Original hardware, Wi-Fi, global application state and constants.
/*
  KEYCHAIN OS V3 PRO - STAGE 1 + 2 + 3 + 4 MERGED (PATCHED)
  ==========================================================
  PATCHED in this version:
   1. handleAudio no longer overrides currentScreen
   2. Pet animation ticks every 500 ms (was 30 s)
   3. Games auto-pause when user navigates to another panel
   4. Preferences (NVS) persistence: theme, transition, brightness, high scores
   5. handleState uses String::reserve() to avoid fragmentation
   6. handleScan detects WiFi scan failures
   7. Light theme polish
   8. Browser stops mic when leaving Audio panel
   9. Theme remembered via localStorage (no flash on reload)

  Libraries (Library Manager):
   - Adafruit SSD1306     (by Adafruit)
   - Adafruit GFX Library (by Adafruit)
   - QRCode               (by Richard Moore)   -- for QR Generator
*/

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>

// --- QR library detection ----------------------------------------------
#if defined(__has_include)
  #if __has_include(<qrcode.h>)
    #include <qrcode.h>
    #ifdef __QRCODE_H_
      #define QR_LIB_AVAILABLE 1
    #else
      #define QR_LIB_AVAILABLE 0
    #endif
  #else
    #define QR_LIB_AVAILABLE 0
  #endif
#else
  #define QR_LIB_AVAILABLE 0
#endif

// ==========================================
// HARDWARE
// ==========================================
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define SDA_PIN       21
#define SCL_PIN       22
#define OLED_ADDRESS  0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Preferences prefs;

// ==========================================
// WIFI
// ==========================================
const char* AP_SSID     = "Keychain-ESP";
const char* AP_PASSWORD = "12345678";
WebServer server(80);

// ==========================================
// STATE
// ==========================================
String currentScreen    = "home";
String lastScreen       = "home";
String notificationText = "Welcome to Keychain OS!";
String clockText        = "--:--:--";
String dateText         = "Waiting for phone sync";
String terminalOutput   = "KEYCHAIN OS TERMINAL READY";

bool    screenEnabled = true;
bool    wifiScanning  = false;
uint8_t oledContrast  = 255;
int     brightness    = 100;
unsigned long bootTime = 0;

// Pomodoro
bool          timerRunning            = false;
bool          timerFinished           = false;
unsigned long timerStartedAtMs        = 0;
unsigned long timerElapsedBeforePause = 0;
unsigned long timerDuration           = 25UL * 60UL * 1000UL;
unsigned long lastOledUpdate          = 0;
String        timerMode               = "focus";

// Pet
#define PET_XP_PER_LEVEL 100UL
int           petHappiness  = 75;
int           petEnergy     = 80;
int           petHunger     = 25;
String        petMood       = "Happy";
unsigned long petLastUpdate = 0;
unsigned long petActionAt   = 0;
String        petAction     = "idle";
uint8_t       petFrame      = 0;
unsigned long petLastAnim   = 0;
uint32_t      petTotalXP    = 0;
uint8_t       petLevel      = 1;

// Forward declarations: DisplayManager.h is included before DigitalPet.h.
// Implementations remain in features/DigitalPet.h.
const char* petEvolutionStage();
const char* petEvolutionName();
uint8_t petNextEvolutionLevel();
uint32_t petXPToNextEvolution();
unsigned long petLastSave   = 0;
unsigned long petEvolutionAnimUntil = 0;
bool petSleepRewardPending = false;

// Scores
uint32_t snakeScore=0, snakeHighScore=0, shooterScore=0, shooterHighScore=0;

// Snake
const int CELL=4, GRID_W=32, GRID_H=13, MAX_SNAKE=GRID_W*GRID_H;
int  snakeX[MAX_SNAKE], snakeY[MAX_SNAKE];
int  snakeLength=4, snakeDX=1, snakeDY=0, foodX=18, foodY=6;
bool snakeRunning=false, snakeOver=false;
unsigned long snakeLastStep=0, snakeStepMs=145;

// Shooter
int  playerX=61;
bool shooterRunning=false, shooterOver=false;
int  enemyX[5], enemyY[5]; bool enemyActive[5];
int  bulletX[5], bulletY[5]; bool bulletActive[5];
unsigned long shooterLastStep=0, shooterLastShot=0;
uint8_t shooterLevel=1;

// Stage 3
uint8_t pixelArt[64] = {0};
uint8_t qrGrid[41][41];
int     qrSize  = 0;
int     qrScale = 1;
String  qrText  = "";
String  wifiDetailSSID = "No network";
int     wifiDetailRSSI = 0;

// Stage 4
#define EQ_BARS 16
uint8_t eqBarHeight[EQ_BARS]  = {0};
uint8_t eqPeakHeight[EQ_BARS] = {0};
int      audioLevel         = 0;
bool     transitionEnabled  = true;
bool     transitionActive   = false;
int      transitionProgress = 0;
String   themeMode          = "dark";

