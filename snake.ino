#include <LedControl.h>

// LED Matrix connections: DIN, CLK, CS, NumDevices
LedControl lc = LedControl(12, 11, 10, 1);

// Joystick pins
#define VRx A0
#define VRy A1

// Matrix size
#define SIZE 8
#define MAX_LEN 32

// Directions
enum Direction { UP, DOWN, LEFT, RIGHT };
Direction dir = RIGHT;

// Snake
int snakeX[MAX_LEN], snakeY[MAX_LEN];
int length = 3;

// Fruit
int fruitX, fruitY;

unsigned long lastMove = 0;
int speedDelay = 1000; // ms

bool gameOver = false;

void setup() {
  lc.shutdown(0, false);
  lc.setIntensity(0, 4);
  lc.clearDisplay(0);

  // Joystick input
  pinMode(VRx, INPUT);
  pinMode(VRy, INPUT);

  // Init snake in center
  int startX = SIZE / 2;
  int startY = SIZE / 2;
  for (int i = 0; i < length; i++) {
    snakeX[i] = startX - i;
    snakeY[i] = startY;
  }

  spawnFruit();
}

void loop() {
  if (gameOver) return;

  // Step timing
  if (millis() - lastMove > speedDelay) {
    readInput();
    moveSnake();

    if (isCollision()) {
      showGameOver();
      gameOver = true;
      return;
    }

    if (ateFruit()) {
      growSnake();
      spawnFruit();
      speedDelay = max(100, speedDelay - 10);
    }

    draw();
    lastMove = millis();
  }
}

void readInput() {
  int x = analogRead(VRx);
  int y = analogRead(VRy);

  if (x < 300 && dir != RIGHT) dir = LEFT;
  else if (x > 700 && dir != LEFT) dir = RIGHT;
  else if (y < 300 && dir != DOWN) dir = DOWN;
  else if (y > 700 && dir != UP) dir = UP;
}

void moveSnake() {
  // shift body
  for (int i = length - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }

  if (dir == RIGHT) snakeX[0]++;
  else if (dir == LEFT) snakeX[0]--;
  else if (dir == UP) snakeY[0]--;
  else if (dir == DOWN) snakeY[0]++;
}

bool isCollision() {
  // wall
  if (snakeX[0] < 0 || snakeX[0] >= SIZE || snakeY[0] < 0 || snakeY[0] >= SIZE)
    return true;

  // self
  for (int i = 1; i < length; i++) {
    if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i])
      return true;
  }
  return false;
}

bool ateFruit() {
  return (snakeX[0] == fruitX && snakeY[0] == fruitY);
}

void growSnake() {
  if (length < MAX_LEN) {
    snakeX[length] = snakeX[length - 1];
    snakeY[length] = snakeY[length - 1];
    length++;
  }
}

void spawnFruit() {
  bool valid;
  do {
    valid = true;
    fruitX = random(0, SIZE);
    fruitY = random(0, SIZE);
    for (int i = 0; i < length; i++) {
      if (snakeX[i] == fruitX && snakeY[i] == fruitY) {
        valid = false;
        break;
      }
    }
  } while (!valid);
}

void draw() {
  lc.clearDisplay(0);

  // snake
  for (int i = 0; i < length; i++) {
    lc.setLed(0, snakeY[i], snakeX[i], true);
  }

  // fruit
  lc.setLed(0, fruitY, fruitX, true);
}

void showGameOver() {
  for (int k = 0; k < 3; k++) {
    lc.clearDisplay(0);
    delay(200);
    for (int y = 0; y < SIZE; y++)
      for (int x = 0; x < SIZE; x++)
        lc.setLed(0, y, x, true);
    delay(200);
  }
  lc.clearDisplay(0);
}
