#pragma once
// ==========================================
// PET
// ==========================================
void resetPet() { petHappiness=75; petEnergy=80; petHunger=25; petMood="Happy"; petAction="idle"; }

void updatePet() {
  if (petAction != "idle" && (millis() - petActionAt > 3500)) petAction = "idle";

  // Animation frame — independent of stat decay
  if (millis() - petLastAnim > 500) { petLastAnim = millis(); petFrame++; }

  unsigned long now = millis();
  if (now - petLastUpdate < 30000) return;
  unsigned long ticks = (now - petLastUpdate) / 30000;
  petLastUpdate += ticks * 30000;
  petHunger    = min(100, petHunger    + (int)ticks);
  petEnergy    = max(0,   petEnergy    - (int)ticks);
  petHappiness = max(0,   petHappiness - (int)ticks / 2);
  if      (petHunger    >= 80) petMood = "Hungry";
  else if (petEnergy    <= 20) petMood = "Sleepy";
  else if (petHappiness <= 25) petMood = "Sad";
  else                         petMood = "Happy";
}

void petActionDo(const String& action) {
  petAction = action; petActionAt = millis();
  if (action == "feed")  { petHunger = max(0, petHunger-35); petHappiness = min(100, petHappiness+8);  petMood = "Happy"; }
  else if (action == "play")  { petHappiness = min(100, petHappiness+20); petEnergy = max(0, petEnergy-15); petHunger = min(100, petHunger+8); petMood = "Excited"; }
  else if (action == "sleep") { petEnergy = min(100, petEnergy+35); petHappiness = min(100, petHappiness+5); petMood = "Sleepy"; }
  else if (action == "pet")   { petHappiness = min(100, petHappiness+12); petMood = "Loved"; }
}

