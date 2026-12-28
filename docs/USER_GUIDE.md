# User guide

## BOOT button
- Short press: action of the current screen (new face, start/stop, jump, roll). Closes an alert.
- Long press: next app.

## Web pages
| Page | Use |
|---|---|
| `/` | feed, play, moods, apps, message, timer, to-do, alarms, reminders, drawing |
| `/setup` | Wi-Fi, night mode, firmware update |
| `/more` | habits, countdowns, status, monitor, pairing, app switches, backup, reset |

From the home network, `/setup` and `/more` ask for the admin login (user `admin`).

## Formats
- Alarm: `07:30 Wake up`
- Special day: `25-12 Happy Birthday`
- Countdown: `2027-03-10 Eid`
- App switches: numbers separated by commas: 0 Face, 1 Clock, 2 Timer, 3 Stopwatch, 4 Game, 5 Dice, 6 Message, 7 Prayer, 8 Weather, 9 To-do, 10 Dollar, 11 Dino, 12 Drawing, 13 Habits, 14 Countdown, 15 Status, 16 Monitor

## Firmware update over Wi-Fi
Sketch > Export compiled Binary, then upload the application `.bin` (not bootloader, partitions or merged) on `/setup`.

## Security notes
- Use only on a trusted network. Pages use plain HTTP.
- The main dashboard has no login.
- OTA does not verify firmware signatures.
- ntfy.sh topics are public to anyone who knows the pair code.
- Backups contain the webhook token and pair code. Keep them private.
