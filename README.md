# Desk Pet

An ESP32 desk companion with animated eyes on a 0.96" OLED and a web dashboard.

> Status: v6 passes a compile check with ESP32 core 3.3.12. It has not been fully verified on hardware.

## Features
- **Personality:** 10 moods, blinking, 4 eye styles, XP and levels, random moments
- **Daily:** clock, prayer times, weather, reminders, alarms, to-do, USD/BDT rate
- **Productivity:** timer, Pomodoro, stopwatch, habits, countdowns, status sign
- **Fun:** two one-button games, dice, scrolling message, drawing pad
- **Developer:** URL monitor, webhook notifications
- **Social:** messages between two devices through ntfy.sh
- **Product:** Wi-Fi setup portal, OTA update, night mode, backup, factory reset

## Hardware
ESP32 30-pin dev board, 0.96" I2C OLED (SSD1306, 128x64), 4 jumper wires, USB cable.

## Documentation
- [Installation](docs/INSTALL.md)
- [User guide](docs/USER_GUIDE.md)
- [API](docs/API.md)
- [Troubleshooting](docs/TROUBLESHOOTING.md)
