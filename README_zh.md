# WindowsMinimizer（中文说明）

这是一个轻量级的 Windows 工具：拦截系统组合键 WIN+D，并只对鼠标当前所在显示器上的窗口执行最小化/恢复操作。项目针对多显示器场景，使用户能在不影响其它显示器上的窗口状态的前提下，快速隐藏或恢复单个屏幕上的窗口。

---

## 概述

程序使用 Win32 API 全局捕获键盘事件，定位鼠标所在的显示器，枚举该显示器上的顶层窗口，并对这些窗口进行最小化或恢复。程序还创建了一个隐藏窗口用于消息处理，并在系统托盘显示图标以便开关和退出。

主要源文件：
- `KeyBoardManager.cpp` / `KeyBoardManager.h` — 低级键盘钩子与 WIN+D 检测
- `MonitorManager.cpp` / `MonitorManager.h` — 获取光标所在显示器并枚举该显示器窗口
- `WindowManager.cpp` / `WindowManager.h` — 隐藏窗口、托盘图标与消息处理
- `main.cpp` — 程序入口与初始化

---

## 功能

- 使用低级键盘钩子（WH_KEYBOARD_LL）拦截 WIN+D，并实现“仅影响光标所在显示器”的最小化/恢复切换。
- 支持多显示器：仅枚举和操作光标所在显示器上的窗口。
- 按显示器记录被最小化的窗口列表，以便在后续触发时尝试恢复。
- 系统托盘菜单支持启用/禁用拦截以及退出程序。

---

## 实际行为说明

- 键盘拦截：代码通过 `SetWindowsHookEx(WH_KEYBOARD_LL, ...)` 安装全局低级键盘钩子，内部维护一个小的状态机来检测 WIN 与 D 的按键组合；在判定需要改变屏幕状态时，向隐藏窗口发送自定义消息并阻止原始按键继续传递，从而避免系统默认的 WIN+D 全局行为。
- 切换语义：触发时，程序枚举光标所在显示器上可见、非最小化、非工具窗口（WS_EX_TOOLWINDOW）且有标题的窗口。如果找到窗口，则对这些窗口执行最小化并保存列表；如果没有找到（例如再次触发），程序会尝试恢复之前为该显示器记录的窗口。
- 窗口筛选：忽略不可见窗口、已最小化窗口与工具窗口；当前实现只收录有标题的窗口。

注意：实现没有使用 `RegisterHotKey`，而是依赖低级钩子来观察并阻止按键事件。

---

## 构建（Windows）

依赖：
- Windows SDK
- 含 C++ 桌面开发工具的 Visual Studio（推荐 VS2017/2019/2022）

使用 Visual Studio：
1. 打开 `WindowsMinimizer.sln`。
2. 选择平台为 `x64`，配置为 `Debug` 或 `Release`。
3. 构建并运行。

使用 msbuild（PowerShell）：
```powershell
msbuild .\WindowsMinimizer.sln /p:Configuration=Release /p:Platform=x64
```

可执行文件会输出到配置的输出目录（例如 `WindowsMinimizer\x64\Release\`）。运行程序后，程序会安装钩子并显示托盘图标。

若无法拦截 WIN+D，可尝试以管理员权限运行程序。

---

## 使用方法

- 运行 `WindowsMinimizer.exe`（建议可选使用管理员身份运行）。
- 按 WIN+D：程序会在鼠标所在显示器上执行最小化或恢复（切换）操作。
- 右键托盘图标可启用/禁用拦截或退出程序。

限制：
- 某些窗口可能因样式限制或系统策略而不能被最小化。
- 若其它程序在更高优先级拦截 WIN+D，本程序可能无法获取事件。

---

## 开发者说明（实现细节）

主要使用的 Win32 API：
- `SetWindowsHookEx(WH_KEYBOARD_LL)` / `UnhookWindowsHookEx`
- `GetCursorPos` / `MonitorFromPoint` / `MonitorFromRect`
- `EnumWindows` / `GetWindowRect` / `GetWindowTextW` / `IsWindowVisible` / `IsIconic`
- `ShowWindow(SW_MINIMIZE)` / `ShowWindow(SW_RESTORE)` / `ShowWindow(SW_SHOWNOACTIVATE)`

消息与控制流程：
- 当 `KeyBoardManager` 检测到 WIN+D 组合时，会向 `WindowManager` 管理的隐藏窗口发送 `WM_WINDOWS_STATE_NEED_TOGGLE`。
- `MonitorManager::MinimizeWindowsWithRestore` 根据光标所在监视器执行最小化或恢复逻辑，并为每个 `HMONITOR` 维护已最小化窗口列表以便恢复。

---

## 常见故障处理

- 若不能拦截 WIN+D：以管理员身份运行；确认没有其它程序占用该快捷键；检查调试输出是否提示安装钩子失败。
- 若窗口无法恢复：窗口句柄可能不再有效，程序在恢复前会检查 `IsWindow` 与 `IsIconic`。
