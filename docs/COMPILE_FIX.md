# Compile fix — petEvolutionName not declared

`KeychainOS_V3_Pro.ino` includes `core/DisplayManager.h` before `features/DigitalPet.h`.
`drawPet()` calls `petEvolutionName()`, whose implementation is later in `DigitalPet.h`.

Added forward declarations to `config/Config.h` for the pet evolution helpers so the
function signatures are known before `DisplayManager.h` is compiled. The implementation
remains in `features/DigitalPet.h`; no duplicate function implementation was added.

The `Multiple libraries were found for WiFi.h` message is informational. The compiler
selected the ESP32 core WiFi library from the active ESP32 3.3.12 package.
