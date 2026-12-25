#pragma once
// ==========================================
// SHOOTER
// ==========================================
void shooterGameOver() {
  shooterRunning = false;
  if (!shooterOver) {
    shooterOver = true;
    if (shooterScore > shooterHighScore) {
      shooterHighScore = shooterScore;
      saveShooterBest(shooterHighScore);
    }
  }
}

void resetShooter() {
  playerX=61; shooterScore=0; shooterRunning=false; shooterOver=false; shooterLevel=1;
  for (int i = 0; i < 5; i++) {
    enemyX[i]=random(5,122); enemyY[i]=random(13,34); enemyActive[i]=(i<3);
    bulletActive[i]=false; bulletX[i]=0; bulletY[i]=0;
  }
}

void shooterMove(const String& dir) {
  if (dir == "left")  playerX = max(4,   playerX - 5);
  if (dir == "right") playerX = min(123, playerX + 5);
}

void shooterFire() {
  if (!shooterRunning || shooterOver) return;
  if (millis() - shooterLastShot < 250) return;
  shooterLastShot = millis();
  for (int i = 0; i < 5; i++) if (!bulletActive[i]) {
    bulletActive[i]=true; bulletX[i]=playerX; bulletY[i]=51; break;
  }
}

void updateShooter() {
  if (!shooterRunning || shooterOver) return;
  if (millis() - shooterLastStep < 55) return;
  shooterLastStep = millis();
  bool any = false;
  for (int i = 0; i < 5; i++) {
    if (enemyActive[i]) {
      any = true; enemyY[i]++;
      if (enemyY[i] >= 55) { shooterGameOver(); return; }
      if (abs(enemyX[i]-playerX) < 6 && enemyY[i] >= 49) { shooterGameOver(); return; }
    }
    if (bulletActive[i]) {
      bulletY[i] -= 3;
      if (bulletY[i] < 12) bulletActive[i] = false;
      for (int j = 0; j < 5; j++)
        if (enemyActive[j] && abs(bulletX[i]-enemyX[j]) < 6 && abs(bulletY[i]-enemyY[j]) < 5) {
          enemyActive[j]=false; bulletActive[i]=false;
          shooterScore += 10;
        }
    }
  }
  if (!any) {
    shooterLevel++;
    for (int i = 0; i < 5; i++) { enemyActive[i]=true; enemyX[i]=random(5,122); enemyY[i]=random(13,25); }
  }
}

