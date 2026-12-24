#include "LaunchParameters.h"

#include "Renderer.h"
#include "Console.h"
#include "Game.h"
#include "main.h"

#include <iostream>
#include <string>
#include <vector>
#include <cctype>

void SetConsoleDimensions(int width, int height) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO info;

    if (!GetConsoleScreenBufferInfo(hConsole, &info))
        return;

    COORD bufferSize;
    bufferSize.X = static_cast<SHORT>(width);
    bufferSize.Y = static_cast<SHORT>(height);

    SMALL_RECT window;
    window.Left = 0;
    window.Top = 0;
    window.Right = static_cast<SHORT>(width - 1);
    window.Bottom = static_cast<SHORT>(height - 1);

    SetConsoleWindowInfo(hConsole, TRUE, &window);

    if (SetConsoleScreenBufferSize(hConsole, bufferSize)) {
        SetConsoleWindowInfo(hConsole, TRUE, &window);
    }
}

void LaunchParameters(int argc, char* argv[]) {

    launchParameters.clear();

    for (int i = 0; i < argc; i++) {

        if (!launchParameters.empty())
            launchParameters += " ";

        launchParameters += argv[i];
    }

    for (int i = 1; i < argc; i++) {
        std::string attribute = argv[i];

        if (!attribute.empty() && attribute[0] == '+') {
            std::string command = attribute.substr(1);

            while (i + 1 < argc && argv[i + 1][0] != '-' && argv[i + 1][0] != '+') {
                command += " ";
                command += argv[++i];
            }

            if (!command.empty())
                console.QueueCommand(command);

            continue;
        }

        // Parameters
        if (attribute == "-width" && i + 1 < argc) {
            int value = std::stoi(argv[++i]);

            if (value >= 2 && value <= 512)
                screenWidth = value;
        }
        else if (attribute == "-height" && i + 1 < argc) {
            int value = std::stoi(argv[++i]);

            if (value >= 2 && value <= 512)
                screenHeight = value;

        }
        else if (attribute == "-color" && i + 1 < argc) {
            std::string value = argv[++i];

            if (value.size() == 2 &&
                std::isxdigit(static_cast<unsigned char>(value[0])) &&
                std::isxdigit(static_cast<unsigned char>(value[1]))) {

                color = value;
            }
        }
        else if (attribute == "-zoom" && i + 1 < argc) { // supported only on conhost.exe
            int value = std::stoi(argv[++i]);

            if (value >= 1 && value <= 100) {
                HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

                CONSOLE_FONT_INFOEX font = {};
                font.cbSize = sizeof(font);

                if (GetCurrentConsoleFontEx(consoleHandle, FALSE, &font)) {
                    font.dwFontSize.Y = static_cast<SHORT>(value);
                    SetCurrentConsoleFontEx(consoleHandle, FALSE, &font);
                }
            }
        }
        else if (attribute == "-fullscreen") { // supported only on conhost.exe
            HWND hwnd = GetConsoleWindow();

            if (hwnd) {
                ShowWindow(hwnd, SW_MAXIMIZE);
            }
        }
        else if (attribute == "-window") { // supported only on conhost.exe
            HWND hwnd = GetConsoleWindow();

            if (hwnd) {
                ShowWindow(hwnd, SW_RESTORE);
            }
        }
        else if (attribute == "-conwidth" && i + 1 < argc) { // supported only on conhost.exe
            int value = std::stoi(argv[++i]);

            if (value >= 2 && value <= 512) {
                screenWidth = value;
                SetConsoleDimensions(screenWidth, screenHeight);
            }
        }
        else if (attribute == "-conheight" && i + 1 < argc) { // supported only on conhost.exe
            int value = std::stoi(argv[++i]);

            if (value >= 2 && value <= 512) {
                screenHeight = value;
                SetConsoleDimensions(screenWidth, screenHeight);
            }
        }
        else if (attribute == "-nomouse") {
            allowMouse = false;
        }
        else if (attribute == "-condebug") {
            consoleLog = true;
        }
        else if (attribute == "-developer") {
            devLog = true;
        }
        else if (attribute == "-led" && i + 1 < argc) {
            ledDirectory = argv[++i];
        }
        else if (attribute == "-safe") {
            screenWidth = 100;
            screenHeight = 25;
            frameTime = 24;
            fov = 50;
        }
    }
}