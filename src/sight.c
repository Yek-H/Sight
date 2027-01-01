#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "geometry.h"
#include "marker.h"
#include <string.h>

// Windows keeps a copy of the layer. Moving the marker needs no repaint loop.
static BOOL draw_marker(HWND hwnd) {
    BITMAPINFO info = {0};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = SIGHT_WIDTH;
    info.bmiHeader.biHeight = -SIGHT_HEIGHT;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;

    HDC dc = CreateCompatibleDC(NULL);
    if (!dc) return FALSE;
    void *bits = NULL;
    HBITMAP bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, NULL, 0);
    BOOL ok = FALSE;
    if (bitmap) {
        memcpy(bits, sight_pixels, sizeof(sight_pixels));
        HGDIOBJ previous = SelectObject(dc, bitmap);
        if (previous) {
            POINT origin = {0, 0};
            SIZE size = {SIGHT_WIDTH, SIGHT_HEIGHT};
            BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
            ok = UpdateLayeredWindow(hwnd, NULL, NULL, &size, dc, &origin, 0, &blend, ULW_ALPHA);
            SelectObject(dc, previous);
        }
        DeleteObject(bitmap);
    }
    DeleteDC(dc);
    return ok;
}

static void center(HWND hwnd) {
    const int x = sight_origin(GetSystemMetrics(SM_CXSCREEN), SIGHT_WIDTH);
    const int y = sight_origin(GetSystemMetrics(SM_CYSCREEN), SIGHT_HEIGHT);
    SetWindowPos(hwnd, HWND_TOPMOST, x, y, SIGHT_WIDTH, SIGHT_HEIGHT, SWP_NOACTIVATE);
}

static LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM key, LPARAM data) {
    switch (msg) {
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
        0, 0, SIGHT_WIDTH, SIGHT_HEIGHT, NULL, NULL, instance, NULL);
    if (!hwnd) return 1;
    if (!draw_marker(hwnd)) {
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
    return run(instance);
}
