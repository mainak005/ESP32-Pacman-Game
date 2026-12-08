
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>


#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST  14
#define TFT_MOSI 11
#define TFT_SCK  12
#define TFT_MISO 13

#define BTN_LEFT   4
#define BTN_RIGHT  5
#define BTN_UP     6
#define BTN_DOWN   7

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);



#define SCREEN_W 320
#define SCREEN_H 240

#define COLS 32
#define ROWS 22
#define TILE 10
#define OFFSET_Y 20

#define BLACK ILI9341_BLACK
#define BLUE  ILI9341_BLUE
#define YELLOW ILI9341_YELLOW
#define WHITE ILI9341_WHITE
#define RED   ILI9341_RED
#define PINK  ILI9341_MAGENTA
#define CYAN  ILI9341_CYAN
#define ORANGE ILI9341_ORANGE



bool walls[ROWS][COLS];
bool dots[ROWS][COLS];

int playerX = 1;
int playerY = 1;

int score = 0;
int lives = 3;

int totalDots = 0;
int collectedDots = 0;

bool gameOver = false;
bool gameWon = false;

unsigned long lastPlayerMove = 0;
unsigned long lastGhostMove = 0;
unsigned long lastAnimation = 0;

const unsigned long PLAYER_DELAY = 115;
const unsigned long GHOST_DELAY = 400;
const unsigned long ANIMATION_DELAY = 140;

bool mouthOpen = true;


struct Ghost {
  int x;
  int y;
  uint16_t color;
};

Ghost ghosts[3] = {
  {30, 20, RED},
  {30, 1, PINK},
  {1, 20, CYAN}
};


void generateMaze() {

  totalDots = 0;
  collectedDots = 0;

  for (int y = 0; y < ROWS; y++) {
    for (int x = 0; x < COLS; x++) {

      walls[y][x] = false;
      dots[y][x] = false;


      if (x == 0 || y == 0 ||
          x == COLS - 1 || y == ROWS - 1) {
        walls[y][x] = true;
      }
    }
  }


  for (int x = 2; x < 30; x++) {
    if (x != 8 && x != 16 && x != 24) {
      walls[5][x] = true;
    }
  }


  for (int x = 2; x < 30; x++) {
    if (x != 4 && x != 12 && x != 20 && x != 27) {
      walls[10][x] = true;
    }
  }


  for (int x = 2; x < 30; x++) {
    if (x != 8 && x != 16 && x != 24) {
      walls[15][x] = true;
    }
  }


  for (int y = 1; y < ROWS - 1; y++) {
    for (int x = 1; x < COLS - 1; x++) {

      if (!walls[y][x]) {
        dots[y][x] = true;
        totalDots++;
      }
    }
  }


  dots[1][1] = false;

  dots[20][30] = false;
  dots[1][30] = false;
  dots[20][1] = false;

  totalDots -= 4;
}


void drawTile(int x, int y) {

  int px = x * TILE;
  int py = y * TILE + OFFSET_Y;

  if (walls[y][x]) {

    tft.fillRect(
      px, py,
      TILE, TILE,
      BLUE
    );

    tft.drawRect(
      px, py,
      TILE, TILE,
      ILI9341_NAVY
    );

  } else {

    tft.fillRect(
      px, py,
      TILE, TILE,
      BLACK
    );

    if (dots[y][x]) {

      tft.fillCircle(
        px + 5,
        py + 5,
        1,
        WHITE
      );
    }
  }
}


void drawMaze() {

  tft.fillScreen(BLACK);

  for (int y = 0; y < ROWS; y++) {
    for (int x = 0; x < COLS; x++) {
      drawTile(x, y);
    }
  }
}


void drawHUD() {

  tft.fillRect(0, 0, SCREEN_W, OFFSET_Y, BLACK);

  tft.setTextSize(1);
  tft.setTextColor(YELLOW);

  tft.setCursor(5, 6);
  tft.print("SCORE:");
  tft.print(score);

  tft.setCursor(130, 6);
  tft.print("LIVES:");
  tft.print(lives);

  tft.setCursor(235, 6);
  tft.print("PAC-MAN");
}


void drawPlayer() {

  int px = playerX * TILE + 5;
  int py = playerY * TILE + OFFSET_Y + 5;

  tft.fillCircle(
    px, py,
    4,
    YELLOW
  );

  if (mouthOpen) {

    tft.fillTriangle(
      px, py,
      px + 5, py - 3,
      px + 5, py + 3,
      BLACK
    );
  }
}


void drawGhost(Ghost &g) {

  int px = g.x * TILE + 5;
  int py = g.y * TILE + OFFSET_Y + 5;

  tft.fillCircle(
    px, py - 1,
    4,
    g.color
  );

  tft.fillRect(
    px - 4, py - 1,
    8, 4,
    g.color
  );

  tft.fillCircle(px - 2, py - 1, 1, WHITE);
  tft.fillCircle(px + 2, py - 1, 1, WHITE);

  tft.fillCircle(px - 2, py - 1, 1, BLACK);
  tft.fillCircle(px + 2, py - 1, 1, BLACK);
}

void drawCharacters() {

  drawPlayer();

  for (int i = 0; i < 3; i++) {
    drawGhost(ghosts[i]);
  }
}


bool isWall(int x, int y) {

  if (x < 0 || x >= COLS ||
      y < 0 || y >= ROWS) {
    return true;
  }

  return walls[y][x];
}

