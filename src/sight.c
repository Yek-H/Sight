#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "geometry.h"

enum { RESIZE = 1, TOGGLE, QUIT };
static int width = 4;
static HBRUSH green;

static void center(HWND hwnd) {
    const int x = sight_origin(GetSystemMetrics(SM_CXSCREEN), width);
    const int y = sight_origin(GetSystemMetrics(SM_CYSCREEN), width);
    SetWindowPos(hwnd, HWND_TOPMOST, x, y, width, width, SWP_NOACTIVATE);
}

static LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM key, LPARAM data) {
    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps;
        RECT box = {0, 0, width, width};
        HDC dc = BeginPaint(hwnd, &ps);
        FillRect(dc, &box, (HBRUSH)GetStockObject(BLACK_BRUSH));
        InflateRect(&box, -1, -1);
        FillRect(dc, &box, green);
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_HOTKEY:
        if (key == QUIT) {
            DestroyWindow(hwnd);
        } else if (key == TOGGLE) {
            center(hwnd);
            ShowWindow(hwnd, IsWindowVisible(hwnd) ? SW_HIDE : SW_SHOWNOACTIVATE);
        } else if (key == RESIZE) {
            width = sight_next(width);
            center(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
        }
        return 0;
    case WM_DISPLAYCHANGE:
    case WM_DPICHANGED:
        center(hwnd);
        return 0;
    case WM_NCHITTEST:
        return HTTRANSPARENT;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, key, data);
}

static int run(HINSTANCE instance) {
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = window_proc;
    wc.hInstance = instance;
    wc.lpszClassName = L"SightOverlay";
    if (!RegisterClassW(&wc)) return 1;

    const DWORD style = WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_LAYERED |
                        WS_EX_TRANSPARENT | WS_EX_TOPMOST;
    HWND hwnd = CreateWindowExW(style, wc.lpszClassName, L"Sight", WS_POPUP,
        0, 0, width, width, NULL, NULL, instance, NULL);
    if (!hwnd) return 1;
    if (!SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA)) {
        DestroyWindow(hwnd);
        return 1;
    }
    for (int id = RESIZE; id <= QUIT; ++id) {
        if (!RegisterHotKey(hwnd, id, MOD_CONTROL | MOD_SHIFT | MOD_NOREPEAT,
                            (UINT)('7' + id - RESIZE))) {
            DestroyWindow(hwnd);
            MessageBoxW(NULL, L"Close any other copy of Sight and check that Ctrl+Shift+7, 8 and 9 are available.",
                        L"Sight", MB_OK | MB_ICONWARNING);
            return 2;
        }
    }
    center(hwnd);
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    MSG message;
    BOOL status;
    while ((status = GetMessageW(&message, NULL, 0, 0)) > 0) {
        DispatchMessageW(&message);
    }
    return status < 0;
}

int WINAPI wWinMain(_In_ HINSTANCE instance, _In_opt_ HINSTANCE previous, _In_ PWSTR args, _In_ int show) {
    (void)previous;
    (void)args;
    (void)show;
    SetProcessDPIAware();
    green = CreateSolidBrush(RGB(0, 255, 0));
    if (!green) return 1;
    int result = run(instance);
    DeleteObject(green);
    return result;
}
