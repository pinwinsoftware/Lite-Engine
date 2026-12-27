#pragma once
#include "Includes.h"

extern int moveForwardKey;
extern int moveBackwardKey;
extern int moveRightKey;
extern int moveLeftKey;
extern int turnRightKey;
extern int turnLeftKey;
extern int attackKey;
extern int runKey;
extern int mapKey;
extern int monKey;
extern int consoleKey;
extern int pauseKey;

extern int moveForwardKey2;
extern int moveBackwardKey2;
extern int moveRightKey2;
extern int moveLeftKey2;
extern int turnRightKey2;
extern int turnLeftKey2;
extern int attackKey2;
extern int runKey2;
extern int mapKey2;
extern int monKey2;
extern int consoleKey2;
extern int pauseKey2;

extern int gamepadMoveForward;
extern int gamepadMoveBackward;
extern int gamepadMoveRight;
extern int gamepadMoveLeft;

extern int gamepadNextWeapon;
extern int gamepadPreviousWeapon;

extern int gamepadAttack;
extern int gamepadRun;
extern int gamepadMap;
extern int gamepadPause;
extern int gamepadConsole;

extern bool blockcontroller;

extern float turnSensitivity;
extern float gamepadTurnSensitivity;

constexpr int GP_LEFT_TRIGGER = 0x10000;
constexpr int GP_RIGHT_TRIGGER = 0x20000;

extern XINPUT_STATE gamepadState;

extern std::unordered_map<std::string, int*> keyBindings;
extern std::unordered_map<std::string, int> keyNames;

extern std::unordered_map<int, std::string> commandBindings;
extern std::unordered_map<int, bool> commandKeyStates;
extern std::unordered_map<std::string, int> gamepadButtonNames;
extern std::unordered_map<std::string, int*> controllerBindings;

void ReadPlayerControls(float speed, float moveX, float moveY);
bool GamepadBindingPressed(int binding);
void ReadCommandBindings();
void UpdateGamepad();