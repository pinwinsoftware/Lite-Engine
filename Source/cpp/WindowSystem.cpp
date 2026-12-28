#include "Includes.h"

namespace {
    HHOOK g_mouseHook = NULL;

    BOOL WINAPI ConsoleHandler(DWORD ctrlType) {
        restoreSystemCursor();
        return FALSE;
    }

    LONG WINAPI CrashHandler(EXCEPTION_POINTERS* ExceptionInfo) {
        restoreSystemCursor();
        return EXCEPTION_EXECUTE_HANDLER;
    }

    HCURSOR createBlankCursor() {
        BYTE andMask[1] = { 0xFF };
        BYTE xorMask[1] = { 0x00 };
        return CreateCursor(NULL, 0, 0, 1, 1, andMask, xorMask);
    }

    LRESULT CALLBACK FastMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
        if (nCode == HC_ACTION && wParam == WM_LBUTTONDOWN) {
            if (g_blockShiftClick.load() && (GetAsyncKeyState(VK_SHIFT) & 0x8000)) {
                INPUT ip = { 0 };
                ip.type = INPUT_KEYBOARD;
                ip.ki.wVk = VK_SHIFT;
                ip.ki.dwFlags = KEYEVENTF_KEYUP;
                SendInput(1, &ip, sizeof(INPUT));
            }
        }
        return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
    }
}

static std::string currentAppliedColor = "";

std::atomic<bool> g_blockShiftClick(false);

bool runWatchdogIfRequested(int argc, char* argv[]) {
    if (argc >= 3 && std::string(argv[1]) == "--watchdog") {
        DWORD gamePid = std::stoul(argv[2]);
        HANDLE hGame = OpenProcess(SYNCHRONIZE, FALSE, gamePid);
        if (hGame) {
            WaitForSingleObject(hGame, INFINITE);
            CloseHandle(hGame);
        }
        SystemParametersInfo(SPI_SETCURSORS, 0, NULL, 0);
        return true;
    }
    return false;
}

void launchCursorWatchdog() {
    DWORD myPid = GetCurrentProcessId();
    char exePath[MAX_PATH];
    GetModuleFileNameA(NULL, exePath, MAX_PATH);

    std::string cmd = "\"" + std::string(exePath) + "\" --watchdog " + std::to_string(myPid);

    STARTUPINFOA si = { sizeof(si) };
    PROCESS_INFORMATION pi;
    DWORD flags = CREATE_NO_WINDOW | CREATE_BREAKAWAY_FROM_JOB | DETACHED_PROCESS;

    if (CreateProcessA(NULL, &cmd[0], NULL, NULL, FALSE, flags, NULL, NULL, &si, &pi)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

void setupCursorSafety() {
    atexit(restoreSystemCursor);
    SetConsoleCtrlHandler(ConsoleHandler, TRUE);
    SetUnhandledExceptionFilter(CrashHandler);
}

void hideSystemCursor() {
    HCURSOR blank = createBlankCursor();
    SetSystemCursor(CopyCursor(blank), 32512);
    SetSystemCursor(CopyCursor(blank), 32513);
    SetSystemCursor(CopyCursor(blank), 32650);
    DestroyCursor(blank);
}

void restoreSystemCursor() {
    SystemParametersInfo(SPI_SETCURSORS, 0, NULL, 0);
}

void DisableConsoleSelection() {
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hInput, &mode);

    mode &= ~ENABLE_QUICK_EDIT_MODE;
    mode &= ~ENABLE_INSERT_MODE;
    mode &= ~ENABLE_VIRTUAL_TERMINAL_INPUT;
    mode |= ENABLE_EXTENDED_FLAGS;
    mode |= ENABLE_MOUSE_INPUT;

    SetConsoleMode(hInput, mode);
}

void EnableConsoleTyping() {
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hInput, &mode);

    mode &= ~ENABLE_MOUSE_INPUT; // Allows zoom
    SetConsoleMode(hInput, mode);
}

void startMouseHookThread() {
    std::thread([]() {
        g_mouseHook = SetWindowsHookExA(WH_MOUSE_LL, FastMouseProc, GetModuleHandle(NULL), 0);
        MSG msg;
        while (GetMessage(&msg, NULL, 0, 0) > 0) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        if (g_mouseHook) UnhookWindowsHookEx(g_mouseHook);
    }).detach();
}

void applyGameColor(const std::string& hexColor) {
    if (hexColor != currentAppliedColor) {
        setConsoleColor(hexColor);
        currentAppliedColor = hexColor;
    }
}

void resetConsoleColor() {
    setConsoleColor("0f");
    currentAppliedColor.clear();
}