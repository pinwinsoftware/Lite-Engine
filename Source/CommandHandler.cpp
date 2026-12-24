#include "WeaponsDefinitions.h"
#include "LevelDefinitions.h"
#include "MapLoader.h"
#include "PauseMenu.h"
#include "Renderer.h"
#include "Settings.h"
#include "Weapons.h"
#include "Console.h"
#include "Entity.h"
#include "Game.h"
#include "main.h"
#include "Menu.h"
#include "SaveGame.h"
#include "LoadGame.h"

void Console::HandleCommand(std::string input)
{
    size_t separator = input.find(' ');
    std::string command = input.substr(0, separator);
    std::string attribute;

    if (separator != std::string::npos) {
        attribute = input.substr(separator + 1);
    }

    if (command == "help") {
        console.Print("Commands list:                                  "); 
        console.Print("                                                ");
        console.Print("help            say             clear           ");
        console.Print("clearscreen     quit            version         ");
        console.Print("pause           restert         map             ");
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
    }
    else if (command == "say") {
        console.Print(attribute);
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
    else if (command == "path") {
        console.Print("Current search path: \n" + ledDirectory);
    }
    else if (command == "entities") {
        DebugPrintEntities(entities);
    }
    else if (command == "enemies") {
        DebugPrintEnemies(entities);
    }
    else if (command == "wait") {

        int frames = attribute.empty() ? 1 : std::stoi(attribute);

        if (frames < 1) {
            console.Print("Invalid wait duration");
            return;
        }

        console.SetWaitFrames(frames);
    }

    // Cheats
    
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
            console.Print("Weapon " + attribute + " not found");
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
            console.Print("Weapon " + attribute + " not found");
        }
    }
    else if (command == "die") {
        console.Toggle();
        health = 0;
    }
    
    // Gameplay commands
    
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
    else if (command == "menu") {
        console.Toggle();
        system("color 0f");
        system("cls");
        gameState = GameState::MENU;
    }
    else if (command == "settings") {
        console.Toggle();
        system("color 0f");
        system("cls");
        Settings();
    }
    
    // Configuration commands
    
    else if (command == "screensizeup") {
        if (screenWidth < 512)
            screenWidth++;

        if (screenHeight < 512)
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
    else if (command == "screenwidth") {
        screenWidth = std::stoi(attribute);
        console.Print("Set screen width to " + attribute + " characters");
        ResizeScreen();
    }
    else if (command == "screenheight") {
        screenHeight = std::stoi(attribute);
        console.Print("Set screen height to " + attribute + " characters");
        ResizeScreen();
    }
    else if (command == "frametime") {
        frameTime = std::stoi(attribute);
    }
    else if (command == "fov") {

        float value = std::stof(attribute);

        if (value > 9 && value < 181)
            fov = value;
        else if (value < 9)
            console.Print("FOV too narrow");
        else if (value > 181)
            console.Print("FOV too wide");
    }
    else if (command == "color") {
        if (attribute.length() == 2 &&
            isxdigit(attribute[0]) &&
            isxdigit(attribute[1]) &&
            toupper(attribute[0]) <= 'F' &&
            toupper(attribute[1]) <= 'F') {

            color = attribute;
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
    else if (command == "cmdline") {
        console.Print(launchParameters);
    }
    else {
        console.Print("Unknown command: " + command);
    }
}