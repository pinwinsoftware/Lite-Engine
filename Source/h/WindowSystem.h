#pragma once
#include "Includes.h"

extern std::atomic<bool> g_blockShiftClick;

// Watchdog & Crash Safety
bool runWatchdogIfRequested(int argc, char* argv[]);
void launchCursorWatchdog();
void setupCursorSafety();
void EnableConsoleTyping();

// System Cursor Control
void hideSystemCursor();
void restoreSystemCursor();

// Console Selection & Mouse Hook
void DisableConsoleSelection();
void startMouseHookThread();

// Console Helpers
void setConsoleColor(const std::string& hexColor);
void applyGameColor(const std::string& hexColor);
void resetConsoleColor();