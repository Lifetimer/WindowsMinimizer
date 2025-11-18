#include "MonitorManager.h"
#include <string>
#include <iostream>

void MonitorManager::MinimizeWindowsWithRestore()
{
	HMONITOR currentMonitor = MonitorManager::GetCursorMonitor();
	auto windowList = MonitorManager::GetWindowsOnMonitor(currentMonitor);
	if (windowList.size() > 0) {
		for (auto hwnd : windowList) {
			ShowWindow(hwnd, SW_MINIMIZE);
		}

		// Each WIN+M only records the current batch of windows
		// Similar to the undo operation, it can only restore the most recent minimization.
		this->mMinimizedWindows[currentMonitor] = windowList;
	}
	else {
		auto it = this->mMinimizedWindows.find(currentMonitor);
		if (it == this->mMinimizedWindows.end() || it->second.empty()) {
			return;
		}
		for (auto rit = it->second.rbegin(); rit != it->second.rend(); ++rit) {
			HWND hwnd = *rit;
			// Check if the window still exists
			if (IsWindow(hwnd) && IsIconic(hwnd) && IsWindowVisible(hwnd)) {
				if (rit == it->second.rend() - 1) {
					ShowWindow(hwnd, SW_RESTORE);
				}
				else {
					ShowWindow(hwnd, SW_SHOWNOACTIVATE);
				}
			}
		}
		it->second.clear();
	}
}

//void MonitorManager::MinimizeWindows()
//{
//	HMONITOR currentMonitor = MonitorManager::GetCursorMonitor();
//	auto windowList = MonitorManager::GetWindowsOnMonitor(currentMonitor);
//	if (windowList.size() > 0) {
//		for (auto hwnd : windowList) {
//			ShowWindow(hwnd, SW_MINIMIZE);
//		}
//	}
//	// Each WIN+M only records the current batch of windows
//	// Similar to the undo operation, it can only restore the most recent minimization.
//	this->mMinimizedWindows[currentMonitor] = windowList;
//}


HMONITOR MonitorManager::GetCursorMonitor() {
	POINT cursorPos;
	GetCursorPos(&cursorPos);
	return MonitorFromPoint(cursorPos, MONITOR_DEFAULTTONEAREST);
}

std::vector<HWND> MonitorManager::GetWindowsOnMonitor(HMONITOR currentMonitor)
{
	std::vector<HWND> windowList;
	EnumWindowsData data;
	data.targetMonitor = currentMonitor;
	data.windowList = &windowList;
	EnumWindows(MonitorManager::WindowsEnumProc, (LPARAM)&data);

	return windowList;
}

// Window enumeration process, enumerates all windows, 
// and minimizes the window on the screen where the cursor is located.
BOOL MonitorManager::WindowsEnumProc(HWND hwnd, LPARAM lParam)
{
	if (!IsWindowVisible(hwnd)) {
		return TRUE;
	}

	if (IsIconic(hwnd)) {
		return TRUE;
	}

	// If the following line is not commented out, 
	// the window in full-screen mode cannot be minimized.
	//LONG style = GetWindowLong(hwnd, GWL_STYLE);
	//if (!(style & WS_CAPTION)) {
	//	return TRUE;
	//}

	LONG exStyle = GetWindowLong(hwnd, GWL_EXSTYLE);
	if (exStyle & WS_EX_TOOLWINDOW) {
		return TRUE;
	}

	RECT windowRect;
	if (!GetWindowRect(hwnd, &windowRect)) {
		return TRUE;
	}

	// Get the monitor where this enumerated window is located
	HMONITOR windowMonitor = MonitorFromRect(&windowRect, MONITOR_DEFAULTTONEAREST);

	EnumWindowsData* data = (EnumWindowsData*)lParam;
	if (windowMonitor == data->targetMonitor) {
		const int TITLE_LENGTH = 10;
		wchar_t windowTitle[TITLE_LENGTH];
		if (GetWindowTextW(hwnd, windowTitle, TITLE_LENGTH) > 0) {
			// If we need to save the window list for restoration, add it to the list
			if (data->windowList) {
				data->windowList->push_back(hwnd);
			}
		}
	}

	return TRUE;
}
