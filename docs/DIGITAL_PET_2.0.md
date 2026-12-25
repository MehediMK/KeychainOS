# Digital Pet 2.0

## What changed
- Mobile companion is now a CSS-built animated character rather than a changing text emoji.
- Character animations cover idle/breathing, blink, feed, play, sleep, affection and level-up.
- OLED uses a monochrome pixel-style character with blink, bounce, sleep, eating, play and level-up frames.
- Both interfaces consume the same ESP32 pet state from `/api/state`.
- Happiness, energy, hunger, XP and level are saved in Preferences/NVS.
- `play` is declined when energy is below 10.
- Pet stats decay while the ESP32 is powered; time spent powered off is not deducted because this hardware-only build has no RTC.

## Progression
- Feed: +5 XP
- Play: +8 XP
- Sleep: +2 XP
- Pet: +3 XP
- Every 100 XP advances one level.

## Test checklist
1. Open Digital Pet on the mobile dashboard; verify the CSS character animates.
2. Tap Feed; verify mobile action animation, mood, hunger, happiness and OLED eating animation.
3. Tap Play; verify bounce animation and stat changes. Repeat until energy is low; play should be declined.
4. Tap Sleep; verify sleep animation on both displays and energy increase.
5. Tap Pet; verify affection animation and happiness increase.
6. Earn 100 XP; verify level-up animation and level increase.
7. Restart ESP32; verify pet stats, XP and level persist.
8. Leave the device powered for several minutes; verify gradual stat decay and state synchronization.

## Notes
- This implementation uses the existing include order and single-translation-unit architecture.
- No additional hardware or external assets are required.
- Hardware compilation and physical OLED behavior still need verification in Arduino IDE 1.8.19.


## Digital Pet 2.1 — Evolution
- Baby form: Levels 1–4.
- Teen form: Levels 5–9.
- Adult form: Level 10 onward.
- Evolution is derived from cumulative XP (100 XP per level), so existing NVS saves remain compatible.
- Mobile dashboard changes avatar silhouette, color treatment and evolution badge; OLED adds monochrome crest/crown details and stage label.
- `/api/state` and `/api/pet` expose evolution stage, name, next evolution level and remaining XP.


## Digital Pet 2.1 — Evolution
- Baby form: Levels 1–4.
- Teen form: Levels 5–9.
- Adult form: Level 10 onward.
- Evolution is derived from cumulative XP (100 XP per level), so existing NVS saves remain compatible.
- Mobile dashboard changes avatar silhouette, color treatment and evolution badge; OLED adds monochrome crest/crown details and stage label.
- `/api/state` and `/api/pet` expose evolution stage, name, next evolution level and remaining XP.
