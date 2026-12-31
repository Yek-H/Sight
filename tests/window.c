#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>

static BOOL check_pixels(HWND window, int width) {
    RECT rect;
    if (!GetWindowRect(window, &rect) ||
        rect.right - rect.left != width || rect.bottom - rect.top != width ||
        rect.left != (GetSystemMetrics(SM_CXSCREEN) - width) / 2 ||
        rect.top != (GetSystemMetrics(SM_CYSCREEN) - width) / 2) return FALSE;
    HDC dc = GetDC(window);
    if (!dc) return FALSE;
    HRGN mask = CreateRectRgn(0, 0, 0, 0);
    if (!mask) {
        ReleaseDC(window, dc);
        return FALSE;
    }
    BOOL ok = GetWindowRgn(window, mask) != ERROR;
    // Sample a disk at pixel centers, using doubled coordinates for exact halves.
    for (int y = 0; y < width; ++y) {
        for (int x = 0; x < width; ++x) {
            int dx = 2*x + 1 - width;
            int dy = 2*y + 1 - width;
            int distance2 = dx*dx + dy*dy;
            BOOL inside = distance2 <= width*width;
            if (!!PtInRegion(mask, x, y) != inside) ok = FALSE;
            if (inside) {
                COLORREF expected = distance2 <= 4 ? RGB(0,255,0) : RGB(0,0,0);
                if (GetPixel(dc, x, y) != expected) ok = FALSE;
            }
        }
    }
    DeleteObject(mask);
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
    if (!w || !ready(w, 4)) goto done;
    puts("Centered 4x4 disk verified: 4 green, 8 black, 4 transparent.");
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
