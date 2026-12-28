#pragma once
#include <vector>
#include <string>
#include <windows.h>

void positionxy(short x, short y);
void restoreSystemCursor();
void hideSystemCursor();
void EnableMouse();
void DisableConsoleSelection();
void UpdateConsoleMouseMode();

extern float pi;
extern float x;
extern float y;
extern float angle;

extern int health;
extern int ammo;
extern int screenHeight;
extern int screenWidth;

extern bool enterBlocked;
extern bool loadingConfig;

extern std::vector<std::vector<char>> screen;

struct Map {
    std::vector<std::string> width;
    int height;
};

extern Map* currentMap;
extern POINT lastMouse;

enum class GameState {
    MENU,
    SETTINGS,
    RUNNING
};

extern GameState gameState;
extern std::string launchParameters;
extern std::string currentLevelName;
extern std::string version;
extern std::string releaseDate;
extern std::string ledDirectory;
extern std::string pauseColor;
extern std::string color;

extern std::atomic<bool> g_blockShiftClick;