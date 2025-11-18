# WindowsMinimizer

Lightweight Windows utility that intercepts the WIN+D shortcut and toggles minimizing/restoring windows only on the monitor where the mouse cursor currently is. It is designed for multi-monitor setups and provides per-monitor minimize/restore behavior rather than affecting all displays.

---

## Overview

This project uses the Win32 API to capture global keyboard events, identify the monitor under the cursor, enumerate top-level windows on that monitor, and minimize or restore those windows as a group. The program places a hidden window for message processing and a system tray icon for toggling functionality.

Key source files:
- `KeyBoardManager.cpp` / `KeyBoardManager.h` — low-level keyboard hook and WIN+D handling
- `MonitorManager.cpp` / `MonitorManager.h` — locate cursor monitor and enumerate windows on a monitor
- `WindowManager.cpp` / `WindowManager.h` — hidden window, tray icon and message handling
- `main.cpp` — application entry and initialization

---

## Features

- Intercepts WIN+D using a low-level keyboard hook (WH_KEYBOARD_LL) and implements per-monitor minimize/restore behavior.
- Supports multi-monitor setups: determines the monitor with the cursor and only affects windows on that monitor.
- Stores minimized windows per-monitor so a subsequent trigger can attempt to restore them.
- System tray icon to enable/disable the feature and to exit the program.

---

## Behavior details (what actually happens)

- Keyboard interception: the code installs a global low-level keyboard hook (`SetWindowsHookEx(WH_KEYBOARD_LL, ...)`) and runs a small state machine to detect the WIN+D combination. When the state machine decides the screen state should change, it posts a custom message to the hidden window and blocks the original key events to prevent the default global WIN+D behavior.
- Toggle semantics: when triggered, the program enumerates visible, non-iconic, non-tool windows on the cursor's monitor. If any windows are found, it minimizes them and records the list for that monitor. If none are found, it attempts to restore the previously minimized windows for that monitor. In other words, the action is a per-monitor minimize/restore toggle (similar to WIN+M semantics but limited to one monitor).
- Window filtering: invisible windows, already-minimized windows and tool windows (WS_EX_TOOLWINDOW) are ignored. Only windows with a non-empty title are considered in the current implementation.

Note: This implementation does not use `RegisterHotKey`; it relies on a low-level hook to observe and block key events.

---

## Build (Windows)

Requirements:
- Windows
- Visual Studio with C++ desktop development tools (VS 2017/2019/2022 are fine)

Build with Visual Studio:
1. Open `WindowsMinimizer.sln`.
2. Select platform `x64` and configuration `Debug` or `Release`.
3. Build and run.

Build with msbuild (PowerShell):
```powershell
msbuild .\WindowsMinimizer.sln /p:Configuration=Release /p:Platform=x64
```

The produced executable will be under the configured output folder (for example `WindowsMinimizer\x64\Release\`). Run the executable to install the hook and show the system tray icon.

If the program fails to intercept WIN+D, try running it with elevated (Administrator) privileges.

---

## Usage

- Run `WindowsMinimizer.exe` (optionally as Administrator).
- Use WIN+D: the program will toggle minimize/restore for windows on the monitor containing the mouse cursor.
- Right-click the tray icon to enable/disable the WIN+D interception or to exit.

Limitations:
- Some windows may not be minimized due to their window styles or system restrictions.
- If another program intercepts WIN+D at a higher priority, this program may not get the event.

---

## Developer notes (implementation details)

Primary Win32 APIs used in the code:
- `SetWindowsHookEx(WH_KEYBOARD_LL)` / `UnhookWindowsHookEx`
- `GetCursorPos` / `MonitorFromPoint` / `MonitorFromRect`
- `EnumWindows` / `GetWindowRect` / `GetWindowTextW` / `IsWindowVisible` / `IsIconic`
- `ShowWindow(SW_MINIMIZE)` / `ShowWindow(SW_RESTORE)` / `ShowWindow(SW_SHOWNOACTIVATE)`

Message and window wiring:
- `KeyBoardManager` posts a custom message (`WM_WINDOWS_STATE_NEED_TOGGLE`) to a hidden window in `WindowManager` when the WIN+D combination is detected.
- `MonitorManager::MinimizeWindowsWithRestore` performs minimize and restore logic, storing minimized handles per `HMONITOR`.

---

## Troubleshooting

- If WIN+D isn't intercepted: try running as Administrator; verify no other program has reserved the key; check debug output for errors installing the hook.
- If windows are not restored: some windows may no longer be valid; the program checks `IsWindow` / `IsIconic` before restore.
