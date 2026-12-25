#pragma once
// ==========================================
// SNAKE
// ==========================================
void snakeGameOver() {
  snakeRunning = false;
  if (!snakeOver) {
    snakeOver = true;
    if (snakeScore > snakeHighScore) {
      snakeHighScore = snakeScore;
      saveSnakeBest(snakeHighScore);
    }
  }
}

void placeFood() {
  bool ok = false;
  while (!ok) {
    foodX = random(0, GRID_W); foodY = random(0, GRID_H); ok = true;
    for (int i = 0; i < snakeLength; i++)
      if (snakeX[i] == foodX && snakeY[i] == foodY) { ok = false; break; }
  }
}

void resetSnake() {
  snakeLength = 4;
  snakeX[0]=10; snakeY[0]=6; snakeX[1]=9; snakeY[1]=6;
  snakeX[2]=8;  snakeY[2]=6; snakeX[3]=7; snakeY[3]=6;
  snakeDX=1; snakeDY=0;
  snakeScore=0; snakeRunning=false; snakeOver=false; snakeStepMs=145;
  placeFood();
}

void snakeTurn(const String& dir) {
  if      (dir == "up"    && snakeDY !=  1) { snakeDX= 0; snakeDY=-1; }
  else if (dir == "down"  && snakeDY != -1) { snakeDX= 0; snakeDY= 1; }
  else if (dir == "left"  && snakeDX !=  1) { snakeDX=-1; snakeDY= 0; }
  else if (dir == "right" && snakeDX != -1) { snakeDX= 1; snakeDY= 0; }
}

void updateSnake() {
  if (!snakeRunning || snakeOver) return;
  if (millis() - snakeLastStep < snakeStepMs) return;
  snakeLastStep = millis();
  int nx = snakeX[0] + snakeDX, ny = snakeY[0] + snakeDY;
  if (nx < 0 || nx >= GRID_W || ny < 0 || ny >= GRID_H) { snakeGameOver(); return; }

  bool ate = (nx == foodX && ny == foodY);
  int checkLen = ate ? snakeLength : snakeLength - 1;
  for (int i = 0; i < checkLen; i++)
    if (snakeX[i] == nx && snakeY[i] == ny) { snakeGameOver(); return; }

  if (ate && snakeLength < MAX_SNAKE - 1) snakeLength++;
  for (int i = snakeLength - 1; i > 0; i--) { snakeX[i] = snakeX[i-1]; snakeY[i] = snakeY[i-1]; }
  snakeX[0] = nx; snakeY[0] = ny;
  if (ate) { snakeScore += 10; snakeStepMs = max(65UL, snakeStepMs - 3); placeFood(); }
}

