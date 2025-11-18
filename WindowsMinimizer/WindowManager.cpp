#include "WindowManager.h"
#include "Windows.h"
#include "MonitorManager.h"
#include "KeyBoardManager.h"

#define WM_TRAYICON (WM_USER + 1)
#define ID_TRAY_EXIT 1001
#define ID_TRAY_TOGGLE 1002

void WindowManager::UpdateTrayMenu(HWND hwnd) {
    POINT pt;
    GetCursorPos(&pt);

    HMENU hMenu = CreatePopupMenu();

    UINT flags = MF_STRING | (KeyBoardManager::GetInstance().GetEnableState() 
        ? MF_CHECKED : MF_UNCHECKED);
    AppendMenu(hMenu, flags, ID_TRAY_TOGGLE, TEXT("Enable Win+D"));
    AppendMenu(hMenu, MF_SEPARATOR, 0, NULL);
    AppendMenu(hMenu, MF_STRING, ID_TRAY_EXIT, TEXT("Exit"));

    SetForegroundWindow(hwnd);
    TrackPopupMenu(hMenu, TPM_BOTTOMALIGN | TPM_LEFTALIGN,
        pt.x, pt.y, 0, hwnd, NULL);
    DestroyMenu(hMenu);

    // Required for popup menu to work correctly
    PostMessage(hwnd, WM_NULL, 0, 0);
}


LRESULT WindowManager::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    static NOTIFYICONDATA nid = {};
    switch (uMsg) {
    case WM_CREATE:
        nid.cbSize = sizeof(NOTIFYICONDATA);
        nid.hWnd = hwnd;
        nid.uID = 1;
        nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
        nid.uCallbackMessage = WM_TRAYICON;
        nid.hIcon = LoadIcon(NULL, IDI_APPLICATION);
        lstrcpy(nid.szTip, TEXT("Multi-Monitor Minimize Tool"));
        Shell_NotifyIcon(NIM_ADD, &nid);
        break;

    case WM_TRAYICON:
        if (lParam == WM_RBUTTONUP || lParam == WM_LBUTTONUP) {
            WindowManager::UpdateTrayMenu(hwnd);
        }
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == ID_TRAY_EXIT) {
            DestroyWindow(hwnd);
        }
        else if (LOWORD(wParam) == ID_TRAY_TOGGLE) {
            KeyBoardManager::GetInstance().ToggleEnableState();
        }
        break;

    case WM_WINDOWS_STATE_NEED_TOGGLE:
        MonitorManager::GetInstance().MinimizeWindowsWithRestore();
        break;

    case WM_DESTROY:
        Shell_NotifyIcon(NIM_DELETE, &nid);
        PostQuitMessage(0);
        break;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
