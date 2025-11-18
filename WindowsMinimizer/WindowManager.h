#pragma once
#include <Windows.h>
#include <stdexcept>
#include <string>

#define WM_WINDOWS_STATE_NEED_TOGGLE (WM_USER + 200)

class WindowManager
{
public:
	static WindowManager& GetInstance() {
		static WindowManager instance;
		return instance;
	}

	void TriggerChange() const {
		PostMessage(this -> hwnd, WM_WINDOWS_STATE_NEED_TOGGLE, NULL, NULL);
	}

private:
	HWND hwnd = nullptr;

	WindowManager() {
		const wchar_t* CLASS_NAME = TEXT("MinimizeToolWindowClass");

		WNDCLASS wc = {};
		wc.lpfnWndProc = WindowProc;
		wc.hInstance = GetModuleHandle(NULL);
		wc.lpszClassName = CLASS_NAME;

		if (!RegisterClass(&wc)) {
			DWORD error = GetLastError();
			throw std::runtime_error("Fail to Create Window Class. Error Code: " 
				+ std::to_string(error));
		}

		

		// Create hidden window (required for message processing)
		this->hwnd = CreateWindowEx(0, CLASS_NAME, L"Minimize Tool", 0,
			0, 0, 0, 0, NULL, NULL, GetModuleHandle(NULL), NULL);

		if (this->hwnd == nullptr) {
			DWORD error = GetLastError();
			throw std::runtime_error("Fail to Create Window. Error Code: "
				+ std::to_string(error));
		}
	}
	~WindowManager() {}

	static void UpdateTrayMenu(HWND hwnd);
	static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
};
