# MAC-MASTER Architecture & Process Isolation Specification

## 1. Architectural Decision: Two Non-Overlapping Modules

Windhawk compiles each `.wh.cpp` file via `stdin` (`clang++ -target x86_64-w64-mingw32 -std=c++23`) into a self-contained DLL injected into target processes listed by `@include`. Putting every feature into a single `@include *` mod would inject heavy Direct2D, DirectWrite, WLAN, Bluetooth, WMI, Core Audio, and UI Automation code into every app on Windows (browsers, games, terminals, build tools). Conversely, splitting into 6–8 independent shell mods introduces hook conflicts, overlapping `AppBar` reservations, duplicated settings, and inconsistent theme state.

**MAC-MASTER uses a strict 2-module separation:**

| Module | Target Processes | Responsibilities | Overhead Profile |
|---|---|---|---|
| `mods/mac-os-unified.wh.cpp` | `explorer.exe`, `windhawk.exe`, `ShellExperienceHost.exe`, `StartMenuExperienceHost.exe` | **Core Shell & UI**: Top Menu Bar, Dynamic Island, Control Center, Native Taskbar-to-Dock transform, OSD Pill, Spotlight Search, Launchpad, Top-Right Notifications & Frosted Toast Cards, Live Settings UI | UI rendered in isolated `windhawk.exe -tool-mod` process (`~12–18 MB` private WS, `0%` idle CPU); thin hooks only in `explorer.exe`, `ShellExperienceHost.exe`, `StartMenuExperienceHost.exe` |
| `mods/mac-os-genie.wh.cpp` | `*` (strictly `@exclude`-guarded) | **Genie Animations**: Window minimize, restore, launch, and optional close Direct2D/GDI lamp-curve mesh warp | Minimal static imports (`dwmapi`, `gdi32`, `d2d1`, `ole32`, `oleaut32`, `uuid`), zero background threads when idle, zero WinRT/network/WLAN imports |

---

## 2. Process Role Dispatch & Isolation (`mac-os-unified.wh.cpp`)

1. **`HostRole::ToolUI` (`windhawk.exe -tool-mod "mac-os-unified"`)**
   - Launched via the Windhawk Tool-Mod pattern (`EntryPoint_Hook` -> `ExitThread(0)` while dedicated UI/worker threads run cleanly).
   - Owns all custom Liquid Glass windows (`TopMenuBar` per monitor, `DynamicIsland`, `ControlCenter`, `Volume/Brightness/Caps OSD Pill`, `SpotlightOverlay`, `LaunchpadOverlay`, `LiveSettingsWindow`).
   - Loads `d2d1.dll`, `dwrite.dll`, `wlanapi.dll`, `bluetoothapis.dll`, `powrprof.dll`, `dxva2.dll`, `wincodec.dll` dynamically via `LoadLibraryExW(..., LOAD_LIBRARY_SEARCH_SYSTEM32)` so none of the hooked Windows shell hosts import these DLLs statically.

2. **`HostRole::Explorer` (`explorer.exe`)**
   - **Native Taskbar-to-Dock Transform**:
     - Hooks `Taskbar.dll` (`TrayUI::GetMinSize`, `TrayUI::_Hide`, `TrayUI::_ShouldAutoHideTray`, `CSecondaryTray::_AutoHide`, `IconContainer::IsStorageRecreationRequired`, `CTaskBand::_OnSetProgressState`, `CTaskBand::_OnSetProgressValue`) and `Taskbar.View.dll` (`TaskbarFrame::MeasureOverride`, `TaskbarConfiguration::GetFrameSize`, `TaskListButton::UpdateMultiWindowClip`, `CreateMultiWindowClip`, `UpdateButtonPadding`, `IconHeight`).
     - Subclasses `Shell_TrayWnd` and `Shell_SecondaryTrayWnd` to:
       - Capture third-party tray icons (`WM_COPYDATA` `Shell_NotifyIcon` magic `0x34753423`) and forward click/context messages back cleanly.
       - Apply parabolic hover magnification (`60fps+` via `DwmFlush` only during active hover/bounce, `0%` idle CPU) and symmetric `SetWindowRgn` updates so icons never clip at taskbar edges after hover.
       - Fix disappearing per-window icons on virtual desktop switch and sleep/wake (`RegisterSuspendResumeNotification` 1px layout refresh pulse + `UpdateMultiWindowClip` pass-through guard).
       - Smart-hide dock when any non-desktop window on that monitor is maximized or intersects the dock strip.
     - Publishes Dock icon screen coordinates to `MacMaster.Dock.*` and `WinMac.Dock.Genie*` HWND properties so `mac-os-genie.wh.cpp` targets the exact Dock icon center.
   - **Native OSD Suppression**:
     - Hooks `ShowWindow` in `explorer.exe`, filtering strictly for `XamlExplorerHostIslandWindow` while excluding `MultitaskingView` and `Snap` threads via `GetThreadDescription` + learned thread/band signature.
     - Suppresses native OSD via empty `SetWindowRgn(hwnd, emptyRgn, FALSE)`, tracks every modified HWND, and restores `SetWindowRgn(hwnd, nullptr, TRUE)` in `Wh_ModUninit()`.

