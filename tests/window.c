#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>
#include <stdio.h>

static BOOL check_pixels(HWND window, int width) {
    RECT rect;
    if (!GetWindowRect(window, &rect) ||
        rect.right - rect.left != width || rect.bottom - rect.top != width ||
        rect.left != (GetSystemMetrics(SM_CXSCREEN) - width) / 2 ||
        rect.top != (GetSystemMetrics(SM_CYSCREEN) - width) / 2) return FALSE;
    HDC dc = GetDC(window);
    if (!dc) return FALSE;
    BOOL ok = TRUE;
    for (int y = 0; y < width; ++y) {
        for (int x = 0; x < width; ++x) {
            BOOL edge = x == 0 || y == 0 || x == width-1 || y == width-1;
            COLORREF expected = edge ? RGB(0,0,0) : RGB(0,255,0);
            if (GetPixel(dc, x, y) != expected) ok = FALSE;
        }
    }
    ReleaseDC(window, dc);
    return ok;
}

static BOOL ready(HWND w, int width) {
    for (int attempt = 0; attempt < 60; ++attempt) {
        if (IsWindowVisible(w) && check_pixels(w, width)) return TRUE;
        Sleep(50);
    }
    return FALSE;
}

int main(void) {
    STARTUPINFOW startup = {0};
    PROCESS_INFORMATION child = {0};
    startup.cb = sizeof(startup);
    SetProcessDPIAware();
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
    if (!w || !ready(w, 4)) goto done;
    puts("Default 4x4 marker matches all 16 reference pixels.");
    PROCESS_MEMORY_COUNTERS_EX memory = {0};
    if (GetProcessMemoryInfo(child.hProcess, (PROCESS_MEMORY_COUNTERS *)&memory, sizeof(memory))) {
        printf("One startup sample in KiB: working set %llu, private commit %llu\n",
               (unsigned long long)(memory.WorkingSetSize / 1024),
               (unsigned long long)(memory.PrivateUsage / 1024));
    }
    result = 3;
    for (int i = 0; i < 3; ++i) {
        const int sizes[] = {6,8,4};
        PostMessageW(w, WM_HOTKEY, 1, 0);
        if (!ready(w, sizes[i])) goto done;
    }
    result = 4;
    PostMessageW(w, WM_HOTKEY, 2, 0);
    for (int i = 0; i < 60 && IsWindowVisible(w); ++i) Sleep(50);
    if (IsWindowVisible(w)) goto done;
    PostMessageW(w, WM_HOTKEY, 2, 0);
    if (!ready(w, 4)) goto done;
    result = 5;
    PostMessageW(w, WM_HOTKEY, 3, 0);
    if (WaitForSingleObject(child.hProcess, 5000) == WAIT_OBJECT_0) {
        DWORD code;
        if (GetExitCodeProcess(child.hProcess, &code) && !code) result = 0;
    }
done:
    if (result) {
        fprintf(stderr, "Window test failed at stage %d\n", result);
        TerminateProcess(child.hProcess, 1);
    }
    CloseHandle(child.hThread);
    CloseHandle(child.hProcess);
    return result;
}
