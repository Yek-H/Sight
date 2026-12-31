#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "geometry.h"

static const int width = 4;
static HBRUSH green;

// A 4 px disk covers the middle two rows and columns, leaving the corners clear.
static BOOL round_marker(HWND hwnd) {
    HRGN mask = CreateRectRgn(1, 0, width - 1, width);
    if (!mask) return FALSE;
    HRGN band = CreateRectRgn(0, 1, width, width - 1);
    BOOL ok = band && CombineRgn(mask, mask, band, RGN_OR) != ERROR;
    if (band) DeleteObject(band);
    // On success Windows takes ownership of the region.
    if (ok && SetWindowRgn(hwnd, mask, FALSE)) return TRUE;
    DeleteObject(mask);
    return FALSE;
}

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
    if (!SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA) || !round_marker(hwnd)) {
        DestroyWindow(hwnd);
        return 1;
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
    // Reopening Sight closes the existing marker without reserving any keys.
    HWND current = FindWindowW(L"SightOverlay", L"Sight");
    if (current) return PostMessageW(current, WM_CLOSE, 0, 0) ? 0 : 1;
    SetProcessDPIAware();
    green = CreateSolidBrush(RGB(0, 255, 0));
    if (!green) return 1;
    int result = run(instance);
    DeleteObject(green);
    return result;
}