3. **`HostRole::ShellExperience` (`ShellExperienceHost.exe`)**
   - Hooks `CToastCenterExperienceManager::PositionView` (`twinui.pcshell.dll`), `SetWindowPos`, `MonitorFromPoint`, and `VisualStateManager::GoToState`.
   - Pins Windows toast notifications to the **top-right corner** directly beneath the Menu Bar (`LayoutMetrics::kMenuBarHeight + LayoutMetrics::kNotificationTopGap`).
   - Rewrites toast slide-in/out XAML animations to slide from top/right cleanly, and applies frosted Liquid Glass card styling (`CornerRadius`, translucent backdrop, 1px specular border) to `MainGrid` / `RevealGrid` while caching original dependency properties for instant stock restoration on unload.

4. **`HostRole::StartHost` (`StartMenuExperienceHost.exe`)**
   - Optionally intercepts `XamlLauncher::ShowStartView` (`twinui.pcshell.dll`) when Launchpad/Spotlight Start replacement is enabled, sending an IPC activation message to `ToolUI` while preserving Win+X / system fallbacks.

---

## 3. Windows APIs, COM & Undocumented Interfaces

| Feature | Primary API / Interface | Fallback / Safety Guard |
|---|---|---|
| **Frosted Glass Backdrop** | `SetWindowCompositionAttribute` (`ACCENT_ENABLE_ACRYLICBLURBEHIND`) + `DwmSetWindowAttribute` (`DWMWA_WINDOW_CORNER_PREFERENCE`, `DWMWA_SYSTEMBACKDROP_TYPE`) | Static fallback to D2D translucent rounded glass if DWM blur disabled; **zero per-frame screen capture loops** |
| **Wallpaper-Adaptive Tinting** | `IDesktopWallpaper` / `SPI_GETDESKWALLPAPER` + WIC downsampled 24x24 average color | Refreshed ONLY on startup and `WM_SETTINGCHANGE` / `WM_DWMCOLORIZATIONCOLORCHANGED` |
| **Audio Master & Callback** | `IMMDeviceEnumerator` + `IAudioEndpointVolume` + `IAudioEndpointVolumeCallback` + `IMMNotificationClient` | Rebinds automatically on Bluetooth/headphone default device switch |
| **Audio Output Switcher** | `IPolicyConfig` (`{870af99c-171d-4f9e-af0d-e63df40c2bc9}` / `{f8679f50-850a-41cf-9c72-430f290290c8}`) | `SetDefaultEndpoint` for `eConsole`, `eMultimedia`, `eCommunications` |
| **Per-App Volume Mixer** | `IAudioSessionManager2` -> `IAudioSessionEnumerator` -> `IAudioSessionControl2` + `ISimpleAudioVolume` | Grouped by normalized lowercase process executable |
| **Brightness** | WMI `root\WMI` (`WmiMonitorBrightness` / `WmiMonitorBrightnessMethods::WmiSetBrightness`) | DDC/CI (`dxva2.dll` `GetMonitorBrightness` / `SetMonitorBrightness`) on external monitors, worker-thread async |
| **Wi-Fi & Bluetooth** | WinRT `Windows.Devices.Radios.Radio` + `wlanapi.dll` (`WlanEnumInterfaces`, `WlanGetAvailableNetworkList`, `WlanConnect`) + `BluetoothFindFirstDevice` | Safe `LOAD_LIBRARY_SEARCH_SYSTEM32` + WinRT async timeout guard (`3000ms` cancel) |
| **Dark Mode** | Registry `HKCU\...\Themes\Personalize` (`AppsUseLightTheme`, `SystemUsesLightTheme`) + `WM_SETTINGCHANGE("ImmersiveColorSet")` | Instant broadcast with `SMTO_ABORTIFHUNG` |
| **Night Light** | CloudStore `default$windows.data.bluelightreduction.bluelightreductionstate` binary toggle + timestamp bump | Format-validated before writing (`d[18] == 0x15/0x13`) |
| **Do Not Disturb** | `NtQueryWnfStateData` / `NtUpdateWnfStateData` (`0x0D83063EA3BF1C75ULL`) | Safe no-op if unavailable |
| **Energy Saver & Power Mode** | `RtlPublishWnfStateData` (`0x41C6013DA3BC3075ULL`) + `powrprof.dll` (`PowerGetEffectiveOverlayScheme` / `PowerSetActiveOverlayScheme`) | Fallback read via `GetSystemPowerStatus` |
| **Dynamic Island Media** | WinRT `GlobalSystemMediaTransportControlsSessionManager` (`SMTC`) + `IRandomAccessStream` album art | Event-driven (`SessionsChanged`, `PlaybackInfoChanged`) + bounded async timeout |
| **Spotlight Apps & Search** | `shell:AppsFolder` (`IShellItem`, `IShellItemImageFactory`) + `ISearchFolderItemFactory` / `IConditionFactory2` + `ms-settings:` deep links + Recursive Descent Calculator | Bounded direct profile scan fallback when Windows Search service is disabled |
| **Active App Menu Bar** | `SetWinEventHook(EVENT_SYSTEM_FOREGROUND)` + `IUIAutomation` top-level `MenuItem` probe (cached by PID+HWND) + native Windows actions fallback | Worker-thread UIA query with strict time budget so Bar UI never blocks |

