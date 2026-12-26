#include "Includes.h"

int moveForwardKey = 'W';
int moveBackwardKey = 'S';
int moveRightKey = 'D';
int moveLeftKey = 'A';
int turnRightKey = VK_LEFT;
int turnLeftKey = VK_RIGHT;
int attackKey = VK_LBUTTON;
int mapKey = VK_TAB;
int consoleKey = VK_OEM_3;
int pauseKey = VK_ESCAPE;

int moveForwardKey2 = 0;
int moveBackwardKey2 = 0;
int moveRightKey2 = 0;
int moveLeftKey2 = 0;
int turnRightKey2 = 0;
int turnLeftKey2 = 0;
int attackKey2 = VK_SPACE;
int mapKey2 = 0;
int consoleKey2 = 0;
int pauseKey2 = 0;

std::unordered_map<std::string, int*> keyBindings = {
    {"moveforwardkey", &moveForwardKey},
    {"movebackwardkey", &moveBackwardKey},
    {"moverightkey", &moveRightKey},
    {"moveleftkey", &moveLeftKey},

    {"turnrightkey", &turnRightKey},
    {"turnleftkey", &turnLeftKey},

    {"attackkey", &attackKey},
    {"mapkey", &mapKey},
    {"consolekey", &consoleKey},
    {"pausekey", &pauseKey},

    {"moveforwardkey2", &moveForwardKey2},
    {"movebackwardkey2", &moveBackwardKey2},
    {"moverightkey2", &moveRightKey2},
    {"moveleftkey2", &moveLeftKey2},

    {"turnrightkey2", &turnRightKey2},
    {"turnleftkey2", &turnLeftKey2},

    {"attackkey2", &attackKey2},
    {"mapkey2", &mapKey2},
    {"consolekey2", &consoleKey2},
    {"pausekey2", &pauseKey2}
};

std::unordered_map<std::string, int> keyNames = {
    // Letters
    {"A", 'A'}, {"B", 'B'}, {"C", 'C'}, {"D", 'D'},
    {"E", 'E'}, {"F", 'F'}, {"G", 'G'}, {"H", 'H'},
    {"I", 'I'}, {"J", 'J'}, {"K", 'K'}, {"L", 'L'},
    {"M", 'M'}, {"N", 'N'}, {"O", 'O'}, {"P", 'P'},
    {"Q", 'Q'}, {"R", 'R'}, {"S", 'S'}, {"T", 'T'},
    {"U", 'U'}, {"V", 'V'}, {"W", 'W'}, {"X", 'X'},
    {"Y", 'Y'}, {"Z", 'Z'},

    // Numbers
    {"0", '0'}, {"1", '1'}, {"2", '2'}, {"3", '3'},
    {"4", '4'}, {"5", '5'}, {"6", '6'}, {"7", '7'},
    {"8", '8'}, {"9", '9'},

    // Special keys
    {"SPACE", VK_SPACE},
    {"ENTER", VK_RETURN},
    {"RETURN", VK_RETURN},
    {"ESC", VK_ESCAPE},
    {"ESCAPE", VK_ESCAPE},
    {"TAB", VK_TAB},
    {"BACKSPACE", VK_BACK},
    {"DELETE", VK_DELETE},
    {"INSERT", VK_INSERT},

    // Modifiers
    {"SHIFT", VK_SHIFT},
    {"CTRL", VK_CONTROL},
    {"CONTROL", VK_CONTROL},
    {"ALT", VK_MENU},

    // Navigation
    {"LEFT", VK_LEFT},
    {"RIGHT", VK_RIGHT},
    {"UP", VK_UP},
    {"DOWN", VK_DOWN},
    {"HOME", VK_HOME},
    {"END", VK_END},
    {"PAGEUP", VK_PRIOR},
    {"PAGEDOWN", VK_NEXT},

    // Function keys
    {"F1", VK_F1},
    {"F2", VK_F2},
    {"F3", VK_F3},
    {"F4", VK_F4},
    {"F5", VK_F5},
    {"F6", VK_F6},
    {"F7", VK_F7},
    {"F8", VK_F8},
    {"F9", VK_F9},
    {"F10", VK_F10},
    {"F11", VK_F11},
    {"F12", VK_F12},

    // Other
    {"CAPSLOCK", VK_CAPITAL},
    {"NUMLOCK", VK_NUMLOCK},
    {"SCROLLLOCK", VK_SCROLL},
    {"PRINTSCREEN", VK_SNAPSHOT},
    {"PAUSE", VK_PAUSE},
    {"GRAVE", VK_OEM_3},

    // Mouse buttons
    {"MOUSE1", VK_LBUTTON },
    {"MOUSE2", VK_RBUTTON},
    {"MOUSE3", VK_MBUTTON},
    {"MOUSE4", VK_XBUTTON1},
    {"MOUSE5", VK_XBUTTON2}
};

std::unordered_map<int, std::string> commandBindings;
std::unordered_map<int, bool> commandKeyStates;

bool tildeWasPressed = false;

void ReadPlayerControls(float speed, float moveX, float moveY) {

    float dx = 0.0f;
    float dy = 0.0f;

    const WeaponDefinition* weapon = GetCurrentWeapon();
    
    if (!gamePaused) {
        if (!console.IsActive()) {
            // Movement
            if (GetAsyncKeyState(moveForwardKey) & 0x8000 ||
                GetAsyncKeyState(moveForwardKey2) & 0x8000) {
                dx += moveX * speed;
                dy += moveY * speed;
            }
            if (GetAsyncKeyState(moveBackwardKey) & 0x8000 ||
                GetAsyncKeyState(moveBackwardKey2) & 0x8000) {
                dx -= moveX * speed;
                dy -= moveY * speed;
            }
            if (GetAsyncKeyState(moveRightKey) & 0x8000 ||
                GetAsyncKeyState(moveRightKey2) & 0x8000) {
                dx -= moveY * speed;
                dy += moveX * speed;
            }
            if (GetAsyncKeyState(moveLeftKey) & 0x8000 ||
                GetAsyncKeyState(moveLeftKey2) & 0x8000) {
                dx += moveY * speed;
                dy -= moveX * speed;
            }

            if (GetAsyncKeyState(turnRightKey) & 0x8000 || GetAsyncKeyState(turnRightKey2) & 0x8000) angle -= 4.f;
            if (GetAsyncKeyState(turnLeftKey) & 0x8000 || GetAsyncKeyState(turnLeftKey2) & 0x8000) angle += 4.f;

            if (GetAsyncKeyState(mapKey) & 0x8000 || GetAsyncKeyState(mapKey2) & 0x8000 || enableMap) {
                DrawMap();
            }

            if (GetAsyncKeyState(attackKey) & 0x8000 || GetAsyncKeyState(attackKey2) & 0x8000) {
                if (!gamePaused && shootTimer <= 0 && weapon != nullptr) {
                    if (!weapon->ranged || ammo > 0) {
                        Attack();

                        if (weapon->ranged) {
                            ammo--;
                        }

                        GunFrame = 2;
                        gunFrameTimer = 7;

                        shootTimer = (int)(weapon->speed * 1000.0f / 16.0f);

                        if (shootTimer < 1)
                            shootTimer = 1;
                    }
                }
            }

            for (int id = 1; id <= 9; ++id) {
                if ((GetAsyncKeyState('0' + id) & 1) && hasWeapon[id - 1]) {
                    SelectWeapon(id);
                }
            }

            if ((GetAsyncKeyState('0') & 1) && hasWeapon[9]) {
                SelectWeapon(10);
            }
        }

        if (moveForward) {
            dx += moveX * speed;
            dy += moveY * speed;
        }
        if (moveBackward) {
            dx -= moveX * speed;
            dy -= moveY * speed;
        }
        if (moveRight) {
            dx -= moveY * speed;
            dy += moveX * speed;
        }
        if (moveLeft) {
            dx += moveY * speed;
            dy -= moveX * speed;
        }

        // Player X movement

        float newX = x + dx;
        float newY = y + dy;

        char xTile = GetMapCell((int)newX, (int)y);

        if (newX >= 0 && newY >= 0 && (int)y < currentMap->height && (int)y < currentMap->width.size() &&
            newX < currentMap->width[(int)y].size() && (noclip || (!PlayerCollidingWithEnemy(newX, y) && xTile == ' '))) {
            x = newX;
        }

        // Player Y movement

        char yTile = GetMapCell((int)x, (int)newY);

        if (newY >= 0 && newY < currentMap->height && (int)newY < currentMap->width.size() && x >= 0 &&
            (int)x < currentMap->width[(int)newY].size() && (noclip || (!PlayerCollidingWithEnemy(x, newY) && yTile == ' '))) {
            y = newY;
        }

        if (turnRight) angle += 4.f;
        if (turnLeft) angle -= 4.f;

        if (!gamePaused && shoot && shootTimer <= 0 && weapon != nullptr) {
            if (!weapon->ranged || ammo > 0) {
                Attack();

                if (weapon->ranged) {
                    ammo--;
                }

                GunFrame = 2;
                gunFrameTimer = 7;

                shootTimer = (int)(weapon->speed * 1000.0f / 16.0f);

                if (shootTimer < 1)
                    shootTimer = 1;
            }
        }

        // Weapon cooldown
        if (shootTimer > 0) {
            shootTimer--;
        }

        // Weapon animation
        if (gunFrameTimer > 0) {
            gunFrameTimer--;

            if (gunFrameTimer == 0) {
                GunFrame = 1;
            }
        }
    }

    bool tildePressed = GetAsyncKeyState(consoleKey) & 0x8000|| GetAsyncKeyState(consoleKey2) & 0x8000;

    if (tildePressed && !tildeWasPressed) {
        console.Toggle();
    }

    tildeWasPressed = tildePressed;
}

void ReadCommandBindings() {
    if (console.IsActive())
        return;

    for (const auto& binding : commandBindings) {
        int key = binding.first;

        if (key == 0)
            continue;

        bool pressed = (GetAsyncKeyState(key) & 0x8000) != 0;
        bool& wasPressed = commandKeyStates[key];

        if (pressed && !wasPressed) {
            console.QueueCommand(binding.second);
        }

        wasPressed = pressed;
    }
}