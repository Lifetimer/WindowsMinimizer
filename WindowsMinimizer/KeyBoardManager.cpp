#include "KeyBoardManager.h"
#include "WindowManager.h"
#include <sstream>

void DebugOutput(const std::string& message) {
    OutputDebugStringA(message.c_str());
}

typedef enum {
    STATE_KEYUP,
    STATE_WIN_DOWN,
    STATE_D_DOWN,
    STATE_ALL_DOWN
}STATE;

LRESULT KeyBoardManager::KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode == HC_ACTION && KeyBoardManager::GetInstance().GetEnableState()) {
        KBDLLHOOKSTRUCT* pKeyBoard = (KBDLLHOOKSTRUCT*)lParam;
        static STATE state = STATE_KEYUP;
        bool screen_need_change = false;
        bool key_should_block = false;
        bool win_should_release = false;

        if (wParam == WM_KEYUP) {
            if (pKeyBoard->vkCode == 'D') {
                switch (state)
                {
                    case STATE_KEYUP: state = STATE_KEYUP; break;
                    case STATE_D_DOWN: state = STATE_KEYUP; win_should_release = true ; break;
                    case STATE_WIN_DOWN: state = STATE_KEYUP; break;
                    case STATE_ALL_DOWN: state = STATE_WIN_DOWN; break;
                    default: state = STATE_KEYUP;  break;
                }
            }
            if (pKeyBoard->vkCode == VK_LWIN) {
                switch (state)
                {
                    case STATE_KEYUP: state = STATE_KEYUP; break;
                    case STATE_D_DOWN: state = STATE_KEYUP; break;
                    case STATE_WIN_DOWN: state = STATE_KEYUP; break;
                    // Blocking key release signals is dangerous and may lead to many unexpected behaviors.
                    case STATE_ALL_DOWN: state = STATE_D_DOWN; key_should_block = true; break;
                    default: state = STATE_KEYUP;  break;
                }
            }
        }
        else if (wParam == WM_KEYDOWN) {
            if (pKeyBoard->vkCode == 'D') {
                switch (state)
                {
                    case STATE_KEYUP: state = STATE_D_DOWN; break;
                    case STATE_D_DOWN: state = STATE_D_DOWN; break;
                    case STATE_WIN_DOWN: state = STATE_ALL_DOWN; screen_need_change = true; key_should_block = true; break;
                    case STATE_ALL_DOWN: state = STATE_ALL_DOWN; key_should_block = true; break;
                    default: state = STATE_KEYUP;  break;
                }
            }
            if (pKeyBoard->vkCode == VK_LWIN) {
                switch (state)
                {
                    case STATE_KEYUP: state = STATE_WIN_DOWN; break;
                    case STATE_D_DOWN: state = STATE_ALL_DOWN; screen_need_change = true; key_should_block = true; break;
                    case STATE_WIN_DOWN: state = STATE_WIN_DOWN; break;
                    case STATE_ALL_DOWN: state = STATE_ALL_DOWN; key_should_block = true; break;
                    default: state = STATE_KEYUP;  break;
                }
            }
        }

        if (screen_need_change) {
            WindowManager::GetInstance().TriggerChange();
        }

        if (win_should_release) {
            INPUT inputs[2] = { 0 };
            inputs[0].type = INPUT_KEYBOARD;
            inputs[0].ki.wVk = 'D';
            inputs[0].ki.dwFlags = KEYEVENTF_KEYUP;

            inputs[1].type = INPUT_KEYBOARD;
            inputs[1].ki.wVk = VK_LWIN;
            inputs[1].ki.dwFlags = KEYEVENTF_KEYUP;

            SendInput(2, inputs, sizeof(INPUT));
        }

        if (key_should_block) {
            return 1;
        }
    }

    return CallNextHookEx(KeyBoardManager::GetInstance().mKeyboardHook
        , nCode, wParam, lParam);
}
