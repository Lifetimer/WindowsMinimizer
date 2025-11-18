#pragma once
#include <Windows.h>
#include <vector>
#include <map>

class MonitorManager
{
public:
	struct EnumWindowsData {
		HMONITOR targetMonitor;
		std::vector<HWND>* windowList;
	};

	// Get singleton instance
	static MonitorManager& GetInstance() {
		static MonitorManager instance;
		return instance;
	}

	// Delete copy construction and assignment operations
	MonitorManager(const MonitorManager&) = delete;
	MonitorManager& operator=(const MonitorManager&) = delete;

	void MinimizeWindowsWithRestore();
	//void MinimizeWindows();

private:
	MonitorManager() : mMinimizedWindows() {}
	~MonitorManager() {}

	static HMONITOR GetCursorMonitor();
	static std::vector<HWND> GetWindowsOnMonitor(HMONITOR currentMonitor);

	static BOOL CALLBACK WindowsEnumProc(HWND hwnd, LPARAM lParam);

	std::map<HMONITOR, std::vector<HWND>> mMinimizedWindows;
};
