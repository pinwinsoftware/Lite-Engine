#pragma once
#include "Includes.h"

extern int GunFrame;
extern int shootTimer;
extern int gunFrameTimer;

extern int coins;
extern int totalCoins;

extern int kills;
extern int totalEnemies;

extern int GunFrame;

extern float fov;
extern float mouseSensitivity;

extern bool hasWeapon[10];

extern bool levelComplete;
extern bool gameComplete;
extern bool gameFailed;

extern bool god;
extern bool noclip;
extern bool isTarget;

extern bool shoot;

extern bool turnRight;
extern bool turnLeft;

extern bool commandRunning;

extern bool moveForward;
extern bool moveBackward;
extern bool moveRight;
extern bool moveLeft;

extern bool showHUD;
extern bool enableMap;

extern bool allowMouse;

extern bool cursorHidden;
extern bool mouseOverride;
extern bool mouseLock;
extern bool textHighlight;

void Game();
void LoadEntities();
void getMapEntities();
void ResizeScreen();

char GetMapCell(int x, int y);

int RollDice(int amount, int sides);

struct Map;
extern Map* currentMap;

bool LoadLevel(const std::string& levelName);
bool DefineExit(float playerX, float playerY);
bool PlayerCollidingWithEnemy(float playerX, float playerY);