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

class Console {
private:
    std::string input;
    std::vector<std::string> history;
    std::vector<std::string> commandHistory;
    ConsoleState state = ConsoleState::Inactive;

    int historyPosition = -1;
    int waitFrames = 0;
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
};

extern Console console;