---

## 4. Zero-Bug & Memory Guardrails

1. **Zero Continuous Blur Repaints:** Window composition uses Windows' own DWM compositor (`ACCENT_ENABLE_ACRYLICBLURBEHIND` / `DWMWA_SYSTEMBACKDROP_TYPE`). Direct2D `HwndRenderTarget` / `UpdateLayeredWindow` renders **only** on `WM_PAINT` / state changes / active spring frames (`Spring::IsSettled()` stops the `DwmFlush` loop immediately).
2. **Safe Module Registration:** Both mods obtain their DLL handle via `GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, ...)` and verify every `RegisterClassExW` call.
3. **Thread-Safe Settings Reload:** `Wh_ModSettingsChanged` runs on the Windhawk engine thread and posts `WM_APP_RELOAD_SETTINGS` to the UI thread (`ToolUI`) and signals Explorer/ShellExperience IPC windows via `PostMessageW` / `SendNotifyMessageW`—zero unsynchronized global writes.
4. **Clean Unload (`Wh_ModUninit`):**
   - Signals `g_stopEvent` and `g_unloading = true`.
   - Joins all worker threads and UI threads cleanly (never detaching threads that execute mod code).
   - Restores taskbar `ABS_AUTOHIDE` state (if modified by the mod), removes registered `AppBar`s, clears `SetWindowRgn`, restores XAML `DependencyProperty` overrides, restores suppressed OSD windows, removes window subclasses, unregisters hotkeys & clipboard listeners, and unregisters custom window classes.
5. **Process Whitelisting & Exclusions:** `mac-os-genie.wh.cpp` uses Windhawk `@exclude` for `dwm.exe`, `csrss.exe`, `wininit.exe`, `winlogon.exe`, `services.exe`, `lsass.exe`, `SearchHost.exe`, `StartMenuExperienceHost.exe`, `ShellExperienceHost.exe`, `ShellHost.exe`, `WindowsTerminal.exe`, `conhost.exe`, `OpenConsole.exe`, plus runtime checks skipping child windows, tool windows, off-screen windows, and fullscreen exclusive/borderless games.
