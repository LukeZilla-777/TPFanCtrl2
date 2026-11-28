#include "../fancontrol/_prec.h"
#include "../fancontrol/winstuff.h"
#include "../fancontrol/TVicPort.h"
#include <cstdio>

HINSTANCE hInstApp = NULL, hInstRes = NULL;
extern "C" UCHAR VICFN ReadPort(USHORT) { ExitProcess(99); return 0; }
extern "C" void VICFN WritePort(USHORT, UCHAR) { ExitProcess(99); }
static int popupCount = 0;
static bool visibleMenuItems = false;
static HMENU activeMenu = NULL;
static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
    if (message == WM_INITMENUPOPUP) {
        ++popupCount;
        activeMenu = reinterpret_cast<HMENU>(wparam);
    }
    if (message == WM_TIMER) {
        RECT rect = {};
        visibleMenuItems = activeMenu && GetMenuItemCount(activeMenu) >= 10 &&
            GetMenuItemID(activeMenu, 0) == 5040 && GetMenuItemRect(NULL, activeMenu, 0, &rect) &&
            rect.right - rect.left >= 40 && rect.bottom - rect.top >= 10;
        EndMenu(); PostMessage(hwnd, WM_CANCELMODE, 0, 0);
    }
    return DefWindowProc(hwnd, message, wparam, lparam);
}
int main() {
    hInstApp = GetModuleHandle(NULL);
    hInstRes = LoadLibraryExA("fancontrol/Release/TPFanControl.exe", NULL, LOAD_LIBRARY_AS_DATAFILE);
    if (!hInstRes) { std::puts("Cannot load application resources"); return 1; }
    WNDCLASSA wc = {}; wc.lpfnWndProc = WindowProc; wc.hInstance = hInstApp; wc.lpszClassName = "TPFCMenuTest";
    if (!RegisterClassA(&wc)) return 2;
    HWND window = CreateWindowExA(0, wc.lpszClassName, "TPFC menu test", WS_OVERLAPPEDWINDOW,
                                 0, 0, 300, 200, NULL, NULL, hInstApp, NULL);
    if (!window) return 3;
    ShowWindow(window, SW_SHOW); UpdateWindow(window);
    {
        MENU menu(5000);
        if (!IsMenu(menu)) return 4;
        SetTimer(window, 1, 500, NULL);
        POINT point = { 100, 100 };
        for (int i = 0; i < 2; ++i) {
            int before = popupCount;
            visibleMenuItems = false; activeMenu = NULL;
            int result = menu.Popup(window, &point);
            if (!result || popupCount != before + 1 || !visibleMenuItems || !IsMenu(menu)) {
                std::printf("Popup failed: result=%d popup-count=%d before=%d visible-items=%d error=%lu\n", result, popupCount, before, visibleMenuItems, GetLastError());
                return 5;
            }
        }
        KillTimer(window, 1);
    }
    DestroyWindow(window); FreeLibrary(hInstRes);
    std::puts("Resource menu opened twice and retained its owner.");
    return 0;
}
