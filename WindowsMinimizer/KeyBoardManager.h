#pragma once
#include "Windows.h"
#include <stdexcept>
#include <string>

class KeyBoardManager
{
public:
	// Get singleton instance
	static KeyBoardManager& GetInstance() {
		static KeyBoardManager instance;
		return instance;
	}

	// Delete copy construction and assignment operations
	KeyBoardManager(const KeyBoardManager&) = delete;
	KeyBoardManager& operator=(const KeyBoardManager&) = delete;

	void ToggleEnableState() {
		control_enable = !control_enable;
	}
	bool GetEnableState() {
		return control_enable;
	}


private:
	KeyBoardManager() : control_enable(true),
		mKeyboardHook(SetWindowsHookEx(WH_KEYBOARD_LL,KeyboardProc, GetModuleHandle(NULL),0)) {
		if (mKeyboardHook == NULL) {
			DWORD error = GetLastError();
			throw std::runtime_error(
				"Failed to install keyboard hook. Error code: " + std::to_string(error)
			);
		}
	}
	~KeyBoardManager() {
		UnhookWindowsHookEx(mKeyboardHook);
	}

	static LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);

	HHOOK mKeyboardHook;
	bool control_enable;
};

