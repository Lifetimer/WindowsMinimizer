#include <Windows.h>
#include <vector>
#include <string>
#include "MonitorManager.h"
#include "KeyBoardManager.h"
#include "WindowManager.h"

/* 
 * In Visual Studio's default settings, file encoding is set to ANSI. 
 * Only in a few cases is it UTF-8 with BOM. 
 * This UTF-8 is not compatible with other systems, 
 * so it is assumed here that all input file encodings are ANSI.
*/
std::wstring ConvertToWString(const char* msg) {
    if (!msg || !*msg) {
        return L"Unknown error";
    }

    int len = MultiByteToWideChar(CP_ACP, 0, msg, -1, nullptr, 0);
    if (len == 0) {
        return L"Conversion failed";
    }

    std::vector<wchar_t> buffer(len);
    MultiByteToWideChar(CP_ACP, 0, msg, -1, buffer.data(), len);

    return buffer.data();
}

int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine, _In_ int nCmdShow) {
    try {
        // Initialize display window manager 
        // (Save window state for minimizing and restoring)
        MonitorManager::GetInstance();

        // Initialize Key Manager
        // (Used for setting and responding to shortcut keys)
        KeyBoardManager::GetInstance();

        // Initialize window manager
        // (Used for initializing and controlling tray icon responses)
        WindowManager::GetInstance();
    }
    catch (const std::exception& e){
        MessageBox(NULL, ConvertToWString(e.what()).c_str(),
            TEXT("Error"), MB_OK | MB_ICONERROR);
        return 1;
    }

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}