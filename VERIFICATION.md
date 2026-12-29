# MAC-MASTER Verification & Regression Checklist

Run through this checklist after installing [mac-os-unified.wh.cpp](file:///home/antigravity/saimrohe11/MAC-MASTER/mods/mac-os-unified.wh.cpp) and [mac-os-genie.wh.cpp](file:///home/antigravity/saimrohe11/MAC-MASTER/mods/mac-os-genie.wh.cpp) in Windhawk on Windows 11 (22H2 / 23H2 / 24H2+).

---

## 1. Automated Pre-Flight (Linux/Dev Cross-Check + Windhawk Compile)
- [ ] Run token sync & cross-compile check:
  ```bash
  python3 scripts/sync_tokens.py --check && ./scripts/verify_compile.sh
  ```
- [ ] Paste/open `mods/mac-os-unified.wh.cpp` in Windhawk and verify **Compile** succeeds with zero errors (`x86_64`).
- [ ] Paste/open `mods/mac-os-genie.wh.cpp` in Windhawk and verify **Compile** succeeds with zero errors (`x86_64`).

---

## 2. Memory, GDI/User Objects & 0% Idle CPU Benchmark
- [ ] Record baseline in Task Manager / Process Explorer for `explorer.exe` and `windhawk.exe` (`-tool-mod`).
- [ ] Verify **`windhawk.exe -tool-mod "mac-os-unified"`** working set remains `< 25 MB` at rest.
- [ ] Trigger Control Center open/close **30 times**, sweep mouse across Dock **20 times**, open/close Spotlight **20 times**.
- [ ] Verify `GDI Objects`, `User Objects`, and `Handles` return to stable baseline (confirming no DWM/Direct2D render target or DC leaks).
- [ ] Leave desktop idle for **10 minutes** with no playing media or active cursor hover: confirm CPU usage stays near **`0.0%`** (dock hover timer & island timers stop immediately when springs settle).

---

## 3. Top Menu Bar, Dynamic Island & Control Center
- [ ] **Brand Menu (`Apple` emblem):** Click left-most icon -> verify *About This PC*, *System Settings…*, *Menu Bar & Dock Settings…*, *Force Quit Applications…*, *Sleep*, *Restart…*, *Shut Down…*, and *Lock Screen* all respond immediately.
- [ ] **Active App Name & Global Menu:** Switch between Notepad, File Explorer, and a browser -> verify app icon + display name updates immediately via UIA/window snapshot; open *File / Edit / View / Window / Help* dropdown actions.
- [ ] **Dynamic Island:**
  - Play audio/video in Edge/Chrome/Spotify -> confirm SMTC artwork, title, play/pause, and previous/next controls work.
  - Copy text to clipboard -> confirm brief clipboard pill notification in Island.
  - Start/download a file in `%USERPROFILE%\Downloads` -> confirm Island downloads event.
  - Toggle battery / timer pill menu actions cleanly.
- [ ] **Tray Capture:** Open background tray apps (e.g., PowerToys, Steam, ShareX, Discord) -> confirm their icons appear cleanly in the Menu Bar right area without stock Windows indicators (`Volume/Network/Clock`) duplicating, and left/right-click menu callbacks forward cleanly to each app.
- [ ] **Control Center Toggles & Sliders:**
  - Toggle **Dark Mode**, **Night Light**, **Do Not Disturb**, and **Energy Saver** -> confirm Windows Settings state mirrors each toggle immediately.
  - Toggle **Wi-Fi** & **Bluetooth** radios, expand sub-cards, connect to saved Wi-Fi profile / inspect paired BT devices.
  - Drag **Display Brightness** (WMI laptop panel + DDC/CI external monitor) and **Master Volume** -> confirm smooth feedback.
  - Expand **Sound** sub-panel -> switch **Default Output Device** (`IPolicyConfig`) and adjust **Per-App Volume Mixer** sliders (`IAudioSessionManager2`).

---

## 4. Dock Stability & Common Bug Regression Checks
- [ ] **Floating Liquid Glass Plate:** Verify centered bottom rounded pill with 1px inner specular highlight across Light, Dark, and Pure OLED modes + adaptive wallpaper tinting on wallpaper change.
- [ ] **Parabolic Magnification:** Hover horizontally along Dock icons -> confirm smooth raised-cosine scaling & upward lift at 60fps.
- [ ] **Edge-Clipping Bug Check:** Move cursor swiftly off the top or side edge of a magnified icon -> confirm top & side regions stay expanded until spring velocities reach zero (`dock->scaleMax <= 1.02f && !cursorInside`), never clipping icon tops.
- [ ] **Disappearing Per-Window Icons Bug Check:** Open 2+ windows of Edge / File Explorer with grouped buttons -> hover, click, and resize Taskbar -> confirm no app icon disappears (`UpdateMultiWindowClip`/`CreateMultiWindowClip` guard active).
- [ ] **Wake-From-Sleep Check:** Put PC to Sleep and wake it (`PBT_APMRESUMEAUTOMATIC` / `PBT_APMRESUMESUSPEND`) -> confirm Dock executes the 1px frame refresh pulse and all icons appear cleanly.
- [ ] **Smart Auto-Hide When Maximized:** Maximize an app window -> confirm Dock hides cleanly, reveals smoothly when cursor touches bottom 6px edge, and restores automatically on unmaximize.
- [ ] **Recycle Bin Integration:** Delete a file -> right-click Dock tail zone -> verify *Open Recycle Bin* and *Empty Trash…* state updates cleanly.

---

## 5. Custom OSD Pill Verification
- [ ] Press hardware **Volume Up / Down / Mute** keys -> confirm native Windows OSD (`XamlExplorerHostIslandWindow`) stays suppressed while MAC-MASTER's Liquid Glass OSD pill updates cleanly.
- [ ] Drag Windows system tray volume slider or another app's volume control -> confirm MAC-MASTER OSD pill still reacts via `IAudioEndpointVolumeCallback` (works even without keyboard keys).
- [ ] Press hardware **Brightness Up / Down** and **Caps Lock** -> confirm clean Brightness & Caps Lock pills appear at configured `bottomOffset`.
- [ ] **Non-OSD Flyout Guard:** Press `Alt+Tab` and hover window Maximize button (Snap Layouts) -> confirm Alt+Tab, Task View, and Snap Assist are **never** suppressed!

---

## 6. Phase 2: Spotlight, Launchpad & Top-Right Notifications
- [ ] **Spotlight (`Alt+Space`):**
  - Type `= (24 * 3) + sqrt(144)` -> verify live calculator row `= 84`, press `Enter` -> copies `84` cleanly.
  - Type `ter` or `edge` -> verify apps from `shell:AppsFolder` rank prefix-first with icons.
  - Type `bluetooth` or `dark` -> verify `ms-settings:` quick actions open exact Settings pages.
  - Type a filename from Desktop/Documents/Downloads -> verify Windows Search (`ISearchFolderItemFactory`) / fallback file matches resolve asynchronously without typing lag.
- [ ] **Launchpad:** Toggle Launchpad (or enable *Override Start Menu* and press `Win` key) -> verify smooth full-screen blurred 7×5 app grid, search filtering, mouse wheel / arrow pagination, and instant launch.
- [ ] **Notifications (`ShellExperienceHost.exe`):** Trigger a Windows toast notification (e.g., Settings -> System -> Notifications test, or PowerShell toast) -> verify it anchors in the **top-right corner** cleanly below the Menu Bar, styled with frosted Liquid Glass rounded corners.

---

## 7. Phase 2: Genie Window Animations (`mac-os-genie.wh.cpp`)
- [ ] Minimize and restore regular desktop apps (`Explorer`, `Chrome`, `Notepad`, `Code`) -> confirm Genie curve cleanly targets the matching Dock icon on the same monitor without a 1-frame restore flash.
- [ ] **Multi-Monitor Clamp Check:** Arrange monitors with vertical offset -> drag window near screen boundary and minimize -> confirm Genie overlay clamps cleanly within virtual desktop bounds.
- [ ] **Exclusion & Fullscreen Safety Check:** Launch `WindowsTerminal.exe`, `cmd.exe`, `pwsh.exe`, and a borderless/exclusive fullscreen game -> verify none inject Genie hooks or flicker/black-screen on minimize/focus loss.

---

## 8. Live Settings & Zero-Leftover Uninstall Check
- [ ] Open *Apple -> Menu Bar & Dock Settings…* -> toggle Theme Mode (`Light` / `Dark` / `OLED`), Dock size, Magnification %, Menu Bar height, and Spotlight hotkey (`Ctrl+Space`) -> confirm instant live application via `PostMessage` **with zero mod/Explorer restart**.
- [ ] **JSON Import / Export:** Export JSON config -> edit `dockIconSize` in JSON -> Import JSON -> verify immediate live update.
- [ ] **Clean Disable Test:** Disable both `mac-os-unified` and `mac-os-genie` in Windhawk UI:
  - Stock Windows 11 Taskbar height, auto-hide state, system tray, and stock taskbar borders return immediately.
  - Native Windows OSD and bottom-right toast notifications return to stock behavior with zero broken XAML brushes.
  - Zero windows remain cloaked (`DWMWA_CLOAK = 0`) and `windhawk.exe -tool-mod` exits cleanly.
