# MAC-MASTER — macOS Tahoe / Liquid Glass Suite for Windows 11

A cohesive, zero-conflict **Windhawk** native C++ transformation suite turning Windows 11 into an Apple-inspired macOS Tahoe / visionOS **Liquid Glass** desktop with near-zero memory overhead, 0% idle CPU, live hot-reload settings, and instant clean uninstallability.

---

## Architecture & Module Isolation

Instead of stacking conflicting third-party mods or running heavy Electron/Rainmeter processes, **MAC-MASTER** uses a clean **2-module isolation** boundary:

| Component | File | Target Processes | Purpose |
| :--- | :--- | :--- | :--- |
| **Unified Core & Shell** | [`mods/mac-os-unified.wh.cpp`](file:///home/antigravity/saimrohe11/MAC-MASTER/mods/mac-os-unified.wh.cpp) | `explorer.exe`, `windhawk.exe`, `ShellExperienceHost.exe`, `StartMenuExperienceHost.exe` | Menu Bar, Dynamic Island, Control Center, Native Dock, OSD Pill, Live Settings, Spotlight, Launchpad, Top-Right Notifications |
| **Genie Window Animator** | [`mods/mac-os-genie.wh.cpp`](file:///home/antigravity/saimrohe11/MAC-MASTER/mods/mac-os-genie.wh.cpp) | `*` (strictly excluding `dwm.exe`, shells, terminals, fullscreen games) | Hardware-accelerated Direct2D Genie lamp-curve minimize/restore & scale animations synced to Dock icons (`WinMac.Dock.GenieLookup.v3`) |
| **Design Tokens** | [`design/tokens.json`](file:///home/antigravity/saimrohe11/MAC-MASTER/design/tokens.json) / [`design/tokens.hpp`](file:///home/antigravity/saimrohe11/MAC-MASTER/design/tokens.hpp) | Shared (`sync_tokens.py`) | Unified Liquid Glass Light / Dark / Pure OLED palettes, adaptive wallpaper tinting, 1px specular border tokens, cubic-bezier & spring curves |

See [ARCHITECTURE.md](file:///home/antigravity/saimrohe11/MAC-MASTER/ARCHITECTURE.md) for detailed Win32/COM/WinRT interfaces, IPC layout, and zero-leak engineering rules.

---

## Key Features

### Phase 1: Desktop Chrome, Controls & Native Dock
- **Top Menu Bar + Dynamic Island:**
  - Brand menu (*About This PC*, *System Settings…*, *Menu Bar & Dock Settings…*, *Force Quit Applications…*, *Sleep / Restart / Shut Down / Lock*).
  - Live active foreground app icon & name + Global Menu dropdown actions.
  - **Dynamic Island:** Reacts to SMTC media playback (artwork + transport controls), downloads progress, clipboard events, battery status, and built-in timers.
  - **System Tray Capture:** Captures app tray icons via `WM_COPYDATA` (`0x34753423`) cleanly into the Menu Bar and forwards clicks/context menus without duplicating Windows stock icons.
- **Control Center Flyout:** Real system toggles & sliders — **Display Brightness** (WMI + external DDC/CI), **Master Volume + Default Output Switcher** (`IPolicyConfig`) + **Per-App Audio Mixer** (`IAudioSessionManager2`), **Wi-Fi / Bluetooth** radios & pickers, **Dark Mode**, **Night Light**, **Do Not Disturb**, and **Energy Saver**.
- **Native Taskbar-to-Dock Transformation:**
  - Floating rounded Liquid Glass Dock with 60fps parabolic hover magnification (`0%` idle CPU), launch bounce, Recycle Bin integration, and smart auto-hide on maximized windows.
  - Fixes classic Dock bugs: multi-window clip disappearing icons, wake-from-sleep 1px refresh pulse, post-hover edge clipping (`SetWindowRgn` spring retention), and independent per-monitor DPI layout.
- **Liquid Glass OSD Pill:** Suppresses native `XamlExplorerHostIslandWindow` OSD while keeping Alt+Tab / Snap Assist untouched; tracks *all* volume changes via `IAudioEndpointVolumeCallback`, brightness, and Caps Lock.
- **Live Settings App:** Sidebar search, live `PostMessageW` updates with zero restart, and JSON Import / Export.

### Phase 2: Search, Launchpad, Notifications & Genie
- **Spotlight (`Alt+Space` / `Ctrl+Space`):** Fast launcher querying `shell:AppsFolder`, Windows Search (`ISearchFolderItemFactory`) + bounded profile scan, `ms-settings:` quick actions, and a recursive-descent inline calculator.
- **Launchpad Grid:** Full-screen blurred 7×5 paginated application grid with instant search filter and optional Start Menu override.
- **Top-Right Notifications (`ShellExperienceHost.exe`):** Pins Windows toast notifications cleanly below the Menu Bar in the top-right corner with frosted Liquid Glass rounded card styling cleanly restored on unload.
- **Genie Animations (`mac-os-genie.wh.cpp`):** Minimizes/restores windows straight into their Dock icon rectangle with pre-cloaking to prevent restore flicker, excluding terminals and fullscreen games.

---

## Installation & Usage

1. Install **Windhawk** (`x86-64`, Windows 11).
2. Create a new mod in Windhawk and paste [`mods/mac-os-unified.wh.cpp`](file:///home/antigravity/saimrohe11/MAC-MASTER/mods/mac-os-unified.wh.cpp) -> **Compile Mod**.
3. Optionally create a second mod and paste [`mods/mac-os-genie.wh.cpp`](file:///home/antigravity/saimrohe11/MAC-MASTER/mods/mac-os-genie.wh.cpp) -> **Compile Mod** (exclude extra apps in settings as needed).
4. Click the top-left emblem -> **Menu Bar & Dock Settings…** to customize theme, Dock magnification, Spotlight hotkey (`Alt+Space`), or import/export JSON presets.

## Local Cross-Compile & Verification

Verify token synchronization and C++23 compilation (`clang++ -target x86_64-w64-mingw32` and `x86_64-w64-mingw32-g++`):

```bash
python3 scripts/sync_tokens.py
./scripts/verify_compile.sh
```

Follow [`VERIFICATION.md`](file:///home/antigravity/saimrohe11/MAC-MASTER/VERIFICATION.md) to validate memory footprint, wake behavior, multi-monitor DPI stability, and clean unload on Windows 11.
