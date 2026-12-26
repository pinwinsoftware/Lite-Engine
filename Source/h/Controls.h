#pragma once
#include "Includes.h"

extern int moveForwardKey;
extern int moveBackwardKey;
extern int moveRightKey;
extern int moveLeftKey;
extern int turnRightKey;
extern int turnLeftKey;
extern int attackKey;
extern int mapKey;
extern int consoleKey;
extern int pauseKey;

extern int moveForwardKey2;
extern int moveBackwardKey2;
extern int moveRightKey2;
extern int moveLeftKey2;
extern int turnRightKey2;
extern int turnLeftKey2;
extern int attackKey2;
extern int mapKey2;
extern int consoleKey2;
extern int pauseKey2;

extern std::unordered_map<std::string, int*> keyBindings;
extern std::unordered_map<std::string, int> keyNames;

extern std::unordered_map<int, std::string> commandBindings;
extern std::unordered_map<int, bool> commandKeyStates;

void ReadPlayerControls(float speed, float moveX, float moveY);
void ReadCommandBindings();