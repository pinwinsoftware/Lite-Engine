#pragma once
#include <vector>
#include <string>
#include <Windows.h>
#include <array>
#include <queue>

enum class ConsoleState {
    Active,
    Inactive
};

extern bool consoleLog;
extern bool devLog;

class Console {
private:
    std::string input;
    std::vector<std::string> history;
    std::vector<std::string> commandHistory;
    std::vector<std::string> repeatCommands;
    ConsoleState state = ConsoleState::Inactive;

    int historyPosition = -1;
    int waitFrames = 0;

    bool playingRepeat;
    bool recordingRepeat;
public:
    bool IsActive() const;

    void Toggle();
    void Render();
    void Print(const std::string& message);
    void HandleInput();
    void HandleCommand(std::string input);
    void Clear();
    void UpdateCommands();
    void SetWaitFrames(int frames);
    void QueueCommand(const std::string& command);
    void SaveConsoleLog();
};

extern Console console;