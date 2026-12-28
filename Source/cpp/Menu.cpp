#include "Includes.h"

int menuIndex = 0;

void Menu() {
    gameComplete = false;
    XInputGetState(0, &gamepadState);
    restoreSystemCursor();

    positionxy(0, 0);
    std::cout << "=== Monster Shooter ===\n\n";
    std::cout << "Run DEMO\n\n";
    std::cout << "Settings\n";

    if (GetAsyncKeyState(VK_UP) & 0x8000) {
        if (menuIndex > 0) {
            menuIndex -= 2;
            Sleep(120);
            clearScreen();
        }
    }

    if (GetAsyncKeyState(VK_DOWN) & 0x8000) {
        if (menuIndex < 2) {
            menuIndex += 2;
            Sleep(120);
            clearScreen();
        }
    }

    positionxy(10, menuIndex + 2);
    std::cout << "<--";

    if ((GetAsyncKeyState(VK_RETURN) & 1) || (gamepadState.Gamepad.wButtons & XINPUT_GAMEPAD_START)) {
        if (!enterBlocked) {
            switch (menuIndex) {
            case 0:
                currentLevelName = "MAP01";

                clearScreen();

                gameFailed = false;
                gamePaused = false;

                if (LoadLevel(currentLevelName)) {
                    gameState = GameState::RUNNING;
                }
                break;
            case 2:
                clearScreen();
                gameState = GameState::SETTINGS;
                break;
            }
        }
        enterBlocked = false;
    }
}