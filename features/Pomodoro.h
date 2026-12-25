#pragma once
// ==========================================
// TIMER
// ==========================================
unsigned long getTimerElapsed() {
  unsigned long e = timerElapsedBeforePause;
  if (timerRunning) e += millis() - timerStartedAtMs;
  return e;
}
String getRemainingTime() {
  unsigned long e = getTimerElapsed();
  unsigned long r = (e < timerDuration) ? (timerDuration - e) : 0;
  char buf[8];
  sprintf(buf, "%02u:%02u", (unsigned)(r / 60000), (unsigned)((r % 60000) / 1000));
  return String(buf);
}
void updateTimer() {
  if (!timerRunning || timerFinished) return;
  if (getTimerElapsed() >= timerDuration) {
    timerRunning = false; timerFinished = true;
    timerElapsedBeforePause = timerDuration;
    notificationText = "Pomodoro session completed!";
    if (currentScreen != "snake" && currentScreen != "shooter") currentScreen = "timer";
  }
}
void startTimer() { if (!timerFinished && !timerRunning) { timerStartedAtMs = millis(); timerRunning = true; currentScreen = "timer"; } }
void pauseTimer() { if (timerRunning) { timerElapsedBeforePause += millis() - timerStartedAtMs; timerRunning = false; currentScreen = "timer"; } }
void resetTimer() { timerRunning = false; timerFinished = false; timerElapsedBeforePause = 0; timerStartedAtMs = 0; currentScreen = "timer"; }
void setTimerMode(String mode) {
  timerMode = mode;
  if      (mode == "short") timerDuration = 5UL  * 60UL * 1000UL;
  else if (mode == "long")  timerDuration = 15UL * 60UL * 1000UL;
  else                      timerDuration = 25UL * 60UL * 1000UL;
  resetTimer();
}

