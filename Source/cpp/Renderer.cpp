#include "Includes.h"

int frameTime = 16;

void clearScreen() {
    std::cout << "\x1b[2J\x1b[H";
}

void setConsoleColor(const std::string& hexColor) {
    // Converts "3f" -> 0x3F, "0f" -> 0x0F
    WORD attributes = static_cast<WORD>(std::stoul(hexColor, nullptr, 16));
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), attributes);
}

void Renderer() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    DrawCurrentWeapon();

    // reuse frame buffer
    static std::vector<CHAR_INFO> frameBuffer;

    const size_t frameSize = static_cast<size_t>(screenWidth) * screenHeight;

    if (frameBuffer.size() != frameSize) {
        frameBuffer.resize(frameSize);
    }

    // get current console attributes
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo{};
    WORD attributes = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;

    if (GetConsoleScreenBufferInfo(hConsole, &consoleInfo)) {
        attributes = consoleInfo.wAttributes;
    }

    // copy screen into frame buffer
    for (int row = 0; row < screenHeight; ++row) {
        for (int col = 0; col < screenWidth; ++col) {
            CHAR_INFO& cell = frameBuffer[static_cast<size_t>(row) * screenWidth + col];

            cell.Char.AsciiChar = screen[row][col];
            cell.Attributes = attributes;
        }
    }

    // source buffer dimensions
    COORD bufferSize = {
        static_cast<SHORT>(screenWidth),
        static_cast<SHORT>(screenHeight)
    };

    COORD bufferCoord = { 0, 0 };

    // destination rectangle
    SMALL_RECT writeRegion = {
        0, 0,
        static_cast<SHORT>(screenWidth - 1),
        static_cast<SHORT>(screenHeight - 1)
    };

    // render frame in one call
    WriteConsoleOutputA(
        hConsole,
        frameBuffer.data(),
        bufferSize,
        bufferCoord,
        &writeRegion
    );

    Sleep(frameTime);
}