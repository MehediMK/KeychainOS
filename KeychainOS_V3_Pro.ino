/*
 * KEYCHAIN OS V3 PRO — Modular Cyberpunk UI/UX Redesign
 * Baseline: user's uploaded Stage 1–4 merged firmware.
 * Existing routes, game logic, OLED features and NVS settings are retained.
 * Keep include order: this project intentionally compiles as one translation unit.
 */
#include "config/Config.h"
#include "core/StorageAndHelpers.h"
#include "core/DisplayManager.h"
#include "features/Pomodoro.h"
#include "features/DigitalPet.h"
#include "features/SnakeGame.h"
#include "features/SpaceShooter.h"
#include "features/QRGenerator.h"
#include "web/WebPart1.h"
#include "web/WebPart2.h"
#include "web/WebPart3.h"
#include "web/WebPart4.h"
#include "api/ApiHandlers.h"
#include "api/ApiRoutes.h"
#include "core/Runtime.h"
