#pragma once
// ==========================================
// DIGITAL PET 2.0 — state, progression, persistence and animation clock
// ==========================================

static const unsigned long PET_ACTION_MS = 4200UL;
static const unsigned long PET_DECAY_INTERVAL_MS = 60000UL;
static const unsigned long PET_SAVE_INTERVAL_MS = 300000UL;

void savePetState() {
  prefs.begin("keychain", false);
  prefs.putUChar("petHappy", (uint8_t)constrain(petHappiness, 0, 100));
  prefs.putUChar("petEnergy", (uint8_t)constrain(petEnergy, 0, 100));
  prefs.putUChar("petHunger", (uint8_t)constrain(petHunger, 0, 100));
  prefs.putUInt("petXP", petTotalXP);
  prefs.end();
  petLastSave = millis();
}

void loadPetState() {
  prefs.begin("keychain", true);
  petHappiness = prefs.getUChar("petHappy", 75);
  petEnergy = prefs.getUChar("petEnergy", 80);
  petHunger = prefs.getUChar("petHunger", 25);
  petTotalXP = prefs.getUInt("petXP", 0);
  prefs.end();
  petHappiness = constrain(petHappiness, 0, 100);
  petEnergy = constrain(petEnergy, 0, 100);
  petHunger = constrain(petHunger, 0, 100);
  petLevel = (uint8_t)min((uint32_t)255, petTotalXP / PET_XP_PER_LEVEL + 1);
  petMood = "Happy";
  petAction = "idle";
  petLastUpdate = millis();
  petLastAnim = millis();
  petLastSave = millis();
}

void petAwardXP(uint16_t amount) {
  uint8_t oldLevel = petLevel;
  petTotalXP += amount;
  petLevel = (uint8_t)min((uint32_t)255, petTotalXP / PET_XP_PER_LEVEL + 1);
  if (petLevel > oldLevel) {
    petAction = "levelup";
    petActionAt = millis();
  }
}

void petUpdateMood() {
  if (petAction == "sleep") petMood = "Sleepy";
  else if (petAction == "play") petMood = "Excited";
  else if (petAction == "feed") petMood = "Happy";
  else if (petAction == "pet") petMood = "Loved";
  else if (petAction == "levelup") petMood = "Proud";
  else if (petHunger >= 80) petMood = "Hungry";
  else if (petEnergy <= 20) petMood = "Sleepy";
  else if (petHappiness <= 25) petMood = "Sad";
  else petMood = "Happy";
}

void resetPet() {
  petHappiness = 75;
  petEnergy = 80;
  petHunger = 25;
  petTotalXP = 0;
  petLevel = 1;
  petMood = "Happy";
  petAction = "idle";
  petFrame = 0;
  petLastUpdate = millis();
  petLastAnim = millis();
  savePetState();
}

void updatePet() {
  const unsigned long now = millis();

  // OLED sprite animation clock. State logic never blocks the web server.
  if (now - petLastAnim >= 180UL) {
    petLastAnim = now;
    petFrame = (petFrame + 1) & 0x0F;
  }

  if (petAction != "idle" && now - petActionAt >= PET_ACTION_MS) {
    petAction = "idle";
    petUpdateMood();
  }

  if (now - petLastUpdate >= PET_DECAY_INTERVAL_MS) {
    const uint32_t ticks = (now - petLastUpdate) / PET_DECAY_INTERVAL_MS;
    petLastUpdate += ticks * PET_DECAY_INTERVAL_MS;
    petHunger = min(100, petHunger + (int)ticks);
    petEnergy = max(0, petEnergy - (int)ticks);
    petHappiness = max(0, petHappiness - (int)(ticks / 2));
    petUpdateMood();
  }

  if (now - petLastSave >= PET_SAVE_INTERVAL_MS) savePetState();
}

bool petActionDo(const String& action) {
  if (action != "feed" && action != "play" && action != "sleep" && action != "pet") return false;

  // Avoid replacing a level-up animation with a second short action.
  petAction = action;
  petActionAt = millis();

  if (action == "feed") {
    petHunger = max(0, petHunger - 35);
    petHappiness = min(100, petHappiness + 8);
    petAwardXP(5);
  } else if (action == "play") {
    if (petEnergy < 10) {
      petAction = "sleep";
      petMood = "Sleepy";
      petActionAt = millis();
      return false;
    }
    petHappiness = min(100, petHappiness + 20);
    petEnergy = max(0, petEnergy - 15);
    petHunger = min(100, petHunger + 8);
    petAwardXP(8);
  } else if (action == "sleep") {
    petEnergy = min(100, petEnergy + 35);
    petHappiness = min(100, petHappiness + 5);
    petAwardXP(2);
  } else if (action == "pet") {
    petHappiness = min(100, petHappiness + 12);
    petAwardXP(3);
  }

  petUpdateMood();
  savePetState();
  return true;
}
