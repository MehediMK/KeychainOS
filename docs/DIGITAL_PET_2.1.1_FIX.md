# Digital Pet 2.1.1 — Level-up animation fix

## Fixed
- Level-up action now expires after 1.8 seconds instead of remaining active indefinitely.
- Browser celebration animation is finite (three character bounce cycles and two sparkle cycles).
- OLED celebration state returns to the normal pet state when the level-up action expires.
- A level-up newly triggered by the sleep completion reward is preserved and then expires normally.

## Root cause
`updatePet()` previously deliberately excluded `petAction == "levelup"` from the action reset. The web UI maps that state to `.action-levelup`, whose character animation was infinite. As a result, the pet kept shaking after the level-up message.

## Validation
- Source-level control-flow inspection completed.
- CSS rules checked for finite level-up animation counts.
- Arduino C++ compilation and physical ESP32/OLED testing still required.
