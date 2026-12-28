#include "Includes.h"

Console console;

std::queue<std::string> commandQueue;

bool consoleLog = false;
bool devLog = false;

void Console::Toggle() {
    state = (state == ConsoleState::Active)
        ? ConsoleState::Inactive
        : ConsoleState::Active;

    if (Active()) {
        FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
        restoreSystemCursor();
    }
    else {
        if (!mouseOverride)
            hideSystemCursor();
    }
}


bool Console::Active() const {
    return state == ConsoleState::Active;
}

std::vector<std::string> WrapText(const std::string& message, int width) {

    std::vector<std::string> lines;
    std::istringstream input(message);

    std::string paragraph;

    while (std::getline(input, paragraph, '\n')) {

        std::string currentLine;

        for (char c : paragraph) {

            currentLine += c;

            if (currentLine.length() >= width) {

                size_t lastSpace = currentLine.find_last_of(' ');

                if (lastSpace != std::string::npos && lastSpace > 0) {

                    lines.push_back(currentLine.substr(0, lastSpace));
                    currentLine = currentLine.substr(lastSpace + 1);

                }
                else {

                    lines.push_back(currentLine);
                    currentLine.clear();

                }
            }
        }

        if (!currentLine.empty()) {
            lines.push_back(currentLine);
        }
        else if (paragraph.empty()) {
            lines.push_back("");
        }
    }

    return lines;
}

void Console::Render() {
    restoreSystemCursor();

    // Clear console area
    for (int y = 0; y < screenHeight / 2; y++) {
        for (int x = 0; x < screenWidth; x++) {
            screen[y][x] = ' ';
        }
    }

    // Draw separator
    const int separatorY = screenHeight / 2;

    for (int x = 0; x < screenWidth; x++) {
        screen[separatorY][x] = char(196);
    }

    int currentY = separatorY - 2;

    // Newest messages first
    for (int messageIndex = static_cast<int>(history.size()) - 1;
        messageIndex >= 0; messageIndex--) {

        const std::vector<std::string> lines = WrapText(history[messageIndex], screenWidth);

        int rows = static_cast<int>(lines.size());

        // Draw wrapped lines
        for (int lineIndex = 0; lineIndex < rows; lineIndex++) {

            int drawY = currentY - rows + 1 + lineIndex;

            if (drawY < 0)
                continue;

            for (int charIndex = 0; charIndex < lines[lineIndex].length(); charIndex++) {
                screen[drawY][charIndex] = lines[lineIndex][charIndex];
            }
        }

        // Move upwards for the next message
        currentY -= rows;

        if (currentY < 0)
            break;
    }

    int inputY = separatorY - 1;

    screen[inputY][0] = '>';

    // Calculate horizontal scrolling
    int maxInputWidth = screenWidth - 2;
    int inputOffset = 0;

    if (input.length() > maxInputWidth) {
        inputOffset = static_cast<int>(input.length()) - maxInputWidth;
    }

    // Draw input
    for (int i = inputOffset; i < input.length(); i++) {
        int screenX = i - inputOffset + 2;

        screen[inputY][screenX] = input[i];
    }
}

void Console::SaveConsoleLog() {

    std::ofstream file("lconsole.log", std::ios::out | std::ios::trunc);

    if (!file.is_open())
        return;

    for (const std::string& message : history) {
        file << message << '\n';
    }

    file.close();
}

void Console::Print(const std::string& message) {

    history.push_back(message);

    if (consoleLog)
        SaveConsoleLog();
}

void Console::HandleInput() {

    if (!Active())
        return;

    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);

    INPUT_RECORD events[64];
    DWORD eventCount = 0;

    if (!PeekConsoleInputW(hInput, events, 64, &eventCount))
        return;

    if (eventCount == 0)
        return;

    if (!ReadConsoleInputW(hInput, events, eventCount, &eventCount))
        return;

    for (DWORD i = 0; i < eventCount; i++) {

        if (events[i].EventType != KEY_EVENT)
            continue;

        KEY_EVENT_RECORD key = events[i].Event.KeyEvent;

        if (!key.bKeyDown)
            continue;

        if (key.wVirtualKeyCode == VK_UP) {

            if (!commandHistory.empty()) {

                if (historyPosition == -1) {
                    historyPosition = static_cast<int>(commandHistory.size()) - 1;
                }
                else if (historyPosition > 0) {
                    historyPosition--;
                }

                input = commandHistory[historyPosition];
            }

            continue;
        }

        if (key.wVirtualKeyCode == VK_DOWN) {

            if (historyPosition != -1) {

                if (historyPosition < static_cast<int>(commandHistory.size()) - 1) {
                    historyPosition++;
                    input = commandHistory[historyPosition];
                }
                else {
                    historyPosition = -1;
                    input.clear();
                }
            }

            continue;
        }

        if (key.wVirtualKeyCode == VK_RETURN) {

            enterBlocked = true;

            if (!input.empty()) {

                Print("> " + input);

                commandHistory.push_back(input);
                historyPosition = -1;

                // Split commands using semicolons
                std::stringstream stream(input);
                std::string command;

                while (std::getline(stream, command, ';')) {

                    size_t start = command.find_first_not_of(" \t\r\n");

                    if (start == std::string::npos)
                        continue;

                    size_t end = command.find_last_not_of(" \t\r\n");

                    command = command.substr(start, end - start + 1);

                    commandQueue.push(command);
                }

                input.clear();
            }

            continue;
        }

        if (key.wVirtualKeyCode == VK_BACK) {
            if (!input.empty())
                input.pop_back();

            continue;
        }

        // Regular characters
        wchar_t character = key.uChar.UnicodeChar;

        if (character >= 32 && character != 127 && character != L'`') {

            char converted;

            BOOL usedDefault = FALSE;

            int result = WideCharToMultiByte(437, 0, &character, 1, &converted, 1, "?", &usedDefault);

            if (result > 0 && !usedDefault) {
                for (WORD repeat = 0; repeat < key.wRepeatCount; repeat++) {
                    input += converted;
                }
            }
        }
    }
}

void Console::Clear() {
    history.clear();
}

void Console::UpdateCommands() {

    if (waitFrames > 0) {
        waitFrames--;
        return;
    }

    if (commandQueue.empty() && playingRepeat) {
        for (const std::string& command : repeatCommands) {
            commandQueue.push(command);
        }
    }

    if (commandQueue.empty())
        return;

    std::string nextCommand = commandQueue.front();
    commandQueue.pop();

    if (recordingRepeat && nextCommand != "repeat") {
        repeatCommands.push_back(nextCommand);
    }

    HandleCommand(nextCommand);
}

void Console::SetWaitFrames(int frames) {
    waitFrames = frames;
}

void Console::QueueCommand(const std::string& command) {
    commandQueue.push(command);
}