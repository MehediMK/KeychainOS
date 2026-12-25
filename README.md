# KEYCHAIN OS V3 PRO — Modular Cyberpunk Redesign

## What changed
- Split the uploaded Stage 1–4 firmware into ordered modules.
- Preserved the original OLED renderers, timer, pet, Snake, Space Shooter, QR, pixel art, Wi-Fi scan, notifications, audio visualizer, terminal, API routes and NVS settings.
- Retained the original WebServer API paths and query-string contract for compatibility.
- Added a maintainable project structure with feature, display, API and web modules.

## Arduino IDE setup
1. Open `KeychainOS_V3_Pro.ino` from this folder (not from inside a subfolder).
2. Keep the complete folder structure together.
3. Install the same libraries as the baseline: Adafruit SSD1306, Adafruit GFX, and QRCode by Richard Moore.
4. Select the board matching the actual ESP32 module, then compile.

## Important implementation note
This first modular pass intentionally preserves the original code in a single translation unit by ordered header inclusion. This avoids changing function linkage and initialization semantics during the UI-first migration. The headers are not independent libraries yet. Once this baseline compiles and is tested on the physical board, globals and interfaces can be converted into proper `.cpp` compilation units in a separate safe pass.

## Baseline configuration retained
- OLED: SSD1306 128×64, I2C address 0x3C
- SDA GPIO21, SCL GPIO22
- SoftAP SSID: `Keychain-ESP`
- SoftAP password: `12345678` (change this before sharing the device)
- Dashboard: `http://192.168.4.1`

## Known items not silently changed
- Wi-Fi scan remains synchronous in this compatibility pass.
- Existing GET API routes are retained; do not expose the AP publicly.
- OLED redraw cadence and feature logic remain baseline behavior.
- Browser microphone access may be restricted on plain HTTP; manual audio slider remains available.
- OLED contrast control is not physical brightness.

## Validation status
Source was structurally split from the uploaded firmware. It has not been compiled against your exact ESP32 board or tested on your hardware in this environment.


## Digital Pet 2.0 upgrade
- Animated CSS companion on the mobile dashboard (idle, feed, play, sleep, loved, level-up).
- Animated monochrome pixel companion on the SSD1306 OLED.
- Pet happiness, energy, hunger, XP and level are synchronized through `/api/state`.
- Pet progress is stored in ESP32 Preferences (NVS) and restored after reboot.
- Pet actions are validated; play is rejected when energy is too low.
- No additional hardware is required.

The pet simulation decays while the ESP32 is powered. Offline time across a reboot is not calculated because this hardware-only configuration has no RTC or internet time source.


## Digital Pet 2.1 — Evolution system
- Baby (Lv 1–4), Teen (Lv 5–9), Adult (Lv 10+).
- Existing cumulative XP and NVS storage are reused; no reset or new hardware required.
- Mobile and OLED render the same evolution stage from the ESP32 state.
- Evolution milestones: Teen at 400 total XP; Adult at 900 total XP.


## Digital Pet 2.1 — Evolution system
- Baby (Lv 1–4), Teen (Lv 5–9), Adult (Lv 10+).
- Existing cumulative XP and NVS storage are reused; no reset or new hardware required.
- Mobile and OLED render the same evolution stage from the ESP32 state.
- Evolution milestones: Teen at 400 total XP; Adult at 900 total XP.