void movePlayer(int dx, int dy) {

  int newX = playerX + dx;
  int newY = playerY + dy;

  if (isWall(newX, newY)) {
    return;
  }

  drawTile(playerX, playerY);

  playerX = newX;
  playerY = newY;

  if (dots[playerY][playerX]) {

    dots[playerY][playerX] = false;

    score += 10;
    collectedDots++;

    drawTile(playerX, playerY);
    drawHUD();
  }

  checkGhostCollision();

  if (collectedDots >= totalDots) {
    gameWon = true;
  }

  drawCharacters();
}


void readPlayerInput() {

  if (gameOver || gameWon) {
    return;
  }

  unsigned long now = millis();

  if (now - lastPlayerMove < PLAYER_DELAY) {
    return;
  }

  int dx = 0;
  int dy = 0;

  if (digitalRead(BTN_LEFT) == LOW) {
    dx = -1;
  }
  else if (digitalRead(BTN_RIGHT) == LOW) {
    dx = 1;
  }
  else if (digitalRead(BTN_UP) == LOW) {
    dy = -1;
  }
  else if (digitalRead(BTN_DOWN) == LOW) {
    dy = 1;
  }

  if (dx != 0 || dy != 0) {

    lastPlayerMove = now;
    movePlayer(dx, dy);
  }
}


void moveGhost(Ghost &g) {

  int directions[4][2] = {
    {0, -1},
    {0, 1},
    {-1, 0},
    {1, 0}
  };

  int available[4];
  int count = 0;

  for (int i = 0; i < 4; i++) {

    int nx = g.x + directions[i][0];
    int ny = g.y + directions[i][1];

    if (!isWall(nx, ny)) {
      available[count++] = i;
    }
  }

  if (count == 0) {
    return;
  }

  int choice = available[random(count)];

  drawTile(g.x, g.y);

  g.x += directions[choice][0];
  g.y += directions[choice][1];
}

void updateGhosts() {

  if (gameOver || gameWon) {
    return;
  }

  unsigned long now = millis();

  if (now - lastGhostMove < GHOST_DELAY) {
    return;
  }

  lastGhostMove = now;

  for (int i = 0; i < 3; i++) {
    moveGhost(ghosts[i]);
  }

  checkGhostCollision();

  drawCharacters();
}

void checkGhostCollision() {

  for (int i = 0; i < 3; i++) {

    if (playerX == ghosts[i].x &&
        playerY == ghosts[i].y) {

      lives--;

      drawHUD();

      if (lives <= 0) {
        gameOver = true;
        return;
      }

      drawTile(playerX, playerY);

      playerX = 1;
      playerY = 1;

      ghosts[i].x = 30;
      ghosts[i].y = 20;

      for (int j = 0; j < 3; j++) {
        drawTile(ghosts[j].x, ghosts[j].y);
      }

      drawCharacters();

      delay(250);
      return;
    }
  }
}

void updateAnimation() {

  unsigned long now = millis();

  if (now - lastAnimation >= ANIMATION_DELAY) {

    lastAnimation = now;
    mouthOpen = !mouthOpen;

    drawTile(playerX, playerY);
    drawPlayer();
  }
}


void showStartScreen() {

  tft.fillScreen(BLACK);

  tft.setTextSize(3);
  tft.setTextColor(YELLOW);

  tft.setCursor(65, 65);
  tft.print("PAC-MAN");

  tft.setTextSize(2);
  tft.setTextColor(WHITE);

  tft.setCursor(45, 125);
  tft.print("ESP32-S3 GAME");

  tft.setTextSize(1);
  tft.setCursor(65, 180);
  tft.print("Press any direction to start");
}

void showEndScreen() {

  tft.fillScreen(BLACK);

  tft.setTextSize(3);

  if (gameWon) {
    tft.setTextColor(YELLOW);
    tft.setCursor(75, 65);
    tft.print("YOU WIN!");
  }
  else {
    tft.setTextColor(RED);
    tft.setCursor(75, 65);
    tft.print("GAME OVER");
  }

  tft.setTextSize(2);
  tft.setTextColor(WHITE);

  tft.setCursor(95, 120);
  tft.print("SCORE: ");
  tft.print(score);

  tft.setTextSize(1);
  tft.setCursor(75, 180);
  tft.print("Reset simulation to play again");
}


void setup() {

  Serial.begin(115200);

  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);

  SPI.begin(
    TFT_SCK,
    TFT_MISO,
    TFT_MOSI,
    TFT_CS
  );

  tft.begin(40000000);
  tft.setRotation(1);
  tft.fillScreen(BLACK);

  randomSeed(analogRead(0));

  Serial.println("PAC-MAN INITIALIZING");

  generateMaze();

  showStartScreen();

  Serial.println("PAC-MAN READY");
}

void loop() {

  static bool started = false;

  if (!started) {

    if (digitalRead(BTN_LEFT) == LOW ||
        digitalRead(BTN_RIGHT) == LOW ||
        digitalRead(BTN_UP) == LOW ||
        digitalRead(BTN_DOWN) == LOW) {

      started = true;

      drawMaze();
      drawHUD();
      drawCharacters();

      delay(200);
    }

    return;
  }

  if (gameOver || gameWon) {

    static bool endScreenShown = false;

    if (!endScreenShown) {
      showEndScreen();
      endScreenShown = true;
    }

    return;
  }

  readPlayerInput();

  updateGhosts();

  updateAnimation();
}
