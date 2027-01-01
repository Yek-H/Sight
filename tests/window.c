#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>

static BOOL check_window(HWND window, int width, int height) {
    RECT rect;
    const LONG_PTR required = WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE;
    return (GetWindowLongPtrW(window, GWL_EXSTYLE) & required) == required &&
           GetWindowRect(window, &rect) &&
           rect.right - rect.left == width && rect.bottom - rect.top == height &&
           rect.left == (GetSystemMetrics(SM_CXSCREEN) - width) / 2 &&
           rect.top == (GetSystemMetrics(SM_CYSCREEN) - height) / 2;
}

static BOOL ready(HWND w, int width, int height) {
    for (int attempt = 0; attempt < 60; ++attempt) {
        if (IsWindowVisible(w) && check_window(w, width, height)) return TRUE;
        Sleep(50);
    }
    return FALSE;
}

int main(void) {
    STARTUPINFOW startup = {0};
    PROCESS_INFORMATION child = {0};
    startup.cb = sizeof(startup);
    SetProcessDPIAware();
    if (FindWindowW(L"SightOverlay", L"Sight")) return 6;
    if (!CreateProcessW(L".\\build\\Sight.exe", NULL, NULL, NULL, FALSE, 0,
                        NULL, NULL, &startup, &child)) return 1;
    int result = 2;
    HWND w = NULL;
    for (int i = 0; i < 100; ++i) {
        DWORD pid = 0;
        w = FindWindowW(L"SightOverlay", L"Sight");
        if (w && GetWindowThreadProcessId(w, &pid) && pid == child.dwProcessId) break;
        w = NULL;
        Sleep(50);
    }
    if (!w || !ready(w, 3, 5)) goto done;
    puts("Centered 3x5 click-through layered window verified.");
    result = 3;
    PROCESS_INFORMATION second = {0};
    if (!CreateProcessW(L".\\build\\Sight.exe", NULL, NULL, NULL, FALSE, 0,
                        NULL, NULL, &startup, &second)) goto done;
    DWORD secondCode = 1;
    if (WaitForSingleObject(second.hProcess, 5000) != WAIT_OBJECT_0)
        TerminateProcess(second.hProcess, 1);
    else
        GetExitCodeProcess(second.hProcess, &secondCode);
    CloseHandle(second.hThread);
    CloseHandle(second.hProcess);
    if (secondCode) goto done;
    result = 4;
    if (WaitForSingleObject(child.hProcess, 5000) == WAIT_OBJECT_0) {
        DWORD code;
        if (GetExitCodeProcess(child.hProcess, &code) && !code) result = 0;
    }
done:
    if (!result) puts("Reopening Sight closed the marker cleanly.");
    if (result) {
        fprintf(stderr, "Window test failed at stage %d\n", result);
        TerminateProcess(child.hProcess, 1);
    }
    CloseHandle(child.hThread);
    CloseHandle(child.hProcess);
    return result;
}
