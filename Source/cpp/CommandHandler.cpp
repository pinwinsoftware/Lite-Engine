#include "Includes.h"

void Console::HandleCommand(std::string input)
{
    size_t separator = input.find(' ');
    std::string command = input.substr(0, separator);
    std::string attribute;

    if (separator != std::string::npos) {
        attribute = input.substr(separator + 1);
    }

    // Single task commands

    if (command == "help") {
        console.Print("Commands list:                                  "); 
        console.Print("                                                ");
        console.Print("help            say             clear           ");
        console.Print("clearscreen     quit            version         ");
        console.Print("pause           restart         map             ");
        console.Print("changelevel     path            entities        ");
        console.Print("enemies         wait            god             ");
        console.Print("noclip          notarget        give            ");
        console.Print("take            die             attack          ");
        console.Print("moveforward     movebackward    moveright       ");
        console.Print("moveleft        turnright       turnleft        ");
        console.Print("run             hud             showmap         ");
        console.Print("console         menu            settings        ");
        console.Print("screensizeup    screensizedown  screenwidth     ");
        console.Print("screenheight    frametime       fov             ");
        console.Print("color           save            load            ");
        console.Print("pausecolor      cmdline         repeat          ");
        console.Print("bind            bindcommand     exec            ");
    }
    else if (command == "clear") {
        Clear();
    }
    else if (command == "clearscreen") {
        system("cls");
    }
    else if (command == "quit") {
       exit(0);
    }
    else if (command == "version") {
        console.Print("Lite Engine version " + version + "\nreleased " + releaseDate);
    }
    else if (command == "pause") {
        gamePaused = !gamePaused;
    }
    else if (command == "restart") {
        if (!LoadLevel(currentLevelName)) {
            gameComplete = true;
            levelComplete = false;
        }

        levelComplete = false;
    }
    else if (command == "path") {
        console.Print("Current search path: \n" + ledDirectory);
    }
    else if (command == "entities") {
        DebugPrintEntities(entities);
    }
    else if (command == "enemies") {
        DebugPrintEnemies(entities);
    }
    else if (command == "menu") {
        console.Toggle();
        std::cout << "\x1b[2J\x1b[H";
        resetConsoleColor();
        gameState = GameState::MENU;
    }
    else if (command == "settings") {
        console.Toggle();
        std::cout << "\x1b[2J\x1b[H";
        resetConsoleColor();
        Settings();
    }
    else if (command == "screensizeup") {
        if (screenWidth < 4096)
            screenWidth++;

        if (screenHeight < 4096)
            screenHeight++;

        ResizeScreen();

        console.Print("Screen resized to " + std::to_string(screenWidth) + "x" + std::to_string(screenHeight));
    }
    else if (command == "screensizedown") {
        if (screenWidth > 2)
            screenWidth--;

        if (screenHeight > 2)
            screenHeight--;

        ResizeScreen();

        console.Print("Screen resized to " + std::to_string(screenWidth) + "x" + std::to_string(screenHeight));
    }
    else if (command == "cmdline") {
        console.Print(launchParameters);
    }
    else if (command == "exec") {
        std::ifstream file("config.cfg");

        if (!file.is_open()) {
            return;
        }

        std::string line;

        while (std::getline(file, line)) {
            console.Print(line);
        }

        file.close();
    }

    // true/false commands

    else if (command == "god") {
        god = !god;

        if (god)
            console.Print("I'm fucking invincnble!");
        else
            console.Print("I'm fucking vincnble!");
    }
    else if (command == "noclip") {
        noclip = !noclip;

        if (noclip)
            console.Print("Collisions disabled");
        else
            console.Print("Collisions enabled");
    }
    else if (command == "notarget") {
        isTarget = !isTarget;

        if (isTarget)
            console.Print("NPC target search disabled");
        else
            console.Print("NPC target search enabled");
    }
    else if (command == "die") {
        console.Toggle();
        health = 0;
    }
    else if (command == "attack") {
        shoot = !shoot;
    }
    else if (command == "moveforward") {
        moveForward = !moveForward;
    }
    else if (command == "movebackward") {
        moveBackward = !moveBackward;
    }
    else if (command == "moveright") {
        moveRight = !moveRight;
    }
    else if (command == "moveleft") {
        moveLeft = !moveLeft;
    }
    else if (command == "turnright") {
        turnRight = !turnRight;
    }
    else if (command == "turnleft") {
        turnLeft = !turnLeft;
    }
    else if (command == "run") {
        commandRunning = !commandRunning;
    }
    else if (command == "hud") {
        showHUD = !showHUD;
    }
    else if (command == "showmap") {
        enableMap = !enableMap;
    }
    else if (command == "console") {
        console.Toggle();
    }
    else if (command == "mouse") {
        mouseOverride = !mouseOverride;
    }
    else if (command == "mouselock") {
        mouseLock = !mouseLock;
    }
    else if (command == "mousecontrol") {
        allowMouse = !allowMouse;
    }
    else if (command == "highlight") {
        textHighlight = !textHighlight;
    }

    // Bind command

    else if (command == "bind") {

        size_t separator = attribute.find(' ');

        if (separator == std::string::npos) {
            console.Print("Usage: bind <function> <key>");
            return;
        }

        std::string function = attribute.substr(0, separator);
        std::string key = attribute.substr(separator + 1);
        
        key.erase(0, key.find_first_not_of(' '));
        
        std::transform(function.begin(), function.end(), function.begin(), [](unsigned char c) { return std::tolower(c); });

        // Convert key name to uppercase
        std::transform(key.begin(), key.end(), key.begin(), [](unsigned char c) { return std::toupper(c); });

        auto binding = keyBindings.find(function);

        if (binding == keyBindings.end()) {
            console.Print("Unknown binding: " + function);
            return;
        }


        int keyValue;

        // First try interpreting the value as a numeric virtual-key code
        try {
            size_t pos;
            keyValue = std::stoi(key, &pos);

            if (pos != key.length())
                throw std::invalid_argument("Invalid key");
        }
        catch (...) {
            // Otherwise, interpret it as a key name
            auto keyCode = keyNames.find(key);

            if (keyCode == keyNames.end()) {
                console.Print("Unknown key: " + key);
                return;
            }

            keyValue = keyCode->second;
        }

        if (keyValue < 0 || keyValue > 255) {
            console.Print("Invalid key code");
            return;
        }

        *binding->second = keyValue;

        if (!loadingConfig)
            SaveConfig();

        if (devLog)
            console.Print("Bound " + function + " to " + key);
    }
    else if (command == "unbind") {

        std::string function = attribute;

        size_t first = function.find_first_not_of(" \t");
        size_t last = function.find_last_not_of(" \t");

        if (first == std::string::npos) {
            return;
        }

        function = function.substr(first, last - first + 1);

        // Convert to lowercase
        std::transform(function.begin(), function.end(), function.begin(), [](unsigned char c) { return std::tolower(c); });

        auto binding = keyBindings.find(function);

        if (binding == keyBindings.end()) {
            console.Print("Unknown binding: " + function);
            return;
        }

        // Unbind key
        *binding->second = 0;

        if (!loadingConfig)
            SaveConfig();

        if (devLog)
            console.Print("Unbound " + function);
    }
    else if (command == "unbindall") {

        moveForwardKey = 'W';
        moveBackwardKey = 'S';
        moveRightKey = 'D';
        moveLeftKey = 'A';

        turnRightKey = VK_LEFT;
        turnLeftKey = VK_RIGHT;

        attackKey = VK_LBUTTON;
        runKey = VK_SHIFT;
        mapKey = VK_TAB;
        monKey = 0;
        consoleKey = VK_OEM_3;
        pauseKey = VK_ESCAPE;

        moveForwardKey2 = 0;
        moveBackwardKey2 = 0;
        moveRightKey2 = 0;
        moveLeftKey2 = 0;

        turnRightKey2 = 0;
        turnLeftKey2 = 0;

        attackKey2 = VK_SPACE;
        runKey2 = 0;
        mapKey2 = 0;
        monKey2 = 0;
        consoleKey2 = 0;
        pauseKey2 = 0;

        if (!loadingConfig)
            SaveConfig();

        console.Print("All control bindings restored to defaults");
    }

    // controller bindings

    else if (command == "bindcontroller") {
        size_t separator = attribute.find(' ');
        if (separator == std::string::npos) {
            console.Print("Usage: bindcontroller <function> <button>");
            return;
        }

        std::string function = attribute.substr(0, separator);
        std::string key = attribute.substr(separator + 1);

        auto trim = [](std::string& s) {
            size_t first = s.find_first_not_of(" \t");
            size_t last = s.find_last_not_of(" \t");
            s = first == std::string::npos ? "" : s.substr(first, last - first + 1);
        };

        trim(function);
        trim(key);

        std::transform(function.begin(), function.end(), function.begin(), [](unsigned char c) { return std::tolower(c); });
        std::transform(key.begin(), key.end(), key.begin(), [](unsigned char c) { return std::toupper(c); });

        auto binding = controllerBindings.find(function);
        if (binding == controllerBindings.end()) {
            console.Print("Unknown controller binding: " + function);
            return;
        }

        int buttonValue = 0;

        try {
            size_t pos;
            buttonValue = std::stoi(key, &pos);

            if (pos != key.length())
                throw std::invalid_argument("Invalid button");
        }
        catch (...) {
            auto button = gamepadButtonNames.find(key);

            if (button == gamepadButtonNames.end()) {
                console.Print("Unknown controller button: " + key);
                return;
            }

            buttonValue = button->second;
        }

        *binding->second = buttonValue;

        if (!loadingConfig)
            SaveConfig();

        if (devLog)
            console.Print("Bound controller " + function + " to " + key);
    }
    else if (command == "unbindcontroller") {
        std::string function = attribute;

        size_t first = function.find_first_not_of(" \t");
        size_t last = function.find_last_not_of(" \t");

        if (first == std::string::npos)
            return;

        function = function.substr(first, last - first + 1);

        std::transform(function.begin(), function.end(), function.begin(), [](unsigned char c) { return std::tolower(c); });

        auto binding = controllerBindings.find(function);

        if (binding == controllerBindings.end()) {
            console.Print("Unknown controller binding: " + function);
            return;
        }

        *binding->second = 0;

        if (!loadingConfig)
            SaveConfig();

        if (devLog)
            console.Print("Unbound controller " + function);
    }
    else if (command == "unbindcontrollerall") {

        gamepadMoveForward = XINPUT_GAMEPAD_DPAD_UP;
        gamepadMoveBackward = XINPUT_GAMEPAD_DPAD_DOWN;
        gamepadMoveRight = XINPUT_GAMEPAD_DPAD_RIGHT;
        gamepadMoveLeft = XINPUT_GAMEPAD_DPAD_LEFT;

        gamepadNextWeapon = XINPUT_GAMEPAD_RIGHT_SHOULDER;
        gamepadPreviousWeapon = XINPUT_GAMEPAD_LEFT_SHOULDER;

        gamepadAttack = GP_RIGHT_TRIGGER;
        gamepadRun = GP_LEFT_TRIGGER;
        gamepadMap = XINPUT_GAMEPAD_BACK;
        gamepadPause = XINPUT_GAMEPAD_START;
        gamepadConsole = 0;

        if (!loadingConfig)
            SaveConfig();

        console.Print("All controller bindings restored to defaults");
    }

    else if (command == "bindcommand") {
        size_t separator = attribute.find(' ');

        if (separator == std::string::npos) {
            console.Print("Usage: bindcommand <key> <command>");
            return;
        }

        std::string key = attribute.substr(0, separator);
        std::string commandString = attribute.substr(separator + 1);

        // Remove leading spaces
        key.erase(0, key.find_first_not_of(' '));

        // Convert key name to uppercase
        std::transform(key.begin(), key.end(), key.begin(), [](unsigned char c) { return std::toupper(c); });

        int keyCode = 0;

        try {
            size_t pos;
            keyCode = std::stoi(key, &pos);

            if (pos != key.length())
                throw std::invalid_argument("Invalid key");
        }
        catch (...) {
            auto keyIt = keyNames.find(key);

            if (keyIt == keyNames.end()) {
                console.Print("Unknown key: " + key);
                return;
            }

            keyCode = keyIt->second;
        }

        if (keyCode < 1 || keyCode > 255) {
            console.Print("Invalid key");
            return;
        }

        // Remove leading spaces from command
        size_t first = commandString.find_first_not_of(" \t");

        if (first == std::string::npos) {
            console.Print("Missing command");
            return;
        }

        commandString.erase(0, first);

        // Store command
        commandBindings[keyCode] = commandString;

        if (!loadingConfig)
            SaveConfig();

        if (devLog)
            console.Print("Bound command to " + key);
    }
    else if (command == "unbindcommand") {

        std::string key = attribute;

        std::transform(key.begin(), key.end(), key.begin(), [](unsigned char c) { return std::toupper(c); });

        int keyCode;

        auto it = keyNames.find(key);

        if (it != keyNames.end())
            keyCode = it->second;
        else {
            try {
                size_t pos;
                keyCode = std::stoi(key, &pos);

                if (pos != key.length())
                    throw std::invalid_argument("Invalid key");
            }
            catch (...) {
                console.Print("Unknown key: " + key);
                return;
            }
        }

        // Validate virtual-key code
        if (keyCode < 1 || keyCode > 255) {
            console.Print("Invalid key code");
            return;
        }

        if (commandBindings.erase(keyCode)) {

            if (!loadingConfig)
                SaveConfig();

            console.Print("Unbound command from " + key);
        }
        else {
            console.Print("No command bound to " + key);
        }
    }
    else if (command == "unbindcommandall") {

        commandBindings.clear();

        if (!loadingConfig)
            SaveConfig();

        console.Print("All command bindings removed");
    }

    // Commands requiring an attribute

    else if (command == "say") {
        console.Print(attribute);
    }
    else if (command == "map") {
        if (!LoadLevel(attribute)) {
            console.Print("Map " + attribute + " not found");
        }

        levelComplete = false;
        gameComplete = false;
    }
    else if (command == "changelevel") {

        const LevelDefinition* definition = FindLevelDefinition(attribute);

        if (!definition) {
            console.Print("Map " + attribute + " not found");
            return;
        }

        x = definition->playerX;
        y = definition->playerY;
        angle = definition->playerAngle;

        currentLevelName = definition->mapName;

        if (!LoadMapFromLED(ledDirectory, definition->mapFile)) {
            console.Print("Failed to load " + attribute);
            return;
        }

        LoadEntities();

        kills = 0;
    }
    else if (command == "give") {

        const WeaponDefinition* weapon = FindWeaponDefinition(attribute);

        if (weapon) {
            int weaponId = weapon->id;

            if (weaponId < 1 || weaponId > 10) {
                console.Print("Invalid weapon");
                return;
            }

            hasWeapon[weaponId - 1] = true;

            console.Print("Equipped a " + weapon->name);
        }
        else if (attribute == "all") {

            for (int i = 0; i < 10; i++)
                hasWeapon[i] = true;

            console.Print("You are fully supplied");
        }
        else {
            console.Print("Weapon " + attribute + " is undefined");
        }
    }
    else if (command == "take") {

        const WeaponDefinition* weapon = FindWeaponDefinition(attribute);

        if (weapon) {

            int weaponId = weapon->id;

            if (weaponId < 1 || weaponId > 10) {
                console.Print("Invalid weapon");
                return;
            }

            hasWeapon[weaponId - 1] = false;

            if (GetCurrentWeapon() == weapon) {

                // Unequip current weapon
                SelectWeapon(-1);

                // Immediately find another available weapon
                for (int id = 1; id <= 10; id++) {

                    if (hasWeapon[id - 1]) {
                        SelectWeapon(id);
                        break;
                    }
                }
            }
            console.Print(weapon->name + " unequipped");
        }
        else if (attribute == "all") {

            for (int i = 0; i < 10; i++)
                hasWeapon[i] = false;

            console.Print("you're empty-handed");
        }
        else {
            console.Print("Weapon " + attribute + " is undefined");
        }
    }
    else if (command == "screenwidth") {
        screenWidth = std::stoi(attribute);

        ResizeScreen();

        if (!loadingConfig) {
            console.Print("Set screen width to " + attribute + " characters");
            SaveConfig();
        }
    }
    else if (command == "screenheight") {
        screenHeight = std::stoi(attribute);

        ResizeScreen();

        if (!loadingConfig) {
            console.Print("Set screen height to " + attribute + " characters");
            SaveConfig();
        }
    }
    else if (command == "frametime") {
        try {
            int newFrameTime = std::stoi(attribute);

            if (!loadingConfig && newFrameTime >= 1 && newFrameTime <= 256) {
                frameTime = newFrameTime;
                SaveConfig();
            }
            else {
                console.Print("Invalid frametime");
            }
        }
        catch (const std::exception&) {
            console.Print("Invalid frametime");
        }
    }
    else if (command == "fov") {

        float value = std::stof(attribute);

        if (value > 9 && value < 181)
            fov = value;
        else if (value < 9)
            console.Print("FOV too narrow");
        else if (value > 181)
            console.Print("FOV too wide");

        if (!loadingConfig)
            SaveConfig();
    }
    else if (command == "color") {
        if (attribute.length() == 2 &&
            isxdigit(attribute[0]) &&
            isxdigit(attribute[1]) &&
            toupper(attribute[0]) <= 'F' &&
            toupper(attribute[1]) <= 'F') {

            color = attribute;

            if (!loadingConfig)
                SaveConfig();
        }
        else {
            console.Print("Invalid color code");
        }
    }
    else if (command == "pausecolor") {
        if (attribute.length() == 2 &&
            isxdigit(attribute[0]) &&
            isxdigit(attribute[1]) &&
            toupper(attribute[0]) <= 'F' &&
            toupper(attribute[1]) <= 'F') {

            pauseColor = attribute;

            if (!loadingConfig)
                SaveConfig();
        }
        else {
            console.Print("Invalid color code");
        }
    }
    else if (command == "save") {

        std::string saveName = "saves/save.dat";

        if (!attribute.empty()) {
            saveName = attribute;
        }

        SaveGame(saveName);
    }
    else if (command == "load") {
        LoadGame(attribute);
    }
    else if (command == "sensa") {

        float value = std::stof(attribute);

        if (value > 1 && value < 100)
            turnSensitivity = std::stof(attribute);
        else
            console.Print("Invalid sensitivity");
    }
    else if (command == "mousesensa") {

        float value = std::stof(attribute);

        if (value > 0 && value < 2)
            mouseSensitivity = std::stof(attribute);
        else
            console.Print("Invalid sensitivity");
    }
    else if (command == "sticksensa") {

        float value = std::stof(attribute);

        if (value > 1 && value < 100)
            gamepadTurnSensitivity = std::stof(attribute);
        else
            console.Print("Invalid sensitivity");
    }

    // Special Commands

    else if (command == "wait") {

        int frames = attribute.empty() ? 1 : std::stoi(attribute);

        if (frames < 1) {
            console.Print("Invalid wait duration");
            return;
        }

        console.SetWaitFrames(frames);
    }
    else if (command == "repeat") {

        if (!recordingRepeat && !playingRepeat) {

            recordingRepeat = true;
            repeatCommands.clear();

            console.Print("Repeat recording started");
        }
        else if (recordingRepeat) {

            recordingRepeat = false;

            if (repeatCommands.empty()) {
                console.Print("No commands recorded");
                return;
            }

            playingRepeat = true;

            console.Print("Repeat started");
        }
        else {

            playingRepeat = false;
            repeatCommands.clear();

            console.Print("Repeat stopped");
        }
    }
    else {
        console.Print("Unknown command: " + command);
    }
}