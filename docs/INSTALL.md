# Installation

## Wiring
| OLED | ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |

## Software
1. Install the Arduino IDE.
2. Boards Manager: install **esp32** by Espressif (tested compile: 3.3.12).
3. Library Manager: install **U8g2** by oliver.
4. Open `desk_pet/desk_pet.ino`.
5. Change `ADMIN_PASS` (and `AP_PASS` if you like). Do not commit your real passwords.
6. Board: **ESP32 Dev Module**. Partition Scheme: **Minimal SPIFFS (1.9MB APP with OTA)**.
7. Upload. If it stays on "Connecting...", hold the BOOT button.

## First start
1. Join the `DeskPet-xxxx` hotspot (default password `12345678`).
2. Open `192.168.4.1/setup`, choose your 2.4 GHz Wi-Fi and save.
3. The device restarts and shows its IP on the screen.

## Optional settings in the code
`LAT`, `LON` set the location (default Dhaka). The time zone is UTC+6.
