// ==WindhawkMod==
// @id              mac-os-unified
// @name            MAC-MASTER: macOS Tahoe Transformation Suite
// @description     Unified, ultra-lightweight macOS Tahoe / Liquid Glass suite for Windows 11: Top Menu Bar, Dynamic Island, Control Center, Native Dock, OSD Pill, Live Settings, Spotlight, Launchpad, and Top-Right Notifications.
// @version         1.0.0
// @author          MAC-MASTER
// @github          https://github.com/saimrohe11/MAC-MASTER
// @include         explorer.exe
// @include         windhawk.exe
// @include         ShellExperienceHost.exe
// @include         StartMenuExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -luuid -luser32 -lgdi32 -ldwmapi -lshell32 -lshcore -ladvapi32 -lruntimeobject -lcomctl32 -lversion -lcomdlg32 -lshlwapi -lpsapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MAC-MASTER: macOS Tahoe Transformation Suite

A cohesive, zero-conflict Windhawk transformation suite turning Windows 11 into a crisp macOS Tahoe / visionOS Liquid Glass desktop with near-zero idle CPU and instant clean uninstallability.

## Components
- **Top Menu Bar + Dynamic Island:** Brand System Menu (`About This PC`, `System Settings`, `Force Quit`, `Sleep/Restart/Shut Down`, `Menu Bar & Dock Settings`), live foreground app menu bar via UI Automation, interactive Dynamic Island (Media SMTC + artwork, Downloads, Clipboard, Battery, Timer), captured System Tray overflow icons, Wi-Fi/BT/Battery/Volume indicators, and macOS clock.
- **Control Center Flyout:** Real working Windows toggles and sliders — Wi-Fi & Bluetooth radios + network/device pickers, Dark Mode, Night Light, Do Not Disturb, Energy Saver, Display Brightness (WMI + DDC/CI), Master Sound + Default Audio Output Switcher + Per-App Audio Mixer.
- **Native Taskbar-to-Dock Transform:** Centered rounded Liquid Glass dock, 60fps parabolic hover magnification with 0% idle CPU, running dots, launch bounce, Recycle Bin integration, smart auto-hide when maximized, and explicit fixes for disappearing icons, wake-from-sleep refreshes, edge clipping after hover, and multi-monitor stability.
- **OSD Pill:** Suppresses native Windows OSD cleanly and responds to *all* volume changes (`IAudioEndpointVolumeCallback`), brightness, and Caps Lock.
- **Spotlight & Launchpad + Top-Right Notifications:** Global `Alt+Space` / optional `Win+S` & Start replacement, instant app/file/settings/calculator search, blurred Launchpad grid, and frosted top-right Windows toast notifications.
- **Live Settings Window:** Zero-restart macOS System Settings window with sidebar search and JSON Import/Export.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- themeMode: auto
  $name: Theme Mode
  $description: Liquid Glass appearance mode across the Menu Bar, Dock, Control Center, and overlays.
  $options:
  - auto: Follow Windows Light/Dark
  - light: Liquid Glass Light
  - dark: Liquid Glass Dark
  - oled: Pure OLED Black
- adaptiveWallpaperTint: true
  $name: Live Wallpaper-Adaptive Tinting
  $description: Subtly tints Liquid Glass surfaces from the active desktop wallpaper (refreshed on wallpaper change only).
- useSystemAccent: true
  $name: Blend Windows Accent Color
- menuBar:
  - enabled: true
    $name: Enable Top Menu Bar
  - height: 28
    $name: Menu Bar Height (px at 100%)
  - showOnAllMonitors: true
    $name: Show Menu Bar on All Monitors
  - hideOnFullscreen: true
    $name: Auto-Hide on Fullscreen Apps
  - showGlobalMenu: true
    $name: Show Active App Menus (File/Edit/View/Window/Help)
  - showDynamicIsland: true
    $name: Enable Dynamic Island Pill
  - clock24Hour: false
    $name: 24-Hour Clock
  - clockShowSeconds: false
    $name: Show Clock Seconds
  $name: Top Menu Bar & Dynamic Island
- dock:
  - enabled: true
    $name: Enable Native Taskbar-to-Dock Transform
  - iconSize: 46
    $name: Dock Icon Size (px)
  - magnification: 155
    $name: Hover Magnification (%)
  - magnificationRadius: 115
    $name: Magnification Radius (px)
  - cornerRadius: 20
    $name: Dock Corner Radius (px)
  - autoHide: false
    $name: Always Auto-Hide Dock
  - smartHideWhenMaximized: true
    $name: Smart-Hide When Window Maximized
  - bounceOnLaunch: true
    $name: Bounce Icon on App Launch
  - showRecycleBin: true
    $name: Show Recycle Bin in Dock
  - hideTaskbarTray: true
    $name: Hide Stock Taskbar Tray (Shown in Menu Bar)
  $name: macOS Dock
- osd:
  - enabled: true
    $name: Enable Liquid Glass OSD Pill
  - showVolume: true
    $name: Volume OSD
  - showBrightness: true
    $name: Brightness OSD
  - showCapsLock: true
    $name: Caps Lock OSD
  - bottomOffset: 78
    $name: Bottom Offset (px at 100%)
  $name: OSD Pill
- spotlight:
  - enabled: true
    $name: Enable Spotlight & Launchpad
  - hotkey: altSpace
    $name: Spotlight Global Hotkey
    $options:
    - altSpace: Alt + Space
    - ctrlSpace: Ctrl + Space
  - overrideStartMenu: false
    $name: Open Launchpad on Start Menu Trigger
  $name: Spotlight & Launchpad
- notifications:
  - enabled: true
    $name: Enable Top-Right Notification Placement & Glass Restyling
  - rightMargin: 12
    $name: Right Margin (px)
  - topGap: 10
    $name: Gap Below Menu Bar (px)
  - restyleCards: true
    $name: Apply Frosted Liquid Glass Toast Card Styling
  $name: Notifications
*/
// ==/WindhawkModSettings==

#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif
#ifdef GetCurrentTime
#undef GetCurrentTime
#endif

#include <windhawk_utils.h>

#include <audiopolicy.h>
#include <bluetoothapis.h>
#include <commctrl.h>
#include <commdlg.h>
#include <d2d1_1.h>
#include <dwmapi.h>
#include <dwrite_3.h>
#include <endpointvolume.h>
#include <highlevelmonitorconfigurationapi.h>
#include <mmdeviceapi.h>
#include <physicalmonitorenumerationapi.h>
#include <powrprof.h>
#include <psapi.h>
#include <roapi.h>
#include <sddl.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <shlobj.h>
#include <shlwapi.h>
#include <shobjidl.h>
#include <uiautomation.h>
#include <wbemidl.h>
#include <wincodec.h>
#include <windowsx.h>
#include <winstring.h>
#include <wlanapi.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwctype>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#ifdef GetCurrentTime
#undef GetCurrentTime
#endif

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>

// ============================================================================
// 1. SHARED DESIGN SYSTEM & LIQUID GLASS TOKENS (Synced from design/tokens.hpp)
// ============================================================================
// BEGIN MAC_MASTER_TOKENS
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace MacMaster::Tokens {

enum class ThemeMode : int {
    Auto = 0,
    Light = 1,
    Dark = 2,
    Oled = 3,
};

struct ColorRgba {
    float r = 0.0f;
    float g = 0.0f;
    float b = 0.0f;
    float a = 1.0f;

    static constexpr ColorRgba FromRgb(uint32_t rgb, float alpha = 1.0f) {
        return {
            ((rgb >> 16) & 0xFF) / 255.0f,
            ((rgb >> 8) & 0xFF) / 255.0f,
            (rgb & 0xFF) / 255.0f,
            alpha,
        };
    }

    constexpr uint32_t ToAabbggrr() const {
        auto clampByte = [](float v) -> uint32_t {
            int n = static_cast<int>(std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f);
            return static_cast<uint32_t>(n);
        };
        return (clampByte(a) << 24) | (clampByte(b) << 16) | (clampByte(g) << 8) | clampByte(r);
    }

    constexpr uint32_t ToAarrggbb() const {
        auto clampByte = [](float v) -> uint32_t {
            int n = static_cast<int>(std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f);
            return static_cast<uint32_t>(n);
        };
        return (clampByte(a) << 24) | (clampByte(r) << 16) | (clampByte(g) << 8) | clampByte(b);
    }

    constexpr ColorRgba WithAlpha(float alpha) const { return {r, g, b, alpha}; }

    constexpr ColorRgba Blend(const ColorRgba& other, float t) const {
        float k = std::clamp(t, 0.0f, 1.0f);
        return {
            r + (other.r - r) * k,
            g + (other.g - g) * k,
            b + (other.b - b) * k,
            a + (other.a - a) * k,
        };
    }
};

struct LayoutMetrics {
    static constexpr float kMenuBarHeight = 28.0f;
    static constexpr float kMenuBarPaddingX = 12.0f;
    static constexpr float kMenuBarItemGap = 4.0f;
    static constexpr float kMenuBarPillRadius = 7.0f;
    static constexpr float kMenuBarFontSize = 13.0f;
    static constexpr float kMenuBarIconSize = 14.0f;

    static constexpr float kIslandIdleWidth = 148.0f;
    static constexpr float kIslandIdleHeight = 22.0f;
    static constexpr float kIslandExpandedWidth = 348.0f;
    static constexpr float kIslandExpandedHeight = 96.0f;
    static constexpr float kIslandRadius = 15.0f;
    static constexpr float kIslandExpandedRadius = 24.0f;

    static constexpr float kDockIconSize = 46.0f;
    static constexpr float kDockIconGap = 8.0f;
    static constexpr float kDockPaddingX = 12.0f;
    static constexpr float kDockPaddingY = 8.0f;
    static constexpr float kDockBottomMargin = 8.0f;
    static constexpr float kDockCornerRadius = 20.0f;
    static constexpr float kDockMaxMagnification = 1.55f;
    static constexpr float kDockMagnificationRange = 115.0f;
    static constexpr float kDockRunningDotSize = 4.5f;

    static constexpr float kControlCenterWidth = 336.0f;
    static constexpr float kControlCenterPadding = 14.0f;
    static constexpr float kControlCenterGap = 10.0f;
    static constexpr float kControlCenterRadius = 18.0f;
    static constexpr float kControlCenterTileRadius = 13.0f;

    static constexpr float kOsdWidth = 216.0f;
    static constexpr float kOsdHeight = 44.0f;
    static constexpr float kOsdBottomOffset = 78.0f;
    static constexpr float kOsdRadius = 22.0f;

    static constexpr float kSpotlightWidth = 680.0f;
    static constexpr float kSpotlightSearchHeight = 56.0f;
    static constexpr float kSpotlightRadius = 20.0f;
    static constexpr float kSpotlightRowHeight = 44.0f;

    static constexpr float kNotificationWidth = 360.0f;
    static constexpr float kNotificationRadius = 16.0f;
    static constexpr float kNotificationTopGap = 10.0f;
    static constexpr float kNotificationRightMargin = 12.0f;
};

struct ThemePalette {
    bool isDark = true;
    bool isOled = false;

    ColorRgba surfaceBase{};
    ColorRgba surfaceElevated{};
    ColorRgba controlTile{};
    ColorRgba controlTileHover{};
    ColorRgba specularTop{};
    ColorRgba borderOuter{};
    ColorRgba borderInner{};
    ColorRgba textPrimary{};
    ColorRgba textSecondary{};
    ColorRgba textTertiary{};
    ColorRgba accent{};
    ColorRgba accentGreen{};
    ColorRgba accentOrange{};
    ColorRgba accentRed{};
    ColorRgba accentPurple{};
    ColorRgba selectionPill{};
    float shadowAlpha = 0.35f;
};

inline ThemePalette ResolvePalette(ThemeMode mode,
                                   bool systemDark,
                                   bool adaptiveTint,
                                   ColorRgba wallpaperTint,
                                   ColorRgba systemAccent) {
    bool dark = (mode == ThemeMode::Dark || mode == ThemeMode::Oled) ||
                (mode == ThemeMode::Auto && systemDark);
    bool oled = (mode == ThemeMode::Oled);

    ThemePalette p{};
    p.isDark = dark;
    p.isOled = oled;

    if (oled) {
        p.surfaceBase = ColorRgba::FromRgb(0x000000, 0.90f);
        p.surfaceElevated = ColorRgba::FromRgb(0x0B0C10, 0.95f);
        p.controlTile = ColorRgba::FromRgb(0xFFFFFF, 0.08f);
        p.controlTileHover = ColorRgba::FromRgb(0xFFFFFF, 0.14f);
        p.specularTop = ColorRgba::FromRgb(0xFFFFFF, 0.20f);
        p.borderOuter = ColorRgba::FromRgb(0xFFFFFF, 0.12f);
        p.borderInner = ColorRgba::FromRgb(0xFFFFFF, 0.11f);
        p.textPrimary = ColorRgba::FromRgb(0xFFFFFF, 1.0f);
        p.textSecondary = ColorRgba::FromRgb(0xA4AAB6, 1.0f);
        p.textTertiary = ColorRgba::FromRgb(0x6D7380, 1.0f);
        p.accent = ColorRgba::FromRgb(0x0A84FF, 1.0f);
        p.accentGreen = ColorRgba::FromRgb(0x30D158, 1.0f);
        p.accentOrange = ColorRgba::FromRgb(0xFF9F0A, 1.0f);
        p.accentRed = ColorRgba::FromRgb(0xFF453A, 1.0f);
        p.accentPurple = ColorRgba::FromRgb(0xBF5AF2, 1.0f);
        p.selectionPill = ColorRgba::FromRgb(0xFFFFFF, 0.15f);
        p.shadowAlpha = 0.64f;
    } else if (dark) {
        p.surfaceBase = ColorRgba::FromRgb(0x181A20, 0.68f);
        p.surfaceElevated = ColorRgba::FromRgb(0x23262F, 0.76f);
        p.controlTile = ColorRgba::FromRgb(0xFFFFFF, 0.10f);
        p.controlTileHover = ColorRgba::FromRgb(0xFFFFFF, 0.16f);
        p.specularTop = ColorRgba::FromRgb(0xFFFFFF, 0.24f);
        p.borderOuter = ColorRgba::FromRgb(0x000000, 0.42f);
        p.borderInner = ColorRgba::FromRgb(0xFFFFFF, 0.16f);
        p.textPrimary = ColorRgba::FromRgb(0xF5F7FA, 1.0f);
        p.textSecondary = ColorRgba::FromRgb(0xB5BCC9, 1.0f);
        p.textTertiary = ColorRgba::FromRgb(0x808796, 1.0f);
        p.accent = ColorRgba::FromRgb(0x0A84FF, 1.0f);
        p.accentGreen = ColorRgba::FromRgb(0x30D158, 1.0f);
        p.accentOrange = ColorRgba::FromRgb(0xFF9F0A, 1.0f);
        p.accentRed = ColorRgba::FromRgb(0xFF453A, 1.0f);
        p.accentPurple = ColorRgba::FromRgb(0xBF5AF2, 1.0f);
        p.selectionPill = ColorRgba::FromRgb(0xFFFFFF, 0.16f);
        p.shadowAlpha = 0.42f;
    } else {
        p.surfaceBase = ColorRgba::FromRgb(0xECF1F8, 0.68f);
        p.surfaceElevated = ColorRgba::FromRgb(0xFFFFFF, 0.78f);
        p.controlTile = ColorRgba::FromRgb(0xFFFFFF, 0.58f);
        p.controlTileHover = ColorRgba::FromRgb(0xFFFFFF, 0.78f);
        p.specularTop = ColorRgba::FromRgb(0xFFFFFF, 0.85f);
        p.borderOuter = ColorRgba::FromRgb(0x000000, 0.10f);
        p.borderInner = ColorRgba::FromRgb(0xFFFFFF, 0.58f);
        p.textPrimary = ColorRgba::FromRgb(0x111318, 1.0f);
        p.textSecondary = ColorRgba::FromRgb(0x515766, 1.0f);
        p.textTertiary = ColorRgba::FromRgb(0x7B8291, 1.0f);
        p.accent = ColorRgba::FromRgb(0x007AFF, 1.0f);
        p.accentGreen = ColorRgba::FromRgb(0x28CD41, 1.0f);
        p.accentOrange = ColorRgba::FromRgb(0xFF9500, 1.0f);
        p.accentRed = ColorRgba::FromRgb(0xFF3B30, 1.0f);
        p.accentPurple = ColorRgba::FromRgb(0xAF52DE, 1.0f);
        p.selectionPill = ColorRgba::FromRgb(0x000000, 0.08f);
        p.shadowAlpha = 0.18f;
    }

    if (systemAccent.a > 0.5f) {
        p.accent = p.accent.Blend(systemAccent.WithAlpha(1.0f), 0.35f);
    }

    if (adaptiveTint && !oled && wallpaperTint.a > 0.01f) {
        float w = dark ? 0.22f : 0.18f;
        p.surfaceBase = p.surfaceBase.Blend(wallpaperTint.WithAlpha(p.surfaceBase.a), w);
        p.surfaceElevated = p.surfaceElevated.Blend(wallpaperTint.WithAlpha(p.surfaceElevated.a), w * 0.75f);
    }

    return p;
}

// Smooth cubic-bezier solver (Newton-Raphson, 5 iterations) for Apple easing curves.
inline float SampleCubicBezier(float t, float x1, float y1, float x2, float y2) {
    float u = std::clamp(t, 0.0f, 1.0f);
    if (u <= 0.0f || u >= 1.0f) return u;

    auto sampleX = [&](float s) {
        float inv = 1.0f - s;
        return 3.0f * inv * inv * s * x1 + 3.0f * inv * s * s * x2 + s * s * s;
    };
    auto sampleDX = [&](float s) {
        float inv = 1.0f - s;
        return 3.0f * inv * inv * x1 + 6.0f * inv * s * (x2 - x1) + 3.0f * s * s * (1.0f - x2);
    };
    auto sampleY = [&](float s) {
        float inv = 1.0f - s;
        return 3.0f * inv * inv * s * y1 + 3.0f * inv * s * s * y2 + s * s * s;
    };

    float s = u;
    for (int i = 0; i < 5; i++) {
        float err = sampleX(s) - u;
        float dx = sampleDX(s);
        if (std::fabs(dx) < 1e-5f) break;
        s = std::clamp(s - err / dx, 0.0f, 1.0f);
    }
    return sampleY(s);
}

inline float EaseAppleDecel(float t) {
    return SampleCubicBezier(t, 0.16f, 1.0f, 0.30f, 1.0f);
}

inline float EaseAppleSnappy(float t) {
    return SampleCubicBezier(t, 0.22f, 1.0f, 0.36f, 1.0f);
}

struct SpringState {
    float value = 0.0f;
    float velocity = 0.0f;
    float target = 0.0f;

    void Step(float dtSec, float responseSec, float dampingRatio) {
        float r = std::max(0.05f, responseSec);
        float zeta = std::clamp(dampingRatio, 0.15f, 1.5f);
        float w = 6.283185307f / r;
        float k = w * w;
        float c = 2.0f * zeta * w;

        int substeps = std::max(1, static_cast<int>(std::ceil(dtSec / 0.004f)));
        float h = dtSec / static_cast<float>(substeps);
        for (int i = 0; i < substeps; i++) {
            float accel = k * (target - value) - c * velocity;
            velocity += accel * h;
            value += velocity * h;
        }
    }

    bool IsSettled(float eps = 0.002f) const {
        return std::fabs(target - value) < eps && std::fabs(velocity) < eps * 10.0f;
    }
};

}  // namespace MacMaster::Tokens
// END MAC_MASTER_TOKENS

// ============================================================================
// 2. COMPATIBILITY DEFINITIONS & DYNAMIC SYSTEM LOADERS
// ============================================================================

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif
#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif
#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif
#ifndef DWMSBT_TRANSIENTWINDOW
#define DWMSBT_TRANSIENTWINDOW 3
#endif
#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif
#ifndef DEVICE_NOTIFY_CALLBACK
#define DEVICE_NOTIFY_CALLBACK 0x00000002
typedef ULONG(CALLBACK* PDEVICE_NOTIFY_CALLBACK_ROUTINE)(PVOID Context, ULONG Type, PVOID Setting);
typedef struct _DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS {
    PDEVICE_NOTIFY_CALLBACK_ROUTINE Callback;
    PVOID Context;
} DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS, *PDEVICE_NOTIFY_SUBSCRIBE_PARAMETERS;
#endif
#ifndef PBT_APMRESUMEAUTOMATIC
#define PBT_APMRESUMEAUTOMATIC 0x0012
#endif
#ifndef PBT_APMRESUMESUSPEND
#define PBT_APMRESUMESUSPEND 0x0007
#endif
#ifndef WLAN_AVAILABLE_NETWORK_CONNECTED
#define WLAN_AVAILABLE_NETWORK_CONNECTED 0x00000001
#endif

namespace MacMaster {

using namespace MacMaster::Tokens;

enum class HostRole {
    Explorer,
    ToolLauncher,
    ToolUI,
    ShellExperience,
    StartHost,
    Unknown,
};

inline HMODULE g_hMod = nullptr;
inline HostRole g_role = HostRole::Unknown;
inline std::atomic<bool> g_unloading{false};

// Undocumented Win32 composition attribute for true Acrylic blur without per-frame capture loops.
struct ACCENT_POLICY {
    int AccentState;
    int AccentFlags;
    DWORD GradientColor;
    int AnimationId;
};
struct WINDOWCOMPOSITIONATTRIBDATA {
    int Attrib;
    void* pvData;
    SIZE_T cbData;
};
constexpr int WCA_ACCENT_POLICY = 19;
[[maybe_unused]] constexpr int ACCENT_DISABLED = 0;
constexpr int ACCENT_ENABLE_BLURBEHIND = 3;
constexpr int ACCENT_ENABLE_ACRYLICBLURBEHIND = 4;

// Undocumented IPolicyConfig for instant default audio device switching.
struct IPolicyConfigLite : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, PINT64, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR, ERole) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

constexpr CLSID kClsidPolicyConfig = {0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};
constexpr IID kIidPolicyConfig = {0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};
constexpr CLSID kClsidWbemLocator = {0x4590f811, 0x1d3a, 0x11d0, {0x89, 0x1f, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
constexpr IID kIidWbemLocator = {0xdc12a687, 0x737f, 0x11cf, {0x88, 0x4d, 0x00, 0xaa, 0x00, 0x4b, 0x2e, 0x24}};
constexpr CLSID kClsidMmDeviceEnum = {0xbcde0395, 0xe52f, 0x467c, {0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e}};
constexpr IID kIidMmDeviceEnum = {0xa95664d2, 0x9614, 0x4f35, {0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6}};
constexpr IID kIidAudioEndpointVolume = {0x5cdf2c82, 0x841e, 0x4546, {0x97, 0x22, 0x0c, 0xf7, 0x40, 0x78, 0x22, 0x9a}};
constexpr IID kIidAudioEndpointVolumeCallback = {0x657804fa, 0xd6ad, 0x4496, {0x8a, 0x60, 0x35, 0x27, 0x52, 0xaf, 0x4f, 0x89}};
constexpr IID kIidAudioSessionManager2 = {0x77aa99a0, 0x1bd6, 0x484f, {0x8b, 0xc7, 0x2c, 0x65, 0x4c, 0x9a, 0x9b, 0x6f}};
constexpr IID kIidAudioSessionControl2 = {0xbfb7ff88, 0x7239, 0x4fc9, {0x8f, 0xa2, 0x07, 0xc9, 0x50, 0xbe, 0x9c, 0x6d}};
constexpr IID kIidSimpleAudioVolume = {0x87ce5498, 0x68d6, 0x44e5, {0x92, 0x15, 0x6d, 0xa4, 0x7e, 0xf8, 0x83, 0xd8}};
constexpr IID kIidMmNotificationClient = {0x7991eec9, 0x7e89, 0x4d85, {0x83, 0x90, 0x6c, 0x70, 0x3c, 0xec, 0x60, 0xc0}};
constexpr PROPERTYKEY kPkeyDeviceFriendlyName = {{0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}}, 14};

// Dynamic System32 API loader so explorer/ShellExperienceHost never statically bind heavy UI DLLs.
struct SysApis {
    HMODULE hD2d1 = nullptr;
    HMODULE hDwrite = nullptr;
    HMODULE hWlan = nullptr;
    HMODULE hBth = nullptr;
    HMODULE hPowr = nullptr;
    HMODULE hDxva2 = nullptr;

    using D2D1CreateFactory_t = HRESULT(WINAPI*)(D2D1_FACTORY_TYPE, REFIID, const D2D1_FACTORY_OPTIONS*, void**);
    using DWriteCreateFactory_t = HRESULT(WINAPI*)(DWRITE_FACTORY_TYPE, REFIID, IUnknown**);
    using SetWindowCompositionAttribute_t = BOOL(WINAPI*)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
    using GetWindowBand_t = BOOL(WINAPI*)(HWND, PDWORD);
    using NtQueryWnf_t = LONG(NTAPI*)(const ULONGLONG*, const void*, const void*, ULONG*, void*, ULONG*);
    using NtUpdateWnf_t = LONG(NTAPI*)(const ULONGLONG*, const void*, ULONG, const void*, const void*, ULONG, ULONG);
    using RtlPublishWnf_t = LONG(NTAPI*)(ULONGLONG, const void*, const void*, ULONG, const void*);
    using NtQuerySysInfo_t = LONG(NTAPI*)(ULONG, PVOID, ULONG, PULONG);
    using RegSuspRes_t = HPOWERNOTIFY(WINAPI*)(HANDLE, DWORD);
    using UnregSuspRes_t = BOOL(WINAPI*)(HPOWERNOTIFY);
    using SetSuspendState_t = BOOLEAN(WINAPI*)(BOOLEAN, BOOLEAN, BOOLEAN);
    using PowerGetOverlay_t = DWORD(WINAPI*)(GUID*);
    using PowerSetOverlay_t = DWORD(WINAPI*)(GUID);

    D2D1CreateFactory_t pD2D1CreateFactory = nullptr;
    DWriteCreateFactory_t pDWriteCreateFactory = nullptr;
    SetWindowCompositionAttribute_t pSetWindowCompositionAttribute = nullptr;
    GetWindowBand_t pGetWindowBand = nullptr;
    NtQueryWnf_t pNtQueryWnf = nullptr;
    NtUpdateWnf_t pNtUpdateWnf = nullptr;
    RtlPublishWnf_t pRtlPublishWnf = nullptr;
    NtQuerySysInfo_t pNtQuerySysInfo = nullptr;
    RegSuspRes_t pRegisterSuspendResumeNotification = nullptr;
    UnregSuspRes_t pUnregisterSuspendResumeNotification = nullptr;
    SetSuspendState_t pSetSuspendState = nullptr;
    PowerGetOverlay_t pPowerGetOverlay = nullptr;
    PowerSetOverlay_t pPowerSetOverlay = nullptr;

    decltype(&WlanOpenHandle) pWlanOpenHandle = nullptr;
    decltype(&WlanCloseHandle) pWlanCloseHandle = nullptr;
    decltype(&WlanEnumInterfaces) pWlanEnumInterfaces = nullptr;
    decltype(&WlanQueryInterface) pWlanQueryInterface = nullptr;
    decltype(&WlanSetInterface) pWlanSetInterface = nullptr;
    decltype(&WlanGetAvailableNetworkList) pWlanGetAvailableNetworkList = nullptr;
    decltype(&WlanConnect) pWlanConnect = nullptr;
    decltype(&WlanFreeMemory) pWlanFreeMemory = nullptr;

    decltype(&BluetoothFindFirstDevice) pBtFindFirst = nullptr;
    decltype(&BluetoothFindNextDevice) pBtFindNext = nullptr;
    decltype(&BluetoothFindDeviceClose) pBtFindClose = nullptr;

    decltype(&GetNumberOfPhysicalMonitorsFromHMONITOR) pGetNumPhysMon = nullptr;
    decltype(&GetPhysicalMonitorsFromHMONITOR) pGetPhysMon = nullptr;
    decltype(&GetMonitorBrightness) pGetMonBright = nullptr;
    decltype(&SetMonitorBrightness) pSetMonBright = nullptr;
    decltype(&DestroyPhysicalMonitors) pDestroyPhysMon = nullptr;

    void InitCore() {
        HMODULE u32 = GetModuleHandleW(L"user32.dll");
        if (u32) {
            pSetWindowCompositionAttribute = (SetWindowCompositionAttribute_t)(void*)GetProcAddress(u32, "SetWindowCompositionAttribute");
            pGetWindowBand = (GetWindowBand_t)(void*)GetProcAddress(u32, "GetWindowBand");
            pRegisterSuspendResumeNotification = (RegSuspRes_t)(void*)GetProcAddress(u32, "RegisterSuspendResumeNotification");
            pUnregisterSuspendResumeNotification = (UnregSuspRes_t)(void*)GetProcAddress(u32, "UnregisterSuspendResumeNotification");
        }
        HMODULE nt = GetModuleHandleW(L"ntdll.dll");
        if (nt) {
            pNtQueryWnf = (NtQueryWnf_t)(void*)GetProcAddress(nt, "NtQueryWnfStateData");
            pNtUpdateWnf = (NtUpdateWnf_t)(void*)GetProcAddress(nt, "NtUpdateWnfStateData");
            pRtlPublishWnf = (RtlPublishWnf_t)(void*)GetProcAddress(nt, "RtlPublishWnfStateData");
            pNtQuerySysInfo = (NtQuerySysInfo_t)(void*)GetProcAddress(nt, "NtQuerySystemInformation");
        }
    }

    void InitToolUi() {
        InitCore();
        if (!hD2d1) hD2d1 = LoadLibraryExW(L"d2d1.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (hD2d1) pD2D1CreateFactory = (D2D1CreateFactory_t)(void*)GetProcAddress(hD2d1, "D2D1CreateFactory");

        if (!hDwrite) hDwrite = LoadLibraryExW(L"dwrite.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (hDwrite) pDWriteCreateFactory = (DWriteCreateFactory_t)(void*)GetProcAddress(hDwrite, "DWriteCreateFactory");

        if (!hWlan) hWlan = LoadLibraryExW(L"wlanapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (hWlan) {
            pWlanOpenHandle = (decltype(pWlanOpenHandle))(void*)GetProcAddress(hWlan, "WlanOpenHandle");
            pWlanCloseHandle = (decltype(pWlanCloseHandle))(void*)GetProcAddress(hWlan, "WlanCloseHandle");
            pWlanEnumInterfaces = (decltype(pWlanEnumInterfaces))(void*)GetProcAddress(hWlan, "WlanEnumInterfaces");
            pWlanQueryInterface = (decltype(pWlanQueryInterface))(void*)GetProcAddress(hWlan, "WlanQueryInterface");
            pWlanSetInterface = (decltype(pWlanSetInterface))(void*)GetProcAddress(hWlan, "WlanSetInterface");
            pWlanGetAvailableNetworkList = (decltype(pWlanGetAvailableNetworkList))(void*)GetProcAddress(hWlan, "WlanGetAvailableNetworkList");
            pWlanConnect = (decltype(pWlanConnect))(void*)GetProcAddress(hWlan, "WlanConnect");
            pWlanFreeMemory = (decltype(pWlanFreeMemory))(void*)GetProcAddress(hWlan, "WlanFreeMemory");
        }

        if (!hBth) hBth = LoadLibraryExW(L"bthprops.cpl", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!hBth) hBth = LoadLibraryExW(L"BluetoothApis.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (hBth) {
            pBtFindFirst = (decltype(pBtFindFirst))(void*)GetProcAddress(hBth, "BluetoothFindFirstDevice");
            pBtFindNext = (decltype(pBtFindNext))(void*)GetProcAddress(hBth, "BluetoothFindNextDevice");
            pBtFindClose = (decltype(pBtFindClose))(void*)GetProcAddress(hBth, "BluetoothFindDeviceClose");
        }

        if (!hPowr) hPowr = LoadLibraryExW(L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (hPowr) {
            pSetSuspendState = (SetSuspendState_t)(void*)GetProcAddress(hPowr, "SetSuspendState");
            pPowerGetOverlay = (PowerGetOverlay_t)(void*)GetProcAddress(hPowr, "PowerGetEffectiveOverlayScheme");
            pPowerSetOverlay = (PowerSetOverlay_t)(void*)GetProcAddress(hPowr, "PowerSetActiveOverlayScheme");
        }

        if (!hDxva2) hDxva2 = LoadLibraryExW(L"dxva2.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (hDxva2) {
            pGetNumPhysMon = (decltype(pGetNumPhysMon))(void*)GetProcAddress(hDxva2, "GetNumberOfPhysicalMonitorsFromHMONITOR");
            pGetPhysMon = (decltype(pGetPhysMon))(void*)GetProcAddress(hDxva2, "GetPhysicalMonitorsFromHMONITOR");
            pGetMonBright = (decltype(pGetMonBright))(void*)GetProcAddress(hDxva2, "GetMonitorBrightness");
            pSetMonBright = (decltype(pSetMonBright))(void*)GetProcAddress(hDxva2, "SetMonitorBrightness");
            pDestroyPhysMon = (decltype(pDestroyPhysMon))(void*)GetProcAddress(hDxva2, "DestroyPhysicalMonitors");
        }
    }

    void Uninit() {
        auto freeLib = [](HMODULE& h) {
            if (h) { FreeLibrary(h); h = nullptr; }
        };
        freeLib(hDxva2);
        freeLib(hPowr);
        freeLib(hBth);
        freeLib(hWlan);
        freeLib(hDwrite);
        freeLib(hD2d1);
    }
};

inline SysApis g_sys;

template <typename T>
inline void SafeRelease(T*& p) {
    if (p) {
        p->Release();
        p = nullptr;
    }
}

inline std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) { return static_cast<wchar_t>(::towlower(c)); });
    return s;
}

inline std::wstring GetProcessBaseName(DWORD pid) {
    if (!pid) return {};
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!h) return {};
    wchar_t buf[MAX_PATH]{};
    DWORD len = ARRAYSIZE(buf);
    bool ok = QueryFullProcessImageNameW(h, 0, buf, &len) != FALSE;
    CloseHandle(h);
    if (!ok) return {};
    PCWSTR slash = wcsrchr(buf, L'\\');
    return slash ? std::wstring(slash + 1) : std::wstring(buf);
}

inline std::wstring GetProcessFullPath(DWORD pid) {
    if (!pid) return {};
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (h) {
        wchar_t buf[MAX_PATH * 2]{};
        DWORD len = ARRAYSIZE(buf);
        bool ok = QueryFullProcessImageNameW(h, 0, buf, &len) != FALSE;
        CloseHandle(h);
        if (ok) return buf;
    }
    if (g_sys.pNtQuerySysInfo) {
        struct {
            HANDLE pidHandle;
            USHORT len;
            USHORT maxLen;
            PWSTR buf;
        } info{};
        wchar_t dev[MAX_PATH * 2]{};
        info.pidHandle = reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(pid));
        info.maxLen = sizeof(dev);
        info.buf = dev;
        if (g_sys.pNtQuerySysInfo(88, &info, sizeof(info), nullptr) >= 0 && info.len > 0) {
            std::wstring devPath(dev, info.len / sizeof(wchar_t));
            wchar_t drive[] = L"A:";
            wchar_t target[MAX_PATH]{};
            for (wchar_t ch = L'A'; ch <= L'Z'; ch++) {
                drive[0] = ch;
                if (!QueryDosDeviceW(drive, target, ARRAYSIZE(target))) continue;
                size_t tlen = wcslen(target);
                if (devPath.size() > tlen && devPath[tlen] == L'\\' && devPath.compare(0, tlen, target) == 0) {
                    return std::wstring(drive) + devPath.substr(tlen);
                }
            }
        }
    }
    return {};
}

// ============================================================================
// 3. SETTINGS & LIVE JSON CONFIG ENGINE
// ============================================================================

enum class HotkeyKind : int {
    AltSpace = 0,
    CtrlSpace = 1,
};

struct Config {
    ThemeMode themeMode = ThemeMode::Auto;
    bool adaptiveWallpaperTint = true;
    bool useSystemAccent = true;

    bool menuBarEnabled = true;
    int menuBarHeight = 28;
    bool menuBarAllMonitors = true;
    bool menuBarHideFullscreen = true;
    bool menuBarGlobalMenu = true;
    bool menuBarDynamicIsland = true;
    bool clock24Hour = false;
    bool clockShowSeconds = false;

    bool dockEnabled = true;
    int dockIconSize = 46;
    int dockMagnification = 155;
    int dockMagRadius = 115;
    int dockCornerRadius = 20;
    bool dockAutoHide = false;
    bool dockSmartHideMax = true;
    bool dockBounceLaunch = true;
    bool dockShowRecycleBin = true;
    bool dockHideTaskbarTray = true;

    bool osdEnabled = true;
    bool osdShowVolume = true;
    bool osdShowBrightness = true;
    bool osdShowCapsLock = true;
    int osdBottomOffset = 78;

    bool spotlightEnabled = true;
    HotkeyKind spotlightHotkey = HotkeyKind::AltSpace;
    bool launchpadOverrideStart = false;

    bool notificationsEnabled = true;
    int notificationsRightMargin = 12;
    int notificationsTopGap = 10;
    bool notificationsRestyle = true;
};

inline Config g_cfg;

// Reads live override from Wh_GetIntValue if user changed it in Settings UI, else Windhawk setting.
inline int ReadEffectiveInt(PCWSTR ovrKey, PCWSTR whSetting, int defVal, int minVal, int maxVal) {
    int marker = Wh_GetIntValue(ovrKey, INT_MIN);
    int v = (marker != INT_MIN) ? marker : Wh_GetIntSetting(whSetting);
    // Wh_GetIntSetting returns 0 when unset in some test stubs; only apply defVal if sentinel needed
    (void)defVal;
    return std::clamp(v, minVal, maxVal);
}

inline bool ReadEffectiveBool(PCWSTR ovrKey, PCWSTR whSetting) {
    int marker = Wh_GetIntValue(ovrKey, -1);
    if (marker == 0 || marker == 1) return marker == 1;
    return Wh_GetIntSetting(whSetting) != 0;
}

inline void LoadConfig(Config& c) {
    wchar_t themeBuf[32]{};
    if (Wh_GetStringValue(L"ovr.themeMode", themeBuf, ARRAYSIZE(themeBuf)) > 0) {
        if (wcscmp(themeBuf, L"light") == 0) c.themeMode = ThemeMode::Light;
        else if (wcscmp(themeBuf, L"dark") == 0) c.themeMode = ThemeMode::Dark;
        else if (wcscmp(themeBuf, L"oled") == 0) c.themeMode = ThemeMode::Oled;
        else c.themeMode = ThemeMode::Auto;
    } else {
        auto s = WindhawkUtils::StringSetting::make(L"themeMode");
        if (wcscmp(s, L"light") == 0) c.themeMode = ThemeMode::Light;
        else if (wcscmp(s, L"dark") == 0) c.themeMode = ThemeMode::Dark;
        else if (wcscmp(s, L"oled") == 0) c.themeMode = ThemeMode::Oled;
        else c.themeMode = ThemeMode::Auto;
    }

    c.adaptiveWallpaperTint = ReadEffectiveBool(L"ovr.adaptiveTint", L"adaptiveWallpaperTint");
    c.useSystemAccent = ReadEffectiveBool(L"ovr.systemAccent", L"useSystemAccent");

    c.menuBarEnabled = ReadEffectiveBool(L"ovr.menuBar.enabled", L"menuBar.enabled");
    c.menuBarHeight = std::clamp(ReadEffectiveInt(L"ovr.menuBar.height", L"menuBar.height", 28, 22, 42), 22, 42);
    if (c.menuBarHeight == 0) c.menuBarHeight = 28;
    c.menuBarAllMonitors = ReadEffectiveBool(L"ovr.menuBar.allMon", L"menuBar.showOnAllMonitors");
    c.menuBarHideFullscreen = ReadEffectiveBool(L"ovr.menuBar.hideFs", L"menuBar.hideOnFullscreen");
    c.menuBarGlobalMenu = ReadEffectiveBool(L"ovr.menuBar.globalMenu", L"menuBar.showGlobalMenu");
    c.menuBarDynamicIsland = ReadEffectiveBool(L"ovr.menuBar.island", L"menuBar.showDynamicIsland");
    c.clock24Hour = ReadEffectiveBool(L"ovr.menuBar.clock24", L"menuBar.clock24Hour");
    c.clockShowSeconds = ReadEffectiveBool(L"ovr.menuBar.clockSec", L"menuBar.clockShowSeconds");

    c.dockEnabled = ReadEffectiveBool(L"ovr.dock.enabled", L"dock.enabled");
    c.dockIconSize = std::clamp(ReadEffectiveInt(L"ovr.dock.iconSize", L"dock.iconSize", 46, 28, 72), 28, 72);
    c.dockMagnification = std::clamp(ReadEffectiveInt(L"ovr.dock.mag", L"dock.magnification", 155, 100, 210), 100, 210);
    c.dockMagRadius = std::clamp(ReadEffectiveInt(L"ovr.dock.magRad", L"dock.magnificationRadius", 115, 50, 240), 50, 240);
    c.dockCornerRadius = std::clamp(ReadEffectiveInt(L"ovr.dock.radius", L"dock.cornerRadius", 20, 0, 32), 0, 32);
    c.dockAutoHide = ReadEffectiveBool(L"ovr.dock.autoHide", L"dock.autoHide");
    c.dockSmartHideMax = ReadEffectiveBool(L"ovr.dock.smartHide", L"dock.smartHideWhenMaximized");
    c.dockBounceLaunch = ReadEffectiveBool(L"ovr.dock.bounce", L"dock.bounceOnLaunch");
    c.dockShowRecycleBin = ReadEffectiveBool(L"ovr.dock.trash", L"dock.showRecycleBin");
    c.dockHideTaskbarTray = ReadEffectiveBool(L"ovr.dock.hideTray", L"dock.hideTaskbarTray");

    c.osdEnabled = ReadEffectiveBool(L"ovr.osd.enabled", L"osd.enabled");
    c.osdShowVolume = ReadEffectiveBool(L"ovr.osd.vol", L"osd.showVolume");
    c.osdShowBrightness = ReadEffectiveBool(L"ovr.osd.bri", L"osd.showBrightness");
    c.osdShowCapsLock = ReadEffectiveBool(L"ovr.osd.caps", L"osd.showCapsLock");
    c.osdBottomOffset = std::clamp(ReadEffectiveInt(L"ovr.osd.offset", L"osd.bottomOffset", 78, 24, 240), 24, 240);

    c.spotlightEnabled = ReadEffectiveBool(L"ovr.spot.enabled", L"spotlight.enabled");
    int hkOvr = Wh_GetIntValue(L"ovr.spot.hotkey", -1);
    if (hkOvr >= 0) {
        c.spotlightHotkey = (hkOvr == 1) ? HotkeyKind::CtrlSpace : HotkeyKind::AltSpace;
    } else {
        auto hk = WindhawkUtils::StringSetting::make(L"spotlight.hotkey");
        c.spotlightHotkey = (wcscmp(hk, L"ctrlSpace") == 0) ? HotkeyKind::CtrlSpace : HotkeyKind::AltSpace;
    }
    c.launchpadOverrideStart = ReadEffectiveBool(L"ovr.spot.start", L"spotlight.overrideStartMenu");

    c.notificationsEnabled = ReadEffectiveBool(L"ovr.notif.enabled", L"notifications.enabled");
    c.notificationsRightMargin = std::clamp(ReadEffectiveInt(L"ovr.notif.right", L"notifications.rightMargin", 12, 0, 64), 0, 64);
    c.notificationsTopGap = std::clamp(ReadEffectiveInt(L"ovr.notif.topGap", L"notifications.topGap", 10, 0, 64), 0, 64);
    c.notificationsRestyle = ReadEffectiveBool(L"ovr.notif.restyle", L"notifications.restyleCards");
}

inline std::string ExportConfigJson(const Config& c) {
    auto themeStr = [](ThemeMode m) {
        switch (m) {
            case ThemeMode::Light: return "light";
            case ThemeMode::Dark: return "dark";
            case ThemeMode::Oled: return "oled";
            default: return "auto";
        }
    };
    std::ostringstream ss;
    ss << "{\n"
       << "  \"schema\": \"mac-master-config-v1\",\n"
       << "  \"themeMode\": \"" << themeStr(c.themeMode) << "\",\n"
       << "  \"adaptiveWallpaperTint\": " << (c.adaptiveWallpaperTint ? "true" : "false") << ",\n"
       << "  \"useSystemAccent\": " << (c.useSystemAccent ? "true" : "false") << ",\n"
       << "  \"menuBarEnabled\": " << (c.menuBarEnabled ? "true" : "false") << ",\n"
       << "  \"menuBarHeight\": " << c.menuBarHeight << ",\n"
       << "  \"menuBarAllMonitors\": " << (c.menuBarAllMonitors ? "true" : "false") << ",\n"
       << "  \"menuBarHideFullscreen\": " << (c.menuBarHideFullscreen ? "true" : "false") << ",\n"
       << "  \"menuBarGlobalMenu\": " << (c.menuBarGlobalMenu ? "true" : "false") << ",\n"
       << "  \"menuBarDynamicIsland\": " << (c.menuBarDynamicIsland ? "true" : "false") << ",\n"
       << "  \"clock24Hour\": " << (c.clock24Hour ? "true" : "false") << ",\n"
       << "  \"clockShowSeconds\": " << (c.clockShowSeconds ? "true" : "false") << ",\n"
       << "  \"dockEnabled\": " << (c.dockEnabled ? "true" : "false") << ",\n"
       << "  \"dockIconSize\": " << c.dockIconSize << ",\n"
       << "  \"dockMagnification\": " << c.dockMagnification << ",\n"
       << "  \"dockMagRadius\": " << c.dockMagRadius << ",\n"
       << "  \"dockCornerRadius\": " << c.dockCornerRadius << ",\n"
       << "  \"dockAutoHide\": " << (c.dockAutoHide ? "true" : "false") << ",\n"
       << "  \"dockSmartHideMax\": " << (c.dockSmartHideMax ? "true" : "false") << ",\n"
       << "  \"dockBounceLaunch\": " << (c.dockBounceLaunch ? "true" : "false") << ",\n"
       << "  \"dockShowRecycleBin\": " << (c.dockShowRecycleBin ? "true" : "false") << ",\n"
       << "  \"dockHideTaskbarTray\": " << (c.dockHideTaskbarTray ? "true" : "false") << ",\n"
       << "  \"osdEnabled\": " << (c.osdEnabled ? "true" : "false") << ",\n"
       << "  \"osdShowVolume\": " << (c.osdShowVolume ? "true" : "false") << ",\n"
       << "  \"osdShowBrightness\": " << (c.osdShowBrightness ? "true" : "false") << ",\n"
       << "  \"osdShowCapsLock\": " << (c.osdShowCapsLock ? "true" : "false") << ",\n"
       << "  \"osdBottomOffset\": " << c.osdBottomOffset << ",\n"
       << "  \"spotlightEnabled\": " << (c.spotlightEnabled ? "true" : "false") << ",\n"
       << "  \"spotlightHotkey\": \"" << (c.spotlightHotkey == HotkeyKind::CtrlSpace ? "ctrlSpace" : "altSpace") << "\",\n"
       << "  \"launchpadOverrideStart\": " << (c.launchpadOverrideStart ? "true" : "false") << ",\n"
       << "  \"notificationsEnabled\": " << (c.notificationsEnabled ? "true" : "false") << ",\n"
       << "  \"notificationsRightMargin\": " << c.notificationsRightMargin << ",\n"
       << "  \"notificationsTopGap\": " << c.notificationsTopGap << ",\n"
       << "  \"notificationsRestyle\": " << (c.notificationsRestyle ? "true" : "false") << "\n"
       << "}\n";
    return ss.str();
}

inline bool ImportConfigJson(const std::string& json) {
    if (json.find("\"mac-master-config-v1\"") == std::string::npos) return false;
    auto readBool = [&](const char* key, bool& out) -> bool {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle);
        if (pos == std::string::npos) return false;
        size_t colon = json.find(':', pos + needle.size());
        if (colon == std::string::npos) return false;
        size_t val = json.find_first_not_of(" \t\r\n", colon + 1);
        if (val == std::string::npos) return false;
        if (json.compare(val, 4, "true") == 0) { out = true; return true; }
        if (json.compare(val, 5, "false") == 0) { out = false; return true; }
        return false;
    };
    auto readInt = [&](const char* key, int& out) -> bool {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle);
        if (pos == std::string::npos) return false;
        size_t colon = json.find(':', pos + needle.size());
        if (colon == std::string::npos) return false;
        size_t val = json.find_first_not_of(" \t\r\n", colon + 1);
        if (val == std::string::npos) return false;
        char* endPtr = nullptr;
        long parsed = std::strtol(json.c_str() + val, &endPtr, 10);
        if (endPtr == json.c_str() + val) return false;
        out = static_cast<int>(parsed);
        return true;
    };
    auto readStr = [&](const char* key, std::string& out) -> bool {
        std::string needle = std::string("\"") + key + "\"";
        size_t pos = json.find(needle);
        if (pos == std::string::npos) return false;
        size_t colon = json.find(':', pos + needle.size());
        if (colon == std::string::npos) return false;
        size_t q1 = json.find('"', colon + 1);
        if (q1 == std::string::npos) return false;
        size_t q2 = json.find('"', q1 + 1);
        if (q2 == std::string::npos) return false;
        out = json.substr(q1 + 1, q2 - q1 - 1);
        return true;
    };

    std::string strVal;
    if (readStr("themeMode", strVal)) {
        Wh_SetStringValue(L"ovr.themeMode",
                          strVal == "light" ? L"light" :
                          strVal == "dark"  ? L"dark" :
                          strVal == "oled"  ? L"oled" : L"auto");
    }
    bool b = false;
    int n = 0;
    if (readBool("adaptiveWallpaperTint", b)) Wh_SetIntValue(L"ovr.adaptiveTint", b ? 1 : 0);
    if (readBool("useSystemAccent", b)) Wh_SetIntValue(L"ovr.systemAccent", b ? 1 : 0);
    if (readBool("menuBarEnabled", b)) Wh_SetIntValue(L"ovr.menuBar.enabled", b ? 1 : 0);
    if (readInt("menuBarHeight", n)) Wh_SetIntValue(L"ovr.menuBar.height", std::clamp(n, 22, 42));
    if (readBool("menuBarAllMonitors", b)) Wh_SetIntValue(L"ovr.menuBar.allMon", b ? 1 : 0);
    if (readBool("menuBarHideFullscreen", b)) Wh_SetIntValue(L"ovr.menuBar.hideFs", b ? 1 : 0);
    if (readBool("menuBarGlobalMenu", b)) Wh_SetIntValue(L"ovr.menuBar.globalMenu", b ? 1 : 0);
    if (readBool("menuBarDynamicIsland", b)) Wh_SetIntValue(L"ovr.menuBar.island", b ? 1 : 0);
    if (readBool("clock24Hour", b)) Wh_SetIntValue(L"ovr.menuBar.clock24", b ? 1 : 0);
    if (readBool("clockShowSeconds", b)) Wh_SetIntValue(L"ovr.menuBar.clockSec", b ? 1 : 0);

    if (readBool("dockEnabled", b)) Wh_SetIntValue(L"ovr.dock.enabled", b ? 1 : 0);
    if (readInt("dockIconSize", n)) Wh_SetIntValue(L"ovr.dock.iconSize", std::clamp(n, 28, 72));
    if (readInt("dockMagnification", n)) Wh_SetIntValue(L"ovr.dock.mag", std::clamp(n, 100, 210));
    if (readInt("dockMagRadius", n)) Wh_SetIntValue(L"ovr.dock.magRad", std::clamp(n, 50, 240));
    if (readInt("dockCornerRadius", n)) Wh_SetIntValue(L"ovr.dock.radius", std::clamp(n, 0, 32));
    if (readBool("dockAutoHide", b)) Wh_SetIntValue(L"ovr.dock.autoHide", b ? 1 : 0);
    if (readBool("dockSmartHideMax", b)) Wh_SetIntValue(L"ovr.dock.smartHide", b ? 1 : 0);
    if (readBool("dockBounceLaunch", b)) Wh_SetIntValue(L"ovr.dock.bounce", b ? 1 : 0);
    if (readBool("dockShowRecycleBin", b)) Wh_SetIntValue(L"ovr.dock.trash", b ? 1 : 0);
    if (readBool("dockHideTaskbarTray", b)) Wh_SetIntValue(L"ovr.dock.hideTray", b ? 1 : 0);

    if (readBool("osdEnabled", b)) Wh_SetIntValue(L"ovr.osd.enabled", b ? 1 : 0);
    if (readBool("osdShowVolume", b)) Wh_SetIntValue(L"ovr.osd.vol", b ? 1 : 0);
    if (readBool("osdShowBrightness", b)) Wh_SetIntValue(L"ovr.osd.bri", b ? 1 : 0);
    if (readBool("osdShowCapsLock", b)) Wh_SetIntValue(L"ovr.osd.caps", b ? 1 : 0);
    if (readInt("osdBottomOffset", n)) Wh_SetIntValue(L"ovr.osd.offset", std::clamp(n, 24, 240));

    if (readBool("spotlightEnabled", b)) Wh_SetIntValue(L"ovr.spot.enabled", b ? 1 : 0);
    if (readStr("spotlightHotkey", strVal)) Wh_SetIntValue(L"ovr.spot.hotkey", strVal == "ctrlSpace" ? 1 : 0);
    if (readBool("launchpadOverrideStart", b)) Wh_SetIntValue(L"ovr.spot.start", b ? 1 : 0);

    if (readBool("notificationsEnabled", b)) Wh_SetIntValue(L"ovr.notif.enabled", b ? 1 : 0);
    if (readInt("notificationsRightMargin", n)) Wh_SetIntValue(L"ovr.notif.right", std::clamp(n, 0, 64));
    if (readInt("notificationsTopGap", n)) Wh_SetIntValue(L"ovr.notif.topGap", std::clamp(n, 0, 64));
    if (readBool("notificationsRestyle", b)) Wh_SetIntValue(L"ovr.notif.restyle", b ? 1 : 0);
    return true;
}

// ============================================================================
// 4. CROSS-PROCESS IPC & SHARED STATE
// ============================================================================

struct SharedState {
    uint32_t version = 1;
    uint32_t toolUiPid = 0;
    uint32_t explorerPid = 0;
    uint64_t toolUiHwnd = 0;
    uint64_t explorerIpcHwnd = 0;

    int32_t menuBarHeightDip = 28;
    int32_t isDark = 1;
    int32_t isOled = 0;
    uint32_t accentArgb = 0xFF0A84FF;
    uint32_t glassArgb = 0xAD181A20;
    uint32_t borderArgb = 0x29FFFFFF;

    int32_t notificationsEnabled = 1;
    int32_t notificationsRightMargin = 12;
    int32_t notificationsTopGap = 10;
    int32_t notificationsRestyle = 1;

    int32_t osdEnabled = 1;
    int32_t spotlightOverrideStart = 0;
    int32_t dockEnabled = 1;
};

struct IpcHub {
    HANDLE mapHandle = nullptr;
    SharedState* state = nullptr;

    UINT msgReload = 0;
    UINT msgOpenSettings = 0;
    UINT msgOpenControlCenter = 0;
    UINT msgToggleSpotlight = 0;
    UINT msgToggleLaunchpad = 0;
    UINT msgOsdPing = 0;
    UINT msgTrayClick = 0;
    UINT msgNotifSync = 0;

    static constexpr ULONG_PTR kCopyTrayIcons = 0x4D414301;
    static constexpr ULONG_PTR kCopyTrayForwardClick = 0x4D414302;
    static constexpr ULONG_PTR kCopyDownloadAlert = 0x4D414303;

    void InitMessages() {
        msgReload = RegisterWindowMessageW(L"MacMaster_Msg_Reload_v1");
        msgOpenSettings = RegisterWindowMessageW(L"MacMaster_Msg_OpenSettings_v1");
        msgOpenControlCenter = RegisterWindowMessageW(L"MacMaster_Msg_OpenCC_v1");
        msgToggleSpotlight = RegisterWindowMessageW(L"MacMaster_Msg_ToggleSpotlight_v1");
        msgToggleLaunchpad = RegisterWindowMessageW(L"MacMaster_Msg_ToggleLaunchpad_v1");
        msgOsdPing = RegisterWindowMessageW(L"MacMaster_Msg_OsdPing_v1");
        msgTrayClick = RegisterWindowMessageW(L"MacMaster_Msg_TrayClick_v1");
        msgNotifSync = RegisterWindowMessageW(L"MacMaster_Msg_NotifSync_v1");
    }

    bool Open() {
        InitMessages();
        mapHandle = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, sizeof(SharedState),
                                       L"Local\\MacMaster_SharedState_v1");
        if (!mapHandle) return false;
        bool created = (GetLastError() != ERROR_ALREADY_EXISTS);
        state = static_cast<SharedState*>(MapViewOfFile(mapHandle, FILE_MAP_ALL_ACCESS, 0, 0, sizeof(SharedState)));
        if (!state) {
            CloseHandle(mapHandle);
            mapHandle = nullptr;
            return false;
        }
        if (created) {
            *state = SharedState{};
        }
        return true;
    }

    void Close() {
        if (state) {
            UnmapViewOfFile(state);
            state = nullptr;
        }
        if (mapHandle) {
            CloseHandle(mapHandle);
            mapHandle = nullptr;
        }
    }

    HWND ToolUiHwnd() const {
        return state ? reinterpret_cast<HWND>(static_cast<ULONG_PTR>(state->toolUiHwnd)) : nullptr;
    }

    HWND ExplorerHwnd() const {
        return state ? reinterpret_cast<HWND>(static_cast<ULONG_PTR>(state->explorerIpcHwnd)) : nullptr;
    }
};

inline IpcHub g_ipc;

#pragma pack(push, 4)
struct TrayNotifyItemWire {
    uint64_t ownerHwnd;
    uint32_t id;
    uint32_t callbackMsg;
    uint32_t version;
    uint32_t hidden;
    uint32_t processId;
    uint32_t width;
    uint32_t height;
    wchar_t tip[128];
    uint32_t bgraPixels[16 * 16];  // Normalized 16x16 premultiplied ARGB icon payload
};

struct TrayClickWire {
    uint64_t ownerHwnd;
    uint32_t id;
    uint32_t callbackMsg;
    uint32_t mouseMsg;
    uint32_t version;
    int32_t screenX;
    int32_t screenY;
};
#pragma pack(pop)

// ============================================================================
// 5. THEME & WALLPAPER-ADAPTIVE LIQUID GLASS ENGINE
// ============================================================================

inline bool ReadSystemDarkMode() {
    DWORD val = 1;
    DWORD sz = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &val, &sz) == ERROR_SUCCESS) {
        return val == 0;
    }
    return true;
}

inline ColorRgba ReadWindowsAccentColor() {
    DWORD abgr = 0;
    DWORD sz = sizeof(abgr);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor",
                     RRF_RT_REG_DWORD, nullptr, &abgr, &sz) == ERROR_SUCCESS) {
        return {
            (abgr & 0xFF) / 255.0f,
            ((abgr >> 8) & 0xFF) / 255.0f,
            ((abgr >> 16) & 0xFF) / 255.0f,
            1.0f,
        };
    }
    DWORD argb = 0;
    BOOL opaque = FALSE;
    if (SUCCEEDED(DwmGetColorizationColor(&argb, &opaque))) {
        return {
            ((argb >> 16) & 0xFF) / 255.0f,
            ((argb >> 8) & 0xFF) / 255.0f,
            (argb & 0xFF) / 255.0f,
            1.0f,
        };
    }
    return {0.04f, 0.52f, 1.0f, 1.0f};
}

// Samples desktop wallpaper ONLY on startup and wallpaper change (zero per-frame overhead).
inline ColorRgba SampleWallpaperAverageTint() {
    wchar_t path[MAX_PATH * 2]{};
    if (!SystemParametersInfoW(SPI_GETDESKWALLPAPER, ARRAYSIZE(path), path, 0) || !path[0]) {
        return {0, 0, 0, 0};
    }
    IWICImagingFactory* wic = nullptr;
    constexpr CLSID kClsidWic = {0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
    constexpr IID kIidWic = {0xec5ec8a9, 0xc395, 0x4314, {0x9c, 0x77, 0x54, 0xd7, 0xa9, 0x35, 0xff, 0x70}};
    if (FAILED(CoCreateInstance(kClsidWic, nullptr, CLSCTX_INPROC_SERVER, kIidWic, reinterpret_cast<void**>(&wic))) || !wic) {
        return {0, 0, 0, 0};
    }

    ColorRgba result{0, 0, 0, 0};
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* conv = nullptr;

    if (SUCCEEDED(wic->CreateDecoderFromFilename(path, nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad, &decoder)) && decoder &&
        SUCCEEDED(decoder->GetFrame(0, &frame)) && frame &&
        SUCCEEDED(wic->CreateBitmapScaler(&scaler)) && scaler &&
        SUCCEEDED(scaler->Initialize(frame, 24, 24, WICBitmapInterpolationModeLinear)) &&
        SUCCEEDED(wic->CreateFormatConverter(&conv)) && conv &&
        SUCCEEDED(conv->Initialize(scaler, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr, 0.0,
                                   WICBitmapPaletteTypeCustom))) {
        std::array<uint8_t, 24 * 24 * 4> px{};
        if (SUCCEEDED(conv->CopyPixels(nullptr, 24 * 4, static_cast<UINT>(px.size()), px.data()))) {
            double sumR = 0, sumG = 0, sumB = 0;
            constexpr int count = 24 * 24;
            for (int i = 0; i < count; i++) {
                sumB += px[i * 4 + 0];
                sumG += px[i * 4 + 1];
                sumR += px[i * 4 + 2];
            }
            float r = static_cast<float>(sumR / (count * 255.0));
            float g = static_cast<float>(sumG / (count * 255.0));
            float b = static_cast<float>(sumB / (count * 255.0));
            float luma = 0.299f * r + 0.587f * g + 0.114f * b;
            // Clamp saturation so vivid neon wallpapers stay tasteful Apple Liquid Glass.
            r = luma + (r - luma) * 0.55f;
            g = luma + (g - luma) * 0.55f;
            b = luma + (b - luma) * 0.55f;
            result = {std::clamp(r, 0.0f, 1.0f), std::clamp(g, 0.0f, 1.0f), std::clamp(b, 0.0f, 1.0f), 1.0f};
        }
    }

    SafeRelease(conv);
    SafeRelease(scaler);
    SafeRelease(frame);
    SafeRelease(decoder);
    SafeRelease(wic);
    return result;
}

struct ThemeEngine {
    bool systemDark = true;
    ColorRgba systemAccent{};
    ColorRgba wallpaperTint{};
    ThemePalette palette{};

    void Refresh(bool resampleWallpaper) {
        systemDark = ReadSystemDarkMode();
        systemAccent = g_cfg.useSystemAccent ? ReadWindowsAccentColor() : ColorRgba{0, 0, 0, 0};
        if (resampleWallpaper && g_cfg.adaptiveWallpaperTint) {
            wallpaperTint = SampleWallpaperAverageTint();
        } else if (!g_cfg.adaptiveWallpaperTint) {
            wallpaperTint = {0, 0, 0, 0};
        }
        palette = ResolvePalette(g_cfg.themeMode, systemDark, g_cfg.adaptiveWallpaperTint, wallpaperTint, systemAccent);

        if (g_ipc.state) {
            g_ipc.state->isDark = palette.isDark ? 1 : 0;
            g_ipc.state->isOled = palette.isOled ? 1 : 0;
            g_ipc.state->accentArgb = palette.accent.ToAarrggbb();
            g_ipc.state->glassArgb = palette.surfaceElevated.ToAarrggbb();
            g_ipc.state->borderArgb = palette.borderInner.ToAarrggbb();
            g_ipc.state->menuBarHeightDip = g_cfg.menuBarHeight;
            g_ipc.state->notificationsEnabled = g_cfg.notificationsEnabled ? 1 : 0;
            g_ipc.state->notificationsRightMargin = g_cfg.notificationsRightMargin;
            g_ipc.state->notificationsTopGap = g_cfg.notificationsTopGap;
            g_ipc.state->notificationsRestyle = g_cfg.notificationsRestyle ? 1 : 0;
            g_ipc.state->osdEnabled = g_cfg.osdEnabled ? 1 : 0;
            g_ipc.state->spotlightOverrideStart = g_cfg.launchpadOverrideStart ? 1 : 0;
            g_ipc.state->dockEnabled = g_cfg.dockEnabled ? 1 : 0;
        }
    }

    void ApplyWindowBackdrop(HWND hwnd, bool rounded = true, bool elevated = true) const {
        if (!hwnd) return;
        BOOL dark = palette.isDark ? TRUE : FALSE;
        DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
        if (rounded) {
            DWORD corner = DWMWCP_ROUND;
            DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
        }
        // Extend glass across entire client area so D2D PREMULTIPLIED alpha renders with true translucency.
        MARGINS margins{-1, -1, -1, -1};
        DwmExtendFrameIntoClientArea(hwnd, &margins);

        if (g_sys.pSetWindowCompositionAttribute) {
            ColorRgba base = elevated ? palette.surfaceElevated : palette.surfaceBase;
            // Keep Acrylic gradient alpha balanced so blur remains clearly visible behind D2D overlay cards.
            base.a = palette.isOled ? 0.88f : 0.45f;
            ACCENT_POLICY ap{};
            ap.AccentState = palette.isOled ? ACCENT_ENABLE_BLURBEHIND : ACCENT_ENABLE_ACRYLICBLURBEHIND;
            ap.AccentFlags = 2;
            ap.GradientColor = base.ToAabbggrr();
            WINDOWCOMPOSITIONATTRIBDATA data{WCA_ACCENT_POLICY, &ap, sizeof(ap)};
            g_sys.pSetWindowCompositionAttribute(hwnd, &data);
        } else {
            DWORD backdrop = DWMSBT_TRANSIENTWINDOW;
            DwmSetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop, sizeof(backdrop));
        }
    }
};

inline ThemeEngine g_theme;

inline D2D1_COLOR_F ToD2d(const ColorRgba& c, float alphaMul = 1.0f) {
    return D2D1::ColorF(c.r, c.g, c.b, c.a * alphaMul);
}

inline void DrawLiquidGlassCard(ID2D1RenderTarget* rt,
                                ID2D1SolidColorBrush* brush,
                                D2D1_RECT_F rect,
                                float radius,
                                const ThemePalette& pal,
                                bool elevated = true,
                                float alpha = 1.0f) {
    D2D1_ROUNDED_RECT rr{rect, radius, radius};
    brush->SetColor(ToD2d(elevated ? pal.surfaceElevated : pal.surfaceBase, alpha));
    rt->FillRoundedRectangle(rr, brush);

    // Subtle 1px specular top/inner rim + crisp outer hairline
    D2D1_ROUNDED_RECT innerRr{
        D2D1::RectF(rect.left + 1.0f, rect.top + 1.0f, rect.right - 1.0f, rect.bottom - 1.0f),
        std::max(0.0f, radius - 1.0f),
        std::max(0.0f, radius - 1.0f),
    };
    brush->SetColor(ToD2d(pal.borderInner, alpha));
    rt->DrawRoundedRectangle(innerRr, brush, 1.0f);

    brush->SetColor(ToD2d(pal.borderOuter, alpha));
    rt->DrawRoundedRectangle(rr, brush, 1.0f);
}

}  // namespace MacMaster

// ============================================================================
// 6. WINDOWS SYSTEM CONTROLLERS (Audio, Brightness, Radios, Toggles, SMTC)
// ============================================================================

namespace MacMaster {

constexpr UINT WM_APP_AUDIO_CHANGED = WM_APP + 101;
[[maybe_unused]] constexpr UINT WM_APP_BRIGHTNESS_CHANGED = WM_APP + 102;
constexpr UINT WM_APP_CAPS_CHANGED = WM_APP + 103;
[[maybe_unused]] constexpr UINT WM_APP_MEDIA_CHANGED = WM_APP + 104;
constexpr UINT WM_APP_STATUS_CHANGED = WM_APP + 105;
constexpr UINT WM_APP_ACTIVE_APP_CHANGED = WM_APP + 106;
[[maybe_unused]] constexpr UINT WM_APP_TRAY_UPDATED = WM_APP + 107;
constexpr UINT WM_APP_REBIND_AUDIO = WM_APP + 108;
constexpr UINT WM_APP_ISLAND_EVENT = WM_APP + 109;
[[maybe_unused]] constexpr UINT WM_APP_OPEN_SETTINGS = WM_APP + 110;
[[maybe_unused]] constexpr UINT WM_APP_MENU_ACTION = WM_APP + 111;

struct AudioOutputDevice {
    std::wstring id;
    std::wstring name;
    bool isDefault = false;
};

struct MixerSession {
    DWORD pid = 0;
    std::wstring exeName;
    std::wstring displayName;
    float volume = 1.0f;
    bool muted = false;
};

struct WifiNetwork {
    std::wstring ssid;
    std::wstring profile;
    int signalQuality = 0;
    bool connected = false;
    bool secured = false;
};

struct BtDeviceInfo {
    std::wstring name;
    bool connected = false;
    bool remembered = false;
};

struct SystemStatusSnapshot {
    int volume = 50;
    bool muted = false;
    int brightness = -1;
    bool darkMode = true;
    bool nightLight = false;
    bool dnd = false;
    bool energySaver = false;

    int wifiState = -1;  // -1 unavailable, 0 off, 1 on
    std::wstring wifiSsid;
    int wifiSignal = 0;

    int btState = -1;    // -1 unavailable, 0 off, 1 on
    int btConnectedCount = 0;

    bool hasBattery = false;
    int batteryPercent = 100;
    bool batteryCharging = false;
    bool acOnline = true;

    std::vector<AudioOutputDevice> audioOutputs;
    std::vector<MixerSession> mixerSessions;
    std::vector<WifiNetwork> wifiList;
    std::vector<BtDeviceInfo> btDevices;

    bool mediaPlaying = false;
    bool mediaHasSession = false;
    std::wstring mediaTitle;
    std::wstring mediaArtist;
    std::wstring mediaApp;
    double mediaPosSec = 0.0;
    double mediaDurSec = 0.0;
    std::vector<uint8_t> mediaArtBytes;
    uint32_t mediaArtSerial = 0;
};

inline SRWLOCK g_statusLock = SRWLOCK_INIT;
inline SystemStatusSnapshot g_status;
inline HWND g_toolUiMainWnd = nullptr;
inline HWND g_osdWnd = nullptr;

// ---- System Toggles (Dark Mode, Night Light, DND, Energy Saver) ----

inline void SetSystemDarkMode(bool dark) {
    HKEY k = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                      0, KEY_SET_VALUE, &k) == ERROR_SUCCESS) {
        DWORD v = dark ? 0 : 1;
        RegSetValueExW(k, L"AppsUseLightTheme", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&v), sizeof(v));
        RegSetValueExW(k, L"SystemUsesLightTheme", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&v), sizeof(v));
        RegCloseKey(k);
        DWORD_PTR res = 0;
        SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0, reinterpret_cast<LPARAM>(L"ImmersiveColorSet"),
                            SMTO_ABORTIFHUNG, 200, &res);
    }
}

inline constexpr wchar_t kNightLightRegKey[] =
    L"Software\\Microsoft\\Windows\\CurrentVersion\\CloudStore\\Store\\DefaultAccount\\Current\\"
    L"default$windows.data.bluelightreduction.bluelightreductionstate\\"
    L"windows.data.bluelightreduction.bluelightreductionstate";

inline bool ReadNightLightBlob(std::vector<BYTE>& out) {
    DWORD sz = 0;
    if (RegGetValueW(HKEY_CURRENT_USER, kNightLightRegKey, L"Data", RRF_RT_REG_BINARY, nullptr, nullptr, &sz) != ERROR_SUCCESS ||
        sz < 24 || sz > 256) {
        return false;
    }
    out.resize(sz);
    return RegGetValueW(HKEY_CURRENT_USER, kNightLightRegKey, L"Data", RRF_RT_REG_BINARY, nullptr, out.data(), &sz) == ERROR_SUCCESS;
}

inline bool ReadNightLightEnabled() {
    std::vector<BYTE> d;
    if (!ReadNightLightBlob(d)) return false;
    return d[18] == 0x15;
}

inline bool SetNightLightEnabled(bool on) {
    std::vector<BYTE> d;
    if (!ReadNightLightBlob(d)) return false;
    if (d[18] != 0x15 && d[18] != 0x13) return false;
    bool cur = (d[18] == 0x15);
    if (cur == on) return true;
    if (on) {
        if (d[22] == 0x10 && d[23] == 0x00) return false;
        d.insert(d.begin() + 22, {0x10, 0x00});
        d[18] = 0x15;
    } else {
        if (d[22] != 0x10 || d[23] != 0x00) return false;
        d.erase(d.begin() + 22, d.begin() + 24);
        d[18] = 0x13;
    }
    for (int i = 10; i < 15; i++) {
        if (d[i] != 0xFF) {
            d[i]++;
            break;
        }
    }
    HKEY k = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kNightLightRegKey, 0, KEY_SET_VALUE, &k) != ERROR_SUCCESS) return false;
    bool ok = RegSetValueExW(k, L"Data", 0, REG_BINARY, d.data(), static_cast<DWORD>(d.size())) == ERROR_SUCCESS;
    RegCloseKey(k);
    return ok;
}

inline constexpr ULONGLONG kWnfQuietHours = 0x0D83063EA3BF1C75ULL;
inline constexpr ULONGLONG kWnfEnergySaver = 0x41C6013DA3BC3075ULL;

inline bool ReadDndEnabled() {
    if (!g_sys.pNtQueryWnf) return false;
    ULONG stamp = 0;
    DWORD v = 0;
    ULONG sz = sizeof(v);
    if (g_sys.pNtQueryWnf(&kWnfQuietHours, nullptr, nullptr, &stamp, &v, &sz) < 0) return false;
    return v != 0;
}

inline bool SetDndEnabled(bool on) {
    if (!g_sys.pNtUpdateWnf) return false;
    DWORD v = on ? 1 : 0;
    return g_sys.pNtUpdateWnf(&kWnfQuietHours, &v, sizeof(v), nullptr, nullptr, 0, 0) >= 0;
}

inline bool ReadEnergySaverEnabled() {
    DWORD v = 0;
    DWORD sz = sizeof(v);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Power", L"EnergySaverState",
                     RRF_RT_REG_DWORD, nullptr, &v, &sz) == ERROR_SUCCESS) {
        return v == 1;
    }
    SYSTEM_POWER_STATUS ps{};
    if (GetSystemPowerStatus(&ps)) {
        return (ps.SystemStatusFlag & 1) != 0;
    }
    return false;
}

inline bool SetEnergySaverEnabled(bool on) {
    if (!g_sys.pRtlPublishWnf) return false;
    DWORD v = on ? 1 : 2;
    return g_sys.pRtlPublishWnf(kWnfEnergySaver, nullptr, &v, sizeof(v), nullptr) >= 0;
}

// ---- Core Audio Manager (Master, Callbacks, Device Switcher, Per-App Mixer) ----

class CoreAudioController final : public IAudioEndpointVolumeCallback, public IMMNotificationClient {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_ref); }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG r = InterlockedDecrement(&m_ref);
        if (r == 0) delete this;
        return r;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == IID_IUnknown || riid == kIidAudioEndpointVolumeCallback) {
            *ppv = static_cast<IAudioEndpointVolumeCallback*>(this);
            AddRef();
            return S_OK;
        }
        if (riid == kIidMmNotificationClient) {
            *ppv = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA pNotify) override {
        if (!pNotify || g_unloading.load(std::memory_order_relaxed)) return S_OK;
        int pct = static_cast<int>(std::lround(std::clamp(pNotify->fMasterVolume, 0.0f, 1.0f) * 100.0f));
        bool muted = (pNotify->bMuted != FALSE);
        {
            AcquireSRWLockExclusive(&g_statusLock);
            g_status.volume = pct;
            g_status.muted = muted;
            ReleaseSRWLockExclusive(&g_statusLock);
        }
        if (g_toolUiMainWnd && IsWindow(g_toolUiMainWnd)) {
            PostMessageW(g_toolUiMainWnd, WM_APP_AUDIO_CHANGED, static_cast<WPARAM>(pct), muted ? 1 : 0);
        }
        if (g_osdWnd && IsWindow(g_osdWnd)) {
            PostMessageW(g_osdWnd, WM_APP_AUDIO_CHANGED, static_cast<WPARAM>(pct), muted ? 1 : 0);
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (flow == eRender && role == eConsole && !g_unloading.load(std::memory_order_relaxed)) {
            if (g_toolUiMainWnd && IsWindow(g_toolUiMainWnd)) {
                PostMessageW(g_toolUiMainWnd, WM_APP_REBIND_AUDIO, 0, 0);
            }
        }
        return S_OK;
    }

    bool Init() {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (FAILED(CoCreateInstance(kClsidMmDeviceEnum, nullptr, CLSCTX_ALL, kIidMmDeviceEnum,
                                    reinterpret_cast<void**>(&m_enum))) || !m_enum) {
            return false;
        }
        m_enum->RegisterEndpointNotificationCallback(this);
        BindEndpointLocked();
        return true;
    }

    void RebindEndpoint() {
        std::lock_guard<std::mutex> lock(m_mutex);
        UnbindEndpointLocked();
        BindEndpointLocked();
    }

    void Shutdown() {
        std::lock_guard<std::mutex> lock(m_mutex);
        UnbindEndpointLocked();
        if (m_enum) {
            m_enum->UnregisterEndpointNotificationCallback(this);
            SafeRelease(m_enum);
        }
    }

    void SetMasterVolume(int percent) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_vol) return;
        float scalar = std::clamp(percent, 0, 100) / 100.0f;
        m_vol->SetMasterVolumeLevelScalar(scalar, nullptr);
        if (percent > 0) m_vol->SetMute(FALSE, nullptr);
    }

    void ToggleMute() {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_vol) return;
        BOOL muted = FALSE;
        if (SUCCEEDED(m_vol->GetMute(&muted))) {
            m_vol->SetMute(!muted, nullptr);
        }
    }

    std::vector<AudioOutputDevice> EnumerateOutputs() {
        std::vector<AudioOutputDevice> out;
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_enum) return out;
        std::wstring defId;
        IMMDevice* defDev = nullptr;
        if (SUCCEEDED(m_enum->GetDefaultAudioEndpoint(eRender, eConsole, &defDev)) && defDev) {
            LPWSTR id = nullptr;
            if (SUCCEEDED(defDev->GetId(&id)) && id) {
                defId = id;
                CoTaskMemFree(id);
            }
            defDev->Release();
        }
        IMMDeviceCollection* col = nullptr;
        if (SUCCEEDED(m_enum->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &col)) && col) {
            UINT n = 0;
            col->GetCount(&n);
            for (UINT i = 0; i < n && i < 16; i++) {
                IMMDevice* dev = nullptr;
                if (FAILED(col->Item(i, &dev)) || !dev) continue;
                AudioOutputDevice item;
                LPWSTR id = nullptr;
                if (SUCCEEDED(dev->GetId(&id)) && id) {
                    item.id = id;
                    CoTaskMemFree(id);
                }
                IPropertyStore* ps = nullptr;
                if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, &ps)) && ps) {
                    PROPVARIANT pv;
                    PropVariantInit(&pv);
                    if (SUCCEEDED(ps->GetValue(kPkeyDeviceFriendlyName, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) {
                        item.name = pv.pwszVal;
                    }
                    PropVariantClear(&pv);
                    ps->Release();
                }
                dev->Release();
                if (item.name.empty()) item.name = L"Audio Output";
                item.isDefault = (item.id == defId);
                out.push_back(std::move(item));
            }
            col->Release();
        }
        return out;
    }

    static void SetDefaultOutputDevice(const std::wstring& deviceId) {
        IPolicyConfigLite* pc = nullptr;
        if (SUCCEEDED(CoCreateInstance(kClsidPolicyConfig, nullptr, CLSCTX_ALL, kIidPolicyConfig,
                                       reinterpret_cast<void**>(&pc))) && pc) {
            pc->SetDefaultEndpoint(deviceId.c_str(), eConsole);
            pc->SetDefaultEndpoint(deviceId.c_str(), eMultimedia);
            pc->SetDefaultEndpoint(deviceId.c_str(), eCommunications);
            pc->Release();
        }
    }

    std::vector<MixerSession> EnumerateSessions() {
        std::vector<MixerSession> out;
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_enum) return out;
        IMMDevice* dev = nullptr;
        if (FAILED(m_enum->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) || !dev) return out;

        IAudioSessionManager2* mgr = nullptr;
        IAudioSessionEnumerator* en = nullptr;
        if (SUCCEEDED(dev->Activate(kIidAudioSessionManager2, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&mgr))) && mgr &&
            SUCCEEDED(mgr->GetSessionEnumerator(&en)) && en) {
            int count = 0;
            en->GetCount(&count);
            std::unordered_set<std::wstring> seen;
            for (int i = 0; i < count && out.size() < 12; i++) {
                IAudioSessionControl* ctl = nullptr;
                IAudioSessionControl2* ctl2 = nullptr;
                ISimpleAudioVolume* sv = nullptr;
                if (SUCCEEDED(en->GetSession(i, &ctl)) && ctl &&
                    SUCCEEDED(ctl->QueryInterface(kIidAudioSessionControl2, reinterpret_cast<void**>(&ctl2))) && ctl2 &&
                    SUCCEEDED(ctl->QueryInterface(kIidSimpleAudioVolume, reinterpret_cast<void**>(&sv))) && sv) {
                    DWORD pid = 0;
                    if (SUCCEEDED(ctl2->GetProcessId(&pid)) && pid != 0 && pid != GetCurrentProcessId()) {
                        std::wstring exe = GetProcessBaseName(pid);
                        if (!exe.empty()) {
                            std::wstring key = ToLower(exe);
                            if (seen.insert(key).second) {
                                MixerSession s;
                                s.pid = pid;
                                s.exeName = exe;
                                s.displayName = exe;
                                if (s.displayName.size() > 4 &&
                                    _wcsicmp(s.displayName.c_str() + s.displayName.size() - 4, L".exe") == 0) {
                                    s.displayName.resize(s.displayName.size() - 4);
                                }
                                sv->GetMasterVolume(&s.volume);
                                BOOL m = FALSE;
                                sv->GetMute(&m);
                                s.muted = (m != FALSE);
                                out.push_back(std::move(s));
                            }
                        }
                    }
                }
                SafeRelease(sv);
                SafeRelease(ctl2);
                SafeRelease(ctl);
            }
        }
        SafeRelease(en);
        SafeRelease(mgr);
        SafeRelease(dev);
        return out;
    }

    void SetSessionVolume(const std::wstring& exeName, float volume, bool toggleMute) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_enum || exeName.empty()) return;
        IMMDevice* dev = nullptr;
        if (FAILED(m_enum->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) || !dev) return;

        IAudioSessionManager2* mgr = nullptr;
        IAudioSessionEnumerator* en = nullptr;
        if (SUCCEEDED(dev->Activate(kIidAudioSessionManager2, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&mgr))) && mgr &&
            SUCCEEDED(mgr->GetSessionEnumerator(&en)) && en) {
            int count = 0;
            en->GetCount(&count);
            for (int i = 0; i < count; i++) {
                IAudioSessionControl* ctl = nullptr;
                IAudioSessionControl2* ctl2 = nullptr;
                ISimpleAudioVolume* sv = nullptr;
                if (SUCCEEDED(en->GetSession(i, &ctl)) && ctl &&
                    SUCCEEDED(ctl->QueryInterface(kIidAudioSessionControl2, reinterpret_cast<void**>(&ctl2))) && ctl2 &&
                    SUCCEEDED(ctl->QueryInterface(kIidSimpleAudioVolume, reinterpret_cast<void**>(&sv))) && sv) {
                    DWORD pid = 0;
                    if (SUCCEEDED(ctl2->GetProcessId(&pid)) && pid) {
                        std::wstring exe = GetProcessBaseName(pid);
                        if (_wcsicmp(exe.c_str(), exeName.c_str()) == 0) {
                            if (toggleMute) {
                                BOOL m = FALSE;
                                sv->GetMute(&m);
                                sv->SetMute(!m, nullptr);
                            } else {
                                float v = std::clamp(volume, 0.0f, 1.0f);
                                sv->SetMasterVolume(v, nullptr);
                                if (v > 0.0f) sv->SetMute(FALSE, nullptr);
                            }
                        }
                    }
                }
                SafeRelease(sv);
                SafeRelease(ctl2);
                SafeRelease(ctl);
            }
        }
        SafeRelease(en);
        SafeRelease(mgr);
        SafeRelease(dev);
    }

private:
    void BindEndpointLocked() {
        if (!m_enum) return;
        IMMDevice* dev = nullptr;
        if (SUCCEEDED(m_enum->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) && dev) {
            if (SUCCEEDED(dev->Activate(kIidAudioEndpointVolume, CLSCTX_ALL, nullptr,
                                        reinterpret_cast<void**>(&m_vol))) && m_vol) {
                m_vol->RegisterControlChangeNotify(this);
                float scalar = 0.5f;
                BOOL muted = FALSE;
                m_vol->GetMasterVolumeLevelScalar(&scalar);
                m_vol->GetMute(&muted);
                int pct = static_cast<int>(std::lround(std::clamp(scalar, 0.0f, 1.0f) * 100.0f));
                AcquireSRWLockExclusive(&g_statusLock);
                g_status.volume = pct;
                g_status.muted = (muted != FALSE);
                ReleaseSRWLockExclusive(&g_statusLock);
            }
            dev->Release();
        }
    }

    void UnbindEndpointLocked() {
        if (m_vol) {
            m_vol->UnregisterControlChangeNotify(this);
            SafeRelease(m_vol);
        }
    }

    LONG m_ref = 1;
    std::mutex m_mutex;
    IMMDeviceEnumerator* m_enum = nullptr;
    IAudioEndpointVolume* m_vol = nullptr;
};

inline CoreAudioController* g_audioCtrl = nullptr;

// ---- Display Brightness Controller (WMI + DDC/CI fallback) ----

class BrightnessController {
public:
    ~BrightnessController() { SafeRelease(m_wmi); }

    int ReadOrSet(int setPercent) {
        if (m_mode == 0) {
            m_wmi = ConnectWmi();
            if (m_wmi && WmiRead() >= 0) m_mode = 1;
            else if (DdcReadOrSet(-1) >= 0) m_mode = 2;
            else m_mode = 3;
        }
        if (m_mode == 1) {
            if (setPercent >= 0) {
                WmiSet(setPercent);
                return setPercent;
            }
            return WmiRead();
        }
        if (m_mode == 2) {
            return DdcReadOrSet(setPercent);
        }
        return -1;
    }

private:
    static IWbemServices* ConnectWmi() {
        IWbemLocator* loc = nullptr;
        if (FAILED(CoCreateInstance(kClsidWbemLocator, nullptr, CLSCTX_INPROC_SERVER, kIidWbemLocator,
                                    reinterpret_cast<void**>(&loc))) || !loc) {
            return nullptr;
        }
        IWbemServices* svc = nullptr;
        BSTR ns = SysAllocString(L"ROOT\\WMI");
        HRESULT hr = loc->ConnectServer(ns, nullptr, nullptr, nullptr, 0, nullptr, nullptr, &svc);
        SysFreeString(ns);
        loc->Release();
        if (FAILED(hr) || !svc) return nullptr;
        CoSetProxyBlanket(svc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, nullptr, RPC_C_AUTHN_LEVEL_CALL,
                          RPC_C_IMP_LEVEL_IMPERSONATE, nullptr, EOAC_NONE);
        return svc;
    }

    static IWbemClassObject* WmiFirst(IWbemServices* svc, PCWSTR query) {
        if (!svc) return nullptr;
        IEnumWbemClassObject* en = nullptr;
        BSTR lang = SysAllocString(L"WQL");
        BSTR q = SysAllocString(query);
        HRESULT hr = svc->ExecQuery(lang, q, WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, nullptr, &en);
        SysFreeString(lang);
        SysFreeString(q);
        if (FAILED(hr) || !en) return nullptr;
        IWbemClassObject* obj = nullptr;
        ULONG n = 0;
        if (en->Next(1500, 1, &obj, &n) != S_OK || n == 0) obj = nullptr;
        en->Release();
        return obj;
    }

    int WmiRead() {
        IWbemClassObject* o = WmiFirst(m_wmi, L"SELECT CurrentBrightness FROM WmiMonitorBrightness WHERE Active=TRUE");
        if (!o) return -1;
        int val = -1;
        VARIANT v;
        VariantInit(&v);
        if (SUCCEEDED(o->Get(L"CurrentBrightness", 0, &v, nullptr, nullptr))) {
            if (v.vt == VT_UI1) val = v.bVal;
            else if (v.vt == VT_I4) val = v.lVal;
        }
        VariantClear(&v);
        o->Release();
        return val;
    }

    bool WmiSet(int value) {
        IWbemClassObject* inst = WmiFirst(m_wmi, L"SELECT * FROM WmiMonitorBrightnessMethods WHERE Active=TRUE");
        if (!inst) return false;
        bool ok = false;
        VARIANT path;
        VariantInit(&path);
        if (SUCCEEDED(inst->Get(L"__PATH", 0, &path, nullptr, nullptr)) && path.vt == VT_BSTR) {
            BSTR clsName = SysAllocString(L"WmiMonitorBrightnessMethods");
            BSTR method = SysAllocString(L"WmiSetBrightness");
            IWbemClassObject* cls = nullptr;
            IWbemClassObject* inDef = nullptr;
            IWbemClassObject* inInst = nullptr;
            if (SUCCEEDED(m_wmi->GetObject(clsName, 0, nullptr, &cls, nullptr)) && cls &&
                SUCCEEDED(cls->GetMethod(L"WmiSetBrightness", 0, &inDef, nullptr)) && inDef &&
                SUCCEEDED(inDef->SpawnInstance(0, &inInst)) && inInst) {
                VARIANT vtTime, vtBri;
                VariantInit(&vtTime);
                VariantInit(&vtBri);
                vtTime.vt = VT_I4;
                vtTime.lVal = 0;
                vtBri.vt = VT_UI1;
                vtBri.bVal = static_cast<BYTE>(std::clamp(value, 0, 100));
                inInst->Put(L"Timeout", 0, &vtTime, 0);
                inInst->Put(L"Brightness", 0, &vtBri, 0);
                ok = SUCCEEDED(m_wmi->ExecMethod(path.bstrVal, method, 0, nullptr, inInst, nullptr, nullptr));
            }
            SafeRelease(inInst);
            SafeRelease(inDef);
            SafeRelease(cls);
            SysFreeString(clsName);
            SysFreeString(method);
        }
        VariantClear(&path);
        inst->Release();
        return ok;
    }

    int DdcReadOrSet(int setPercent) {
        if (!g_sys.pGetNumPhysMon || !g_sys.pGetPhysMon || !g_sys.pGetMonBright ||
            !g_sys.pSetMonBright || !g_sys.pDestroyPhysMon) {
            return -1;
        }
        HMONITOR mon = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
        DWORD count = 0;
        if (!mon || !g_sys.pGetNumPhysMon(mon, &count) || count == 0) return -1;
        std::vector<PHYSICAL_MONITOR> pm(count);
        if (!g_sys.pGetPhysMon(mon, count, pm.data())) return -1;
        int res = -1;
        for (auto& p : pm) {
            DWORD mn = 0, cur = 0, mx = 0;
            bool read = g_sys.pGetMonBright(p.hPhysicalMonitor, &mn, &cur, &mx) && mx > mn;
            if (read) {
                m_ddcMin = mn;
                m_ddcMax = mx;
            } else if (setPercent >= 0 && m_ddcMax > m_ddcMin) {
                mn = m_ddcMin;
                mx = m_ddcMax;
                read = true;
            }
            if (read) {
                if (setPercent >= 0) {
                    DWORD target = mn + (mx - mn) * static_cast<DWORD>(std::clamp(setPercent, 0, 100)) / 100;
                    g_sys.pSetMonBright(p.hPhysicalMonitor, target);
                    res = std::clamp(setPercent, 0, 100);
                } else {
                    res = static_cast<int>((cur - mn) * 100 / (mx - mn));
                }
                break;
            }
        }
        g_sys.pDestroyPhysMon(count, pm.data());
        return res;
    }

    IWbemServices* m_wmi = nullptr;
    int m_mode = 0;
    DWORD m_ddcMin = 0;
    DWORD m_ddcMax = 0;
};

// ---- Wi-Fi & Bluetooth Radios Controller ----

template <typename Op>
inline auto WinrtAwaitBounded(Op const& op, DWORD timeoutMs = 2500) {
    if (op.wait_for(std::chrono::milliseconds(timeoutMs)) == winrt::Windows::Foundation::AsyncStatus::Started) {
        op.Cancel();
        for (int i = 0; i < 100 && op.Status() == winrt::Windows::Foundation::AsyncStatus::Started; i++) {
            Sleep(15);
        }
        throw winrt::hresult_canceled();
    }
    return op.GetResults();
}

inline void RefreshOrSetRadios(int wantWifi, int wantBt, bool enumerateDetails) {
    int wifi = -1, bt = -1;
    try {
        using namespace winrt::Windows::Devices::Radios;
        static bool s_radioAccess = false;
        if (!s_radioAccess) {
            s_radioAccess = (WinrtAwaitBounded(Radio::RequestAccessAsync()) == RadioAccessStatus::Allowed);
        }
        for (auto const& r : WinrtAwaitBounded(Radio::GetRadiosAsync())) {
            if (r.Kind() == RadioKind::WiFi) {
                if (wantWifi >= 0) {
                    WinrtAwaitBounded(r.SetStateAsync(wantWifi ? RadioState::On : RadioState::Off));
                }
                wifi = (r.State() == RadioState::On) ? 1 : 0;
            } else if (r.Kind() == RadioKind::Bluetooth) {
                if (wantBt >= 0) {
                    WinrtAwaitBounded(r.SetStateAsync(wantBt ? RadioState::On : RadioState::Off));
                }
                bt = (r.State() == RadioState::On) ? 1 : 0;
            }
        }
    } catch (...) {
    }

    std::wstring ssid;
    int sig = 0;
    std::vector<WifiNetwork> networks;
    if (g_sys.pWlanOpenHandle && g_sys.pWlanEnumInterfaces && g_sys.pWlanQueryInterface &&
        g_sys.pWlanFreeMemory && g_sys.pWlanCloseHandle) {
        HANDLE hWlan = nullptr;
        DWORD ver = 0;
        if (g_sys.pWlanOpenHandle(2, nullptr, &ver, &hWlan) == ERROR_SUCCESS && hWlan) {
            PWLAN_INTERFACE_INFO_LIST list = nullptr;
            if (g_sys.pWlanEnumInterfaces(hWlan, nullptr, &list) == ERROR_SUCCESS && list && list->dwNumberOfItems > 0) {
                GUID guid = list->InterfaceInfo[0].InterfaceGuid;
                if (wifi < 0) {
                    PWLAN_RADIO_STATE rs = nullptr;
                    DWORD sz = 0;
                    WLAN_OPCODE_VALUE_TYPE opType{};
                    if (g_sys.pWlanQueryInterface(hWlan, &guid, wlan_intf_opcode_radio_state, nullptr, &sz,
                                                  reinterpret_cast<PVOID*>(&rs), &opType) == ERROR_SUCCESS && rs) {
                        wifi = 0;
                        for (DWORD i = 0; i < rs->dwNumberOfPhys && i < WLAN_MAX_PHY_INDEX; i++) {
                            if (rs->PhyRadioState[i].dot11SoftwareRadioState == dot11_radio_state_on &&
                                rs->PhyRadioState[i].dot11HardwareRadioState == dot11_radio_state_on) {
                                wifi = 1;
                            }
                            if (wantWifi >= 0 && g_sys.pWlanSetInterface) {
                                WLAN_PHY_RADIO_STATE want{};
                                want.dwPhyIndex = rs->PhyRadioState[i].dwPhyIndex;
                                want.dot11SoftwareRadioState = wantWifi ? dot11_radio_state_on : dot11_radio_state_off;
                                g_sys.pWlanSetInterface(hWlan, &guid, wlan_intf_opcode_radio_state, sizeof(want), &want, nullptr);
                            }
                        }
                        if (wantWifi >= 0) wifi = wantWifi;
                        g_sys.pWlanFreeMemory(rs);
                    }
                }
                PWLAN_CONNECTION_ATTRIBUTES conn = nullptr;
                DWORD connSz = 0;
                WLAN_OPCODE_VALUE_TYPE connType{};
                if (g_sys.pWlanQueryInterface(hWlan, &guid, wlan_intf_opcode_current_connection, nullptr, &connSz,
                                              reinterpret_cast<PVOID*>(&conn), &connType) == ERROR_SUCCESS && conn) {
                    if (conn->isState == wlan_interface_state_connected) {
                        const auto& dot11 = conn->wlanAssociationAttributes.dot11Ssid;
                        int wlen = MultiByteToWideChar(CP_UTF8, 0, reinterpret_cast<const char*>(dot11.ucSSID),
                                                       static_cast<int>(dot11.uSSIDLength), nullptr, 0);
                        if (wlen > 0) {
                            ssid.resize(wlen);
                            MultiByteToWideChar(CP_UTF8, 0, reinterpret_cast<const char*>(dot11.ucSSID),
                                                static_cast<int>(dot11.uSSIDLength), ssid.data(), wlen);
                        }
                        sig = static_cast<int>(conn->wlanAssociationAttributes.wlanSignalQuality);
                    }
                    g_sys.pWlanFreeMemory(conn);
                }

                if (enumerateDetails && wifi == 1 && g_sys.pWlanGetAvailableNetworkList) {
                    PWLAN_AVAILABLE_NETWORK_LIST avail = nullptr;
                    if (g_sys.pWlanGetAvailableNetworkList(hWlan, &guid, 0, nullptr, &avail) == ERROR_SUCCESS && avail) {
                        std::unordered_set<std::wstring> seenSsid;
                        for (DWORD i = 0; i < avail->dwNumberOfItems && networks.size() < 10; i++) {
                            const auto& net = avail->Network[i];
                            if (net.dot11Ssid.uSSIDLength == 0) continue;
                            int wlen = MultiByteToWideChar(CP_UTF8, 0, reinterpret_cast<const char*>(net.dot11Ssid.ucSSID),
                                                           static_cast<int>(net.dot11Ssid.uSSIDLength), nullptr, 0);
                            if (wlen <= 0) continue;
                            std::wstring name(wlen, L'\0');
                            MultiByteToWideChar(CP_UTF8, 0, reinterpret_cast<const char*>(net.dot11Ssid.ucSSID),
                                                static_cast<int>(net.dot11Ssid.uSSIDLength), name.data(), wlen);
                            if (!seenSsid.insert(name).second) continue;
                            WifiNetwork w;
                            w.ssid = std::move(name);
                            w.profile = net.strProfileName;
                            w.signalQuality = static_cast<int>(net.wlanSignalQuality);
                            w.connected = (net.dwFlags & WLAN_AVAILABLE_NETWORK_CONNECTED) != 0;
                            w.secured = (net.bSecurityEnabled != FALSE);
                            networks.push_back(std::move(w));
                        }
                        g_sys.pWlanFreeMemory(avail);
                    }
                }
            }
            if (list) g_sys.pWlanFreeMemory(list);
            g_sys.pWlanCloseHandle(hWlan, nullptr);
        }
    }

    int btConnected = 0;
    std::vector<BtDeviceInfo> btDevices;
    if (enumerateDetails && bt == 1 && g_sys.pBtFindFirst && g_sys.pBtFindNext && g_sys.pBtFindClose) {
        BLUETOOTH_DEVICE_SEARCH_PARAMS sp{};
        sp.dwSize = sizeof(sp);
        sp.fReturnAuthenticated = TRUE;
        sp.fReturnRemembered = TRUE;
        sp.fReturnConnected = TRUE;
        sp.fReturnUnknown = FALSE;
        sp.cTimeoutMultiplier = 1;
        BLUETOOTH_DEVICE_INFO di{};
        di.dwSize = sizeof(di);
        HBLUETOOTH_DEVICE_FIND find = g_sys.pBtFindFirst(&sp, &di);
        if (find) {
            int guard = 0;
            do {
                if (di.szName[0]) {
                    BtDeviceInfo b;
                    b.name = di.szName;
                    b.connected = (di.fConnected != FALSE);
                    b.remembered = (di.fRemembered != FALSE);
                    if (b.connected) btConnected++;
                    btDevices.push_back(std::move(b));
                }
            } while (++guard < 24 && btDevices.size() < 12 && g_sys.pBtFindNext(find, &di));
            g_sys.pBtFindClose(find);
        }
    }

    AcquireSRWLockExclusive(&g_statusLock);
    g_status.wifiState = wifi;
    g_status.wifiSsid = std::move(ssid);
    g_status.wifiSignal = sig;
    g_status.btState = bt;
    if (enumerateDetails) {
        g_status.btConnectedCount = btConnected;
        g_status.wifiList = std::move(networks);
        g_status.btDevices = std::move(btDevices);
    }
    ReleaseSRWLockExclusive(&g_statusLock);
}

inline void ConnectWifiProfile(const std::wstring& profile) {
    if (profile.empty() || !g_sys.pWlanOpenHandle || !g_sys.pWlanEnumInterfaces || !g_sys.pWlanConnect ||
        !g_sys.pWlanFreeMemory || !g_sys.pWlanCloseHandle) {
        ShellExecuteW(nullptr, L"open", L"ms-availablenetworks:", nullptr, nullptr, SW_SHOWNORMAL);
        return;
    }
    HANDLE hWlan = nullptr;
    DWORD ver = 0;
    if (g_sys.pWlanOpenHandle(2, nullptr, &ver, &hWlan) == ERROR_SUCCESS && hWlan) {
        PWLAN_INTERFACE_INFO_LIST list = nullptr;
        if (g_sys.pWlanEnumInterfaces(hWlan, nullptr, &list) == ERROR_SUCCESS && list && list->dwNumberOfItems > 0) {
            GUID guid = list->InterfaceInfo[0].InterfaceGuid;
            WLAN_CONNECTION_PARAMETERS p{};
            p.wlanConnectionMode = wlan_connection_mode_profile;
            p.strProfile = profile.c_str();
            p.dot11BssType = dot11_BSS_type_any;
            g_sys.pWlanConnect(hWlan, &guid, &p, nullptr);
        }
        if (list) g_sys.pWlanFreeMemory(list);
        g_sys.pWlanCloseHandle(hWlan, nullptr);
    }
}

// ---- Dynamic Island Activity & SMTC Media Worker ----

enum class IslandAlertKind {
    None = 0,
    Media,
    Download,
    Clipboard,
    Battery,
    Timer,
};

struct DynamicIslandState {
    IslandAlertKind activeKind = IslandAlertKind::None;
    std::wstring badgeTitle;
    std::wstring badgeSubtitle;
    ULONGLONG alertExpiresAt = 0;

    bool timerRunning = false;
    bool timerPaused = false;
    int timerTotalSec = 300;
    int timerRemainingSec = 0;
    ULONGLONG timerLastTick = 0;
};

inline SRWLOCK g_islandLock = SRWLOCK_INIT;
inline DynamicIslandState g_island;

inline void TriggerIslandAlert(IslandAlertKind kind, const std::wstring& title, const std::wstring& sub, DWORD durationMs) {
    AcquireSRWLockExclusive(&g_islandLock);
    g_island.activeKind = kind;
    g_island.badgeTitle = title;
    g_island.badgeSubtitle = sub;
    g_island.alertExpiresAt = GetTickCount64() + durationMs;
    ReleaseSRWLockExclusive(&g_islandLock);
    if (g_toolUiMainWnd && IsWindow(g_toolUiMainWnd)) {
        PostMessageW(g_toolUiMainWnd, WM_APP_ISLAND_EVENT, 0, 0);
    }
}

// Background Worker Queue for async Brightness, Radios, Mixer, Media
enum WorkerJobs : uint32_t {
    JOB_POLL_STATUS = 1 << 0,
    JOB_SET_BRIGHTNESS = 1 << 1,
    JOB_SET_WIFI = 1 << 2,
    JOB_SET_BT = 1 << 3,
    JOB_ENUM_NET_AUDIO = 1 << 4,
    JOB_MEDIA_REFRESH = 1 << 5,
    JOB_MEDIA_TOGGLE = 1 << 6,
    JOB_MEDIA_NEXT = 1 << 7,
    JOB_MEDIA_PREV = 1 << 8,
};

inline std::atomic<uint32_t> g_workerJobs{0};
inline std::atomic<int> g_wantBrightness{-1};
inline std::atomic<int> g_wantWifi{-1};
inline std::atomic<int> g_wantBt{-1};
inline std::atomic<bool> g_controlCenterOpen{false};
inline HANDLE g_workerStopEvent = nullptr;
inline HANDLE g_workerWakeEvent = nullptr;
inline HANDLE g_workerThread = nullptr;
inline std::atomic<bool> g_mediaCallbacksLive{false};
inline std::atomic<int> g_mediaCallbackBusy{0};

inline void QueueWorkerJob(uint32_t jobs) {
    g_workerJobs.fetch_or(jobs, std::memory_order_relaxed);
    if (g_workerWakeEvent) SetEvent(g_workerWakeEvent);
}

inline void ReadBatteryStatus() {
    SYSTEM_POWER_STATUS ps{};
    if (!GetSystemPowerStatus(&ps)) return;
    bool hasBatt = (ps.BatteryFlag != 128 && ps.BatteryFlag != 255 && ps.BatteryLifePercent <= 100);
    bool charging = ((ps.BatteryFlag & 8) != 0);
    bool ac = (ps.ACLineStatus == 1);

    static int s_lastAc = -1;
    if (hasBatt && s_lastAc != -1 && s_lastAc != (ac ? 1 : 0)) {
        wchar_t msg[64];
        swprintf_s(msg, L"%d%%", static_cast<int>(ps.BatteryLifePercent));
        TriggerIslandAlert(IslandAlertKind::Battery, ac ? L"Charging" : L"On Battery", msg, 3200);
    }
    if (hasBatt) s_lastAc = ac ? 1 : 0;

    AcquireSRWLockExclusive(&g_statusLock);
    g_status.hasBattery = hasBatt;
    g_status.batteryPercent = hasBatt ? static_cast<int>(ps.BatteryLifePercent) : 100;
    g_status.batteryCharging = charging;
    g_status.acOnline = ac;
    ReleaseSRWLockExclusive(&g_statusLock);
}

inline DWORD WINAPI SystemWorkerThreadProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);
    BrightnessController brightCtrl;
    winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager mediaMgr{nullptr};
    winrt::event_token sessionsTok{};
    winrt::event_token currentTok{};
    bool mediaSubscribed = false;

    try {
        mediaMgr = WinrtAwaitBounded(
            winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionManager::RequestAsync(), 2500);
        if (mediaMgr) {
            sessionsTok = mediaMgr.SessionsChanged([](auto&&, auto&&) {
                g_mediaCallbackBusy.fetch_add(1);
                if (g_mediaCallbacksLive.load()) QueueWorkerJob(JOB_MEDIA_REFRESH);
                g_mediaCallbackBusy.fetch_sub(1);
            });
            currentTok = mediaMgr.CurrentSessionChanged([](auto&&, auto&&) {
                g_mediaCallbackBusy.fetch_add(1);
                if (g_mediaCallbacksLive.load()) QueueWorkerJob(JOB_MEDIA_REFRESH);
                g_mediaCallbackBusy.fetch_sub(1);
            });
            g_mediaCallbacksLive = true;
            mediaSubscribed = true;
        }
    } catch (...) {
    }

    // Initial full status snapshot
    g_workerJobs.fetch_or(JOB_POLL_STATUS | JOB_MEDIA_REFRESH | JOB_ENUM_NET_AUDIO);

    HANDLE waits[2] = {g_workerStopEvent, g_workerWakeEvent};
    for (;;) {
        uint32_t jobs = g_workerJobs.exchange(0, std::memory_order_acq_rel);
        if (jobs == 0) {
            DWORD timeoutMs = g_controlCenterOpen.load() ? 1200 : 30000;
            DWORD r = WaitForMultipleObjects(2, waits, FALSE, timeoutMs);
            if (r == WAIT_OBJECT_0) break;
            jobs = g_workerJobs.exchange(0, std::memory_order_acq_rel);
            if (r == WAIT_TIMEOUT) {
                jobs |= JOB_POLL_STATUS;
                if (g_controlCenterOpen.load()) jobs |= JOB_ENUM_NET_AUDIO | JOB_MEDIA_REFRESH;
            }
        }
        if (WaitForSingleObject(g_workerStopEvent, 0) == WAIT_OBJECT_0) break;

        if (jobs & JOB_SET_BRIGHTNESS) {
            int target = g_wantBrightness.exchange(-1);
            if (target >= 0) {
                int cur = brightCtrl.ReadOrSet(target);
                if (cur >= 0) {
                    AcquireSRWLockExclusive(&g_statusLock);
                    g_status.brightness = cur;
                    ReleaseSRWLockExclusive(&g_statusLock);
                }
            }
        }

        if (jobs & (JOB_SET_WIFI | JOB_SET_BT)) {
            int w = (jobs & JOB_SET_WIFI) ? g_wantWifi.exchange(-1) : -1;
            int b = (jobs & JOB_SET_BT) ? g_wantBt.exchange(-1) : -1;
            RefreshOrSetRadios(w, b, g_controlCenterOpen.load());
        } else if (jobs & (JOB_POLL_STATUS | JOB_ENUM_NET_AUDIO)) {
            RefreshOrSetRadios(-1, -1, (jobs & JOB_ENUM_NET_AUDIO) != 0);
        }

        if (jobs & JOB_POLL_STATUS) {
            int bri = brightCtrl.ReadOrSet(-1);
            bool dark = ReadSystemDarkMode();
            bool night = ReadNightLightEnabled();
            bool dnd = ReadDndEnabled();
            bool saver = ReadEnergySaverEnabled();
            ReadBatteryStatus();

            AcquireSRWLockExclusive(&g_statusLock);
            if (bri >= 0) g_status.brightness = bri;
            g_status.darkMode = dark;
            g_status.nightLight = night;
            g_status.dnd = dnd;
            g_status.energySaver = saver;
            ReleaseSRWLockExclusive(&g_statusLock);
        }

        if ((jobs & JOB_ENUM_NET_AUDIO) && g_audioCtrl) {
            auto outs = g_audioCtrl->EnumerateOutputs();
            auto sess = g_audioCtrl->EnumerateSessions();
            AcquireSRWLockExclusive(&g_statusLock);
            g_status.audioOutputs = std::move(outs);
            g_status.mixerSessions = std::move(sess);
            ReleaseSRWLockExclusive(&g_statusLock);
        }

        if (mediaMgr && (jobs & (JOB_MEDIA_REFRESH | JOB_MEDIA_TOGGLE | JOB_MEDIA_NEXT | JOB_MEDIA_PREV))) {
            try {
                auto session = mediaMgr.GetCurrentSession();
                if (session) {
                    if (jobs & JOB_MEDIA_TOGGLE) WinrtAwaitBounded(session.TryTogglePlayPauseAsync(), 1200);
                    if (jobs & JOB_MEDIA_NEXT) WinrtAwaitBounded(session.TrySkipNextAsync(), 1200);
                    if (jobs & JOB_MEDIA_PREV) WinrtAwaitBounded(session.TrySkipPreviousAsync(), 1200);

                    auto props = WinrtAwaitBounded(session.TryGetMediaPropertiesAsync(), 1200);
                    auto pb = session.GetPlaybackInfo();
                    auto tl = session.GetTimelineProperties();

                    std::wstring title(props.Title().c_str());
                    std::wstring artist(props.Artist().c_str());
                    std::wstring appId(session.SourceAppUserModelId().c_str());
                    bool playing = (pb.PlaybackStatus() ==
                        winrt::Windows::Media::Control::GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing);

                    auto toSec = [](winrt::Windows::Foundation::TimeSpan ts) {
                        return std::chrono::duration_cast<std::chrono::milliseconds>(ts).count() / 1000.0;
                    };
                    double st = toSec(tl.StartTime());
                    double en = toSec(tl.EndTime());
                    double ps = toSec(tl.Position());
                    double dur = (en > st + 1.0) ? (en - st) : 0.0;
                    double pos = dur > 0.0 ? std::clamp(ps - st, 0.0, dur) : 0.0;

                    bool needArt = false;
                    {
                        AcquireSRWLockShared(&g_statusLock);
                        needArt = !g_status.mediaHasSession || title != g_status.mediaTitle ||
                                  artist != g_status.mediaArtist || g_status.mediaArtBytes.empty();
                        ReleaseSRWLockShared(&g_statusLock);
                    }
                    std::vector<uint8_t> art;
                    if (needArt) {
                        if (auto thumb = props.Thumbnail()) {
                            auto stream = WinrtAwaitBounded(thumb.OpenReadAsync(), 1500);
                            uint32_t sz = static_cast<uint32_t>(std::min<uint64_t>(stream.Size(), 2 * 1024 * 1024));
                            if (sz > 0) {
                                winrt::Windows::Storage::Streams::DataReader reader(stream);
                                WinrtAwaitBounded(reader.LoadAsync(sz), 1500);
                                art.resize(sz);
                                reader.ReadBytes(art);
                            }
                        }
                    }

                    AcquireSRWLockExclusive(&g_statusLock);
                    bool trackChanged = (title != g_status.mediaTitle || artist != g_status.mediaArtist);
                    g_status.mediaHasSession = true;
                    g_status.mediaPlaying = playing;
                    g_status.mediaTitle = std::move(title);
                    g_status.mediaArtist = std::move(artist);
                    g_status.mediaApp = std::move(appId);
                    g_status.mediaPosSec = pos;
                    g_status.mediaDurSec = dur;
                    if (trackChanged || !art.empty()) {
                        g_status.mediaArtBytes = std::move(art);
                        g_status.mediaArtSerial++;
                    }
                    ReleaseSRWLockExclusive(&g_statusLock);
                } else {
                    AcquireSRWLockExclusive(&g_statusLock);
                    g_status.mediaHasSession = false;
                    g_status.mediaPlaying = false;
                    g_status.mediaTitle.clear();
                    g_status.mediaArtist.clear();
                    ReleaseSRWLockExclusive(&g_statusLock);
                }
            } catch (...) {
            }
        }

        if (g_toolUiMainWnd && IsWindow(g_toolUiMainWnd)) {
            PostMessageW(g_toolUiMainWnd, WM_APP_STATUS_CHANGED, 0, 0);
        }
    }

    g_mediaCallbacksLive = false;
    if (mediaSubscribed && mediaMgr) {
        try {
            mediaMgr.SessionsChanged(sessionsTok);
            mediaMgr.CurrentSessionChanged(currentTok);
        } catch (...) {
        }
    }
    while (g_mediaCallbackBusy.load() > 0) Sleep(10);
    mediaMgr = nullptr;
    winrt::uninit_apartment();
    return 0;
}

// ---- Downloads Directory Watcher for Dynamic Island ----

inline HANDLE g_dlThread = nullptr;
inline HANDLE g_dlStopEvent = nullptr;

inline DWORD WINAPI DownloadsWatcherProc(LPVOID) {
    PWSTR dlPath = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &dlPath)) || !dlPath) {
        return 0;
    }
    std::wstring dir(dlPath);
    CoTaskMemFree(dlPath);

    HANDLE hChange = FindFirstChangeNotificationW(dir.c_str(), FALSE, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE);
    if (hChange == INVALID_HANDLE_VALUE) return 0;

    HANDLE waits[2] = {g_dlStopEvent, hChange};
    std::unordered_set<std::wstring> knownTemp;
    for (;;) {
        DWORD r = WaitForMultipleObjects(2, waits, FALSE, INFINITE);
        if (r == WAIT_OBJECT_0) break;
        if (r == WAIT_OBJECT_0 + 1) {
            WIN32_FIND_DATAW fd{};
            HANDLE hf = FindFirstFileW((dir + L"\\*").c_str(), &fd);
            bool sawTemp = false;
            std::wstring newestFile;
            FILETIME newestTime{};
            if (hf != INVALID_HANDLE_VALUE) {
                do {
                    if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
                    std::wstring name(fd.cFileName);
                    std::wstring low = ToLower(name);
                    if (low.ends_with(L".crdownload") || low.ends_with(L".part") || low.ends_with(L".tmp")) {
                        sawTemp = true;
                        knownTemp.insert(name);
                    } else if (CompareFileTime(&fd.ftLastWriteTime, &newestTime) > 0) {
                        newestTime = fd.ftLastWriteTime;
                        newestFile = name;
                    }
                } while (FindNextFileW(hf, &fd));
                FindClose(hf);
            }
            if (sawTemp) {
                TriggerIslandAlert(IslandAlertKind::Download, L"Downloading…", L"Saving to Downloads", 4000);
            } else if (!knownTemp.empty() && !newestFile.empty()) {
                knownTemp.clear();
                TriggerIslandAlert(IslandAlertKind::Download, L"Download Complete", newestFile, 4500);
            }
            FindNextChangeNotification(hChange);
        }
    }
    FindCloseChangeNotification(hChange);
    return 0;
}

}  // namespace MacMaster

// ============================================================================
// 7. PHASE 1 UI ENGINE (Menu Bar, Dynamic Island, Control Center, OSD, Settings)
// ============================================================================

namespace MacMaster {

inline ID2D1Factory* g_d2dFactory = nullptr;
inline IDWriteFactory* g_dwriteFactory = nullptr;
inline IWICImagingFactory* g_wicFactory = nullptr;

inline bool EnsureGraphicsFactories() {
    if (!g_d2dFactory && g_sys.pD2D1CreateFactory) {
        g_sys.pD2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), nullptr,
                                 reinterpret_cast<void**>(&g_d2dFactory));
    }
    if (!g_dwriteFactory && g_sys.pDWriteCreateFactory) {
        g_sys.pDWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(&g_dwriteFactory));
    }
    if (!g_wicFactory) {
        constexpr CLSID kClsidWic = {0xcacaf262, 0x9370, 0x4615, {0xa1, 0x3b, 0x9f, 0x55, 0x39, 0xda, 0x4c, 0x0a}};
        constexpr IID kIidWic = {0xec5ec8a9, 0xc395, 0x4314, {0x9c, 0x77, 0x54, 0xd7, 0xa9, 0x35, 0xff, 0x70}};
        CoCreateInstance(kClsidWic, nullptr, CLSCTX_INPROC_SERVER, kIidWic, reinterpret_cast<void**>(&g_wicFactory));
    }
    return g_d2dFactory != nullptr && g_dwriteFactory != nullptr;
}

inline void ReleaseGraphicsFactories() {
    SafeRelease(g_wicFactory);
    SafeRelease(g_dwriteFactory);
    SafeRelease(g_d2dFactory);
}

inline bool CreateD2dHwndRt(HWND hwnd, UINT w, UINT h, ID2D1HwndRenderTarget** outRt) {
    if (!g_d2dFactory || !hwnd || !outRt) return false;
    *outRt = nullptr;
    UINT wPx = std::max<UINT>(1, w);
    UINT hPx = std::max<UINT>(1, h);
    auto hprops = D2D1::HwndRenderTargetProperties(hwnd, D2D1::SizeU(wPx, hPx));
    auto propsPremul = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
    if (SUCCEEDED(g_d2dFactory->CreateHwndRenderTarget(propsPremul, hprops, outRt)) && *outRt) {
        return true;
    }
    auto propsIgnore = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96.0f, 96.0f);
    return SUCCEEDED(g_d2dFactory->CreateHwndRenderTarget(propsIgnore, hprops, outRt)) && *outRt;
}

inline IDWriteTextFormat* CreateTextFmt(PCWSTR family, DWRITE_FONT_WEIGHT weight, float sizePx,
                                        DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT_LEADING) {
    if (!g_dwriteFactory) return nullptr;
    IDWriteTextFormat* fmt = nullptr;
    if (FAILED(g_dwriteFactory->CreateTextFormat(family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                                 DWRITE_FONT_STRETCH_NORMAL, sizePx, L"", &fmt)) || !fmt) {
        return nullptr;
    }
    fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    fmt->SetTextAlignment(align);
    fmt->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    DWRITE_TRIMMING trim{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    IDWriteInlineObject* ellipsis = nullptr;
    if (SUCCEEDED(g_dwriteFactory->CreateEllipsisTrimmingSign(fmt, &ellipsis)) && ellipsis) {
        fmt->SetTrimming(&trim, ellipsis);
        ellipsis->Release();
    }
    return fmt;
}

inline float MeasureTextWidth(IDWriteTextFormat* fmt, const std::wstring& text) {
    if (!g_dwriteFactory || !fmt || text.empty()) return 0.0f;
    IDWriteTextLayout* layout = nullptr;
    float w = 0.0f;
    if (SUCCEEDED(g_dwriteFactory->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()),
                                                    fmt, 4096.0f, 256.0f, &layout)) && layout) {
        DWRITE_TEXT_METRICS m{};
        if (SUCCEEDED(layout->GetMetrics(&m))) w = m.widthIncludingTrailingWhitespace;
        layout->Release();
    }
    return w;
}

inline ID2D1Bitmap* DecodeBytesToD2dBitmap(ID2D1RenderTarget* rt, const std::vector<uint8_t>& bytes) {
    if (!rt || !g_wicFactory || bytes.empty()) return nullptr;
    IWICStream* stream = nullptr;
    IWICBitmapDecoder* dec = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICFormatConverter* conv = nullptr;
    ID2D1Bitmap* bmp = nullptr;

    if (SUCCEEDED(g_wicFactory->CreateStream(&stream)) && stream &&
        SUCCEEDED(stream->InitializeFromMemory(const_cast<BYTE*>(bytes.data()), static_cast<DWORD>(bytes.size()))) &&
        SUCCEEDED(g_wicFactory->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnLoad, &dec)) && dec &&
        SUCCEEDED(dec->GetFrame(0, &frame)) && frame &&
        SUCCEEDED(g_wicFactory->CreateFormatConverter(&conv)) && conv &&
        SUCCEEDED(conv->Initialize(frame, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0,
                                   WICBitmapPaletteTypeCustom))) {
        rt->CreateBitmapFromWicBitmap(conv, nullptr, &bmp);
    }

    SafeRelease(conv);
    SafeRelease(frame);
    SafeRelease(dec);
    SafeRelease(stream);
    return bmp;
}

// ---- Active Foreground App State & Async UIA Menu Probe ----

struct ActiveAppInfo {
    HWND hwnd = nullptr;
    DWORD pid = 0;
    std::wstring appName = L"Finder";
    std::vector<std::wstring> uiaMenus;
    std::vector<uint32_t> iconPixels;  // 16x16 PBGRA
    uint32_t serial = 0;
};

inline SRWLOCK g_activeAppLock = SRWLOCK_INIT;
inline ActiveAppInfo g_activeApp;

inline bool ExtractHwndIcon16(HWND hwnd, DWORD pid, std::vector<uint8_t>& bgraOut) {
    HICON hIcon = reinterpret_cast<HICON>(SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL2, 0,
                                                              SMTO_ABORTIFHUNG, 60, nullptr)
                                          ? 0 : 0);
    DWORD_PTR iconRes = 0;
    if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL2, 0, SMTO_ABORTIFHUNG, 50, &iconRes) && iconRes) {
        hIcon = reinterpret_cast<HICON>(iconRes);
    } else if (SendMessageTimeoutW(hwnd, WM_GETICON, ICON_SMALL, 0, SMTO_ABORTIFHUNG, 50, &iconRes) && iconRes) {
        hIcon = reinterpret_cast<HICON>(iconRes);
    }
    if (!hIcon) {
        hIcon = reinterpret_cast<HICON>(GetClassLongPtrW(hwnd, GCLP_HICONSM));
    }
    bool ownIcon = false;
    if (!hIcon && pid) {
        std::wstring path = GetProcessFullPath(pid);
        if (!path.empty()) {
            HICON smallIco = nullptr;
            if (ExtractIconExW(path.c_str(), 0, nullptr, &smallIco, 1) > 0 && smallIco) {
                hIcon = smallIco;
                ownIcon = true;
            }
        }
    }
    if (!hIcon) return false;

    ICONINFO ii{};
    bool ok = false;
    if (GetIconInfo(hIcon, &ii)) {
        HDC hdc = CreateCompatibleDC(nullptr);
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = 16;
        bi.bmiHeader.biHeight = -16;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HBITMAP dib = CreateDIBSection(hdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (dib && bits) {
            HGDIOBJ old = SelectObject(hdc, dib);
            DrawIconEx(hdc, 0, 0, hIcon, 16, 16, 0, nullptr, DI_NORMAL);
            bgraOut.resize(16 * 16 * 4);
            memcpy(bgraOut.data(), bits, bgraOut.size());
            SelectObject(hdc, old);
            ok = true;
        }
        if (dib) DeleteObject(dib);
        if (hdc) DeleteDC(hdc);
        if (ii.hbmColor) DeleteObject(ii.hbmColor);
        if (ii.hbmMask) DeleteObject(ii.hbmMask);
    }
    if (ownIcon) DestroyIcon(hIcon);
    return ok;
}

inline std::wstring FriendlyAppNameFromWindow(HWND hwnd, DWORD pid) {
    if (!hwnd || !IsWindow(hwnd)) return L"Finder";
    wchar_t cls[64]{};
    GetClassNameW(hwnd, cls, ARRAYSIZE(cls));
    if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0) return L"Finder";
    if (_wcsicmp(cls, L"CabinetWClass") == 0) return L"Finder";

    std::wstring path = GetProcessFullPath(pid);
    if (!path.empty()) {
        DWORD dummy = 0;
        DWORD verSz = GetFileVersionInfoSizeW(path.c_str(), &dummy);
        if (verSz > 0 && verSz < 1024 * 1024) {
            std::vector<BYTE> verData(verSz);
            if (GetFileVersionInfoW(path.c_str(), 0, verSz, verData.data())) {
                struct LangCp { WORD lang; WORD cp; };
                LangCp* trans = nullptr;
                UINT transLen = 0;
                if (VerQueryValueW(verData.data(), L"\\VarFileInfo\\Translation",
                                   reinterpret_cast<LPVOID*>(&trans), &transLen) &&
                    trans && transLen >= sizeof(LangCp)) {
                    wchar_t sub[64];
                    swprintf_s(sub, L"\\StringFileInfo\\%04x%04x\\FileDescription", trans[0].lang, trans[0].cp);
                    PWSTR desc = nullptr;
                    UINT descLen = 0;
                    if (VerQueryValueW(verData.data(), sub, reinterpret_cast<LPVOID*>(&desc), &descLen) &&
                        desc && desc[0]) {
                        std::wstring s(desc);
                        if (s.size() > 26) s.resize(26);
                        return s;
                    }
                }
            }
        }
        std::wstring base = GetProcessBaseName(pid);
        if (base.size() > 4 && _wcsicmp(base.c_str() + base.size() - 4, L".exe") == 0) {
            base.resize(base.size() - 4);
        }
        if (!base.empty()) {
            base[0] = static_cast<wchar_t>(::towupper(base[0]));
            return base;
        }
    }
    return L"Desktop";
}

// Captured Tray Icons stored in ToolUI
struct CapturedTrayIcon {
    TrayNotifyItemWire wire{};
    ID2D1Bitmap* d2dBmp = nullptr;
};

inline SRWLOCK g_capturedTrayLock = SRWLOCK_INIT;
inline std::vector<TrayNotifyItemWire> g_capturedTrayRaw;
inline uint32_t g_capturedTraySerial = 0;

// ---- Forward declarations for ToolUI windows ----
inline void ToggleControlCenter(HWND anchorBar, int anchorRightPx);
inline void ToggleSettingsWindow();
inline void ShowAboutPcWindow();
inline void ShowForceQuitWindow();
inline void ToggleSpotlightOverlay();
inline void ToggleLaunchpadOverlay();
inline void TriggerOsd(int kind, int value, bool muted, const std::wstring& label);

// ---- Top Menu Bar + Dynamic Island ----

struct MenuBarHitZone {
    enum Kind {
        None, Logo, AppTitle, AppMenu, IslandToggle, IslandPrev, IslandPlay, IslandNext,
        TrayToggle, TrayIcon, Wifi, Bluetooth, Battery, Volume, ControlCenter, Spotlight, Clock
    };
    Kind kind = None;
    int index = 0;
    D2D1_RECT_F rect{};
};

struct MenuBarInstance {
    HWND hwnd = nullptr;
    HMONITOR monitor = nullptr;
    RECT monitorRect{};
    UINT dpi = 96;
    bool isPrimary = false;
    bool hiddenByFullscreen = false;
    bool appBarRegistered = false;

    ID2D1HwndRenderTarget* rt = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    IDWriteTextFormat* fmtRegular = nullptr;
    IDWriteTextFormat* fmtBold = nullptr;
    IDWriteTextFormat* fmtSmall = nullptr;

    ID2D1Bitmap* appIconBmp = nullptr;
    uint32_t appIconSerial = 0;
    ID2D1Bitmap* mediaArtBmp = nullptr;
    uint32_t mediaArtSerial = 0;
    std::vector<ID2D1Bitmap*> trayBmps;
    uint32_t traySerial = 0;

    std::vector<MenuBarHitZone> zones;
    int hoveredZone = -1;
    bool trayExpanded = false;
    bool islandExpanded = false;
    bool trackingMouse = false;

    SpringState islandSpring{};
    ULONGLONG lastTickMs = 0;

    void ReleaseRenderResources() {
        for (auto*& b : trayBmps) SafeRelease(b);
        trayBmps.clear();
        SafeRelease(mediaArtBmp);
        SafeRelease(appIconBmp);
        SafeRelease(fmtSmall);
        SafeRelease(fmtBold);
        SafeRelease(fmtRegular);
        SafeRelease(brush);
        SafeRelease(rt);
    }
};

inline std::vector<MenuBarInstance*> g_bars;
inline constexpr UINT kBarAppBarMsg = WM_APP + 201;
inline constexpr UINT_PTR kBarClockTimer = 1;
inline constexpr UINT_PTR kBarAnimTimer = 2;
inline constexpr UINT_PTR kBarFullscreenTimer = 3;

inline MenuBarInstance* FindBarByHwnd(HWND hwnd) {
    for (auto* b : g_bars) {
        if (b->hwnd == hwnd) return b;
    }
    return nullptr;
}

inline void UpdateBarAppBar(MenuBarInstance* b, bool attach) {
    if (!b || !b->hwnd) return;
    int barH = MulDiv(g_cfg.menuBarHeight, b->dpi, 96);
    if (attach && !b->hiddenByFullscreen && g_cfg.menuBarEnabled) {
        APPBARDATA abd{sizeof(abd)};
        abd.hWnd = b->hwnd;
        abd.uCallbackMessage = kBarAppBarMsg;
        if (!b->appBarRegistered) {
            SHAppBarMessage(ABM_NEW, &abd);
            b->appBarRegistered = true;
        }
        abd.uEdge = ABE_TOP;
        abd.rc = b->monitorRect;
        abd.rc.bottom = abd.rc.top + barH;
        SHAppBarMessage(ABM_QUERYPOS, &abd);
        abd.rc.bottom = abd.rc.top + barH;
        SHAppBarMessage(ABM_SETPOS, &abd);
        SetWindowPos(b->hwnd, HWND_TOPMOST, abd.rc.left, abd.rc.top,
                     abd.rc.right - abd.rc.left, abd.rc.bottom - abd.rc.top,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
        ShowWindow(b->hwnd, SW_SHOWNA);
        UpdateWindow(b->hwnd);
    } else {
        if (b->appBarRegistered) {
            APPBARDATA abd{sizeof(abd)};
            abd.hWnd = b->hwnd;
            SHAppBarMessage(ABM_REMOVE, &abd);
            b->appBarRegistered = false;
        }
        if (b->hiddenByFullscreen || !g_cfg.menuBarEnabled) {
            ShowWindow(b->hwnd, SW_HIDE);
        } else {
            SetWindowPos(b->hwnd, HWND_TOPMOST, b->monitorRect.left, b->monitorRect.top,
                         b->monitorRect.right - b->monitorRect.left, barH,
                         SWP_NOACTIVATE | SWP_SHOWWINDOW);
            ShowWindow(b->hwnd, SW_SHOWNA);
            UpdateWindow(b->hwnd);
        }
    }
}

inline bool IsMonitorFullscreenAppActive(HMONITOR mon, const RECT& monRect) {
    HWND fg = GetForegroundWindow();
    if (!fg || !IsWindowVisible(fg) || IsIconic(fg)) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (pid == GetCurrentProcessId()) return false;
    wchar_t cls[64]{};
    GetClassNameW(fg, cls, ARRAYSIZE(cls));
    if (_wcsicmp(cls, L"Progman") == 0 || _wcsicmp(cls, L"WorkerW") == 0 ||
        _wcsicmp(cls, L"Shell_TrayWnd") == 0 || _wcsicmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
        return false;
    }
    if (MonitorFromWindow(fg, MONITOR_DEFAULTTONULL) != mon) return false;
    LONG_PTR style = GetWindowLongPtrW(fg, GWL_STYLE);
    if (style & WS_CAPTION) return false;  // Only true borderless/exclusive fullscreen apps
    RECT wr{};
    if (!GetWindowRect(fg, &wr)) return false;
    return wr.left <= monRect.left && wr.top <= monRect.top &&
           wr.right >= monRect.right && wr.bottom >= monRect.bottom;
}

inline void DrawAppleLikeEmblem(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float cx, float cy, float size) {
    // Crisp geometric Apple-inspired faceted leaf + silhouette path
    float r = size * 0.42f;
    D2D1_ELLIPSE body = D2D1::Ellipse(D2D1::Point2F(cx, cy + r * 0.16f), r * 0.92f, r * 0.86f);
    rt->FillEllipse(body, brush);
    D2D1_ELLIPSE leaf = D2D1::Ellipse(D2D1::Point2F(cx + r * 0.22f, cy - r * 0.86f), r * 0.28f, r * 0.16f);
    D2D1::Matrix3x2F old;
    rt->GetTransform(&old);
    constexpr float kRad = -32.0f * (3.14159265358979323846f / 180.0f);
    const float cs = std::cos(kRad);
    const float sn = std::sin(kRad);
    const float px = cx + r * 0.22f;
    const float py = cy - r * 0.86f;
    D2D1::Matrix3x2F rot(
        cs, sn,
        -sn, cs,
        px - cs * px + sn * py,
        py - sn * px - cs * py);
    rt->SetTransform(rot * old);
    rt->FillEllipse(leaf, brush);
    rt->SetTransform(old);
}

inline std::wstring FormatMacClock(bool use24, bool showSec) {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    static const PCWSTR kDays[] = {L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat"};
    static const PCWSTR kMonths[] = {L"Jan", L"Feb", L"Mar", L"Apr", L"May", L"Jun",
                                     L"Jul", L"Aug", L"Sep", L"Oct", L"Nov", L"Dec"};
    const wchar_t* dow = kDays[std::clamp<int>(st.wDayOfWeek, 0, 6)];
    const wchar_t* mon = kMonths[std::clamp<int>(st.wMonth - 1, 0, 11)];
    wchar_t buf[64]{};
    if (use24) {
        if (showSec) swprintf_s(buf, L"%s %s %d  %02d:%02d:%02d", dow, mon, st.wDay, st.wHour, st.wMinute, st.wSecond);
        else swprintf_s(buf, L"%s %s %d  %02d:%02d", dow, mon, st.wDay, st.wHour, st.wMinute);
    } else {
        int h12 = st.wHour % 12;
        if (h12 == 0) h12 = 12;
        const wchar_t* ampm = (st.wHour >= 12) ? L"PM" : L"AM";
        if (showSec) swprintf_s(buf, L"%s %s %d  %d:%02d:%02d %s", dow, mon, st.wDay, h12, st.wMinute, st.wSecond, ampm);
        else swprintf_s(buf, L"%s %s %d  %d:%02d %s", dow, mon, st.wDay, h12, st.wMinute, ampm);
    }
    return buf;
}

inline void EnsureBarResources(MenuBarInstance* b) {
    if (!EnsureGraphicsFactories()) return;
    float s = b->dpi / 96.0f;
    if (!b->fmtRegular) {
        b->fmtRegular = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_MEDIUM,
                                      LayoutMetrics::kMenuBarFontSize * s);
        b->fmtBold = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_BOLD,
                                   LayoutMetrics::kMenuBarFontSize * s);
        b->fmtSmall = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_SEMI_BOLD, 11.0f * s);
    }
    if (!b->rt) {
        RECT rc{};
        GetClientRect(b->hwnd, &rc);
        UINT w = static_cast<UINT>(std::max<LONG>(1, rc.right - rc.left));
        UINT h = static_cast<UINT>(std::max<LONG>(1, rc.bottom - rc.top));
        if (CreateD2dHwndRt(b->hwnd, w, h, &b->rt) && b->rt) {
            b->rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            b->rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &b->brush);
        }
    }
}

inline void PaintMenuBar(MenuBarInstance* b) {
    EnsureBarResources(b);
    if (!b->rt || !b->brush) return;

    RECT rc{};
    GetClientRect(b->hwnd, &rc);
    float w = static_cast<float>(rc.right - rc.left);
    float h = static_cast<float>(rc.bottom - rc.top);
    float s = b->dpi / 96.0f;
    if (w <= 0 || h <= 0) return;

    D2D1_SIZE_U sz = b->rt->GetPixelSize();
    if (sz.width != static_cast<UINT32>(w) || sz.height != static_cast<UINT32>(h)) {
        b->rt->Resize(D2D1::SizeU(static_cast<UINT32>(w), static_cast<UINT32>(h)));
    }

    const ThemePalette& pal = g_theme.palette;

    // Sync active app icon, tray icons, and media art if serials updated
    ActiveAppInfo appSnap;
    {
        AcquireSRWLockShared(&g_activeAppLock);
        appSnap = g_activeApp;
        ReleaseSRWLockShared(&g_activeAppLock);
    }
    if (b->appIconSerial != appSnap.serial) {
        SafeRelease(b->appIconBmp);
        if (appSnap.iconPixels.size() == 16 * 16) {
            D2D1_BITMAP_PROPERTIES bp = D2D1::BitmapProperties(
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
            b->rt->CreateBitmap(D2D1::SizeU(16, 16), appSnap.iconPixels.data(), 16 * 4, bp, &b->appIconBmp);
        }
        b->appIconSerial = appSnap.serial;
    }

    SystemStatusSnapshot st;
    {
        AcquireSRWLockShared(&g_statusLock);
        st = g_status;
        ReleaseSRWLockShared(&g_statusLock);
    }
    if (b->mediaArtSerial != st.mediaArtSerial) {
        SafeRelease(b->mediaArtBmp);
        if (!st.mediaArtBytes.empty()) {
            b->mediaArtBmp = DecodeBytesToD2dBitmap(b->rt, st.mediaArtBytes);
        }
        b->mediaArtSerial = st.mediaArtSerial;
    }

    std::vector<TrayNotifyItemWire> trayItems;
    uint32_t traySer = 0;
    {
        AcquireSRWLockShared(&g_capturedTrayLock);
        trayItems = g_capturedTrayRaw;
        traySer = g_capturedTraySerial;
        ReleaseSRWLockShared(&g_capturedTrayLock);
    }
    if (b->traySerial != traySer) {
        for (auto*& bmp : b->trayBmps) SafeRelease(bmp);
        b->trayBmps.clear();
        D2D1_BITMAP_PROPERTIES bp = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        for (const auto& item : trayItems) {
            ID2D1Bitmap* bmp = nullptr;
            b->rt->CreateBitmap(D2D1::SizeU(16, 16), item.bgraPixels, 16 * 4, bp, &bmp);
            b->trayBmps.push_back(bmp);
        }
        b->traySerial = traySer;
    }

    b->zones.clear();
    b->rt->BeginDraw();
    b->rt->Clear(ToD2d(pal.surfaceBase, g_cfg.themeMode == ThemeMode::Oled ? 0.86f : 0.25f));

    // Bottom 1px specular border hairline
    b->brush->SetColor(ToD2d(pal.borderInner, 0.55f));
    b->rt->FillRectangle(D2D1::RectF(0, h - 1.0f, w, h), b->brush);

    auto drawHoverPill = [&](const D2D1_RECT_F& r, int zoneIdx) {
        if (b->hoveredZone == zoneIdx) {
            b->brush->SetColor(ToD2d(pal.selectionPill));
            b->rt->FillRoundedRectangle(D2D1::RoundedRect(r, LayoutMetrics::kMenuBarPillRadius * s,
                                                          LayoutMetrics::kMenuBarPillRadius * s), b->brush);
        }
    };

    float x = LayoutMetrics::kMenuBarPaddingX * s;
    float padY = 2.0f * s;

    // 1. Logo Button
    {
        D2D1_RECT_F r = D2D1::RectF(x, padY, x + 28.0f * s, h - padY);
        int idx = static_cast<int>(b->zones.size());
        b->zones.push_back({MenuBarHitZone::Logo, 0, r});
        drawHoverPill(r, idx);
        b->brush->SetColor(ToD2d(pal.textPrimary));
        DrawAppleLikeEmblem(b->rt, b->brush, (r.left + r.right) * 0.5f, (r.top + r.bottom) * 0.5f, 14.0f * s);
        x = r.right + 4.0f * s;
    }

    // 2. Active App Icon + Bold Name
    {
        float iconW = b->appIconBmp ? 16.0f * s : 0.0f;
        float textW = MeasureTextWidth(b->fmtBold, appSnap.appName);
        float pillW = (b->appIconBmp ? iconW + 6.0f * s : 0.0f) + textW + 16.0f * s;
        D2D1_RECT_F r = D2D1::RectF(x, padY, x + pillW, h - padY);
        int idx = static_cast<int>(b->zones.size());
        b->zones.push_back({MenuBarHitZone::AppTitle, 0, r});
        drawHoverPill(r, idx);
        float tx = r.left + 8.0f * s;
        if (b->appIconBmp) {
            float iy = (h - 14.0f * s) * 0.5f;
            b->rt->DrawBitmap(b->appIconBmp, D2D1::RectF(tx, iy, tx + 14.0f * s, iy + 14.0f * s));
            tx += 19.0f * s;
        }
        b->brush->SetColor(ToD2d(pal.textPrimary));
        if (b->fmtBold) {
            b->rt->DrawText(appSnap.appName.c_str(), static_cast<UINT32>(appSnap.appName.size()),
                            b->fmtBold, D2D1::RectF(tx, 0, r.right - 6.0f * s, h), b->brush);
        }
        x = r.right + 4.0f * s;
    }

    // 3. Global App Menus (File, Edit, View, Window, Help or probed UIA items)
    if (g_cfg.menuBarGlobalMenu) {
        std::vector<std::wstring> menus = appSnap.uiaMenus;
        if (menus.empty()) {
            menus = {L"File", L"Edit", L"View", L"Window", L"Help"};
        }
        float maxLeftX = (g_cfg.menuBarDynamicIsland ? (w * 0.5f - 90.0f * s) : (w * 0.62f));
        for (size_t i = 0; i < menus.size() && i < 7; i++) {
            float mw = MeasureTextWidth(b->fmtRegular, menus[i]) + 16.0f * s;
            if (x + mw > maxLeftX) break;
            D2D1_RECT_F r = D2D1::RectF(x, padY, x + mw, h - padY);
            int idx = static_cast<int>(b->zones.size());
            b->zones.push_back({MenuBarHitZone::AppMenu, static_cast<int>(i), r});
            drawHoverPill(r, idx);
            b->brush->SetColor(ToD2d(pal.textPrimary, 0.92f));
            if (b->fmtRegular) {
                b->rt->DrawText(menus[i].c_str(), static_cast<UINT32>(menus[i].size()), b->fmtRegular,
                                D2D1::RectF(r.left + 8.0f * s, 0, r.right - 8.0f * s, h), b->brush);
            }
            x = r.right + 2.0f * s;
        }
    }

    // 4. Right Side (built right-to-left)
    float rx = w - LayoutMetrics::kMenuBarPaddingX * s;

    // 4a. macOS Clock + Notification Center trigger
    {
        std::wstring clockStr = FormatMacClock(g_cfg.clock24Hour, g_cfg.clockShowSeconds);
        float cw = MeasureTextWidth(b->fmtRegular, clockStr) + 16.0f * s;
        D2D1_RECT_F r = D2D1::RectF(rx - cw, padY, rx, h - padY);
        int idx = static_cast<int>(b->zones.size());
        b->zones.push_back({MenuBarHitZone::Clock, 0, r});
        drawHoverPill(r, idx);
        b->brush->SetColor(ToD2d(pal.textPrimary));
        if (b->fmtRegular) {
            b->rt->DrawText(clockStr.c_str(), static_cast<UINT32>(clockStr.size()), b->fmtRegular,
                            D2D1::RectF(r.left + 8.0f * s, 0, r.right - 8.0f * s, h), b->brush);
        }
        rx = r.left - 2.0f * s;
    }

    // 4b. Control Center Icon (two crisp rounded pill sliders)
    {
        float bw = 26.0f * s;
        D2D1_RECT_F r = D2D1::RectF(rx - bw, padY, rx, h - padY);
        int idx = static_cast<int>(b->zones.size());
        b->zones.push_back({MenuBarHitZone::ControlCenter, 0, r});
        drawHoverPill(r, idx);
        float cx = (r.left + r.right) * 0.5f;
        float cy = h * 0.5f;
        b->brush->SetColor(ToD2d(pal.textPrimary));
        b->rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - 6.5f * s, cy - 5.2f * s, cx + 6.5f * s, cy - 0.8f * s), 2.2f * s, 2.2f * s), b->brush, 1.2f * s);
        b->rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - 3.6f * s, cy - 3.0f * s), 1.7f * s, 1.7f * s), b->brush);
        b->rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - 6.5f * s, cy + 0.8f * s, cx + 6.5f * s, cy + 5.2f * s), 2.2f * s, 2.2f * s), b->brush, 1.2f * s);
        b->rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + 3.6f * s, cy + 3.0f * s), 1.7f * s, 1.7f * s), b->brush);
        rx = r.left - 2.0f * s;
    }

    // 4c. Spotlight Search Icon (magnifier)
    if (g_cfg.spotlightEnabled) {
        float bw = 24.0f * s;
        D2D1_RECT_F r = D2D1::RectF(rx - bw, padY, rx, h - padY);
        int idx = static_cast<int>(b->zones.size());
        b->zones.push_back({MenuBarHitZone::Spotlight, 0, r});
        drawHoverPill(r, idx);
        float cx = (r.left + r.right) * 0.5f - 1.0f * s;
        float cy = h * 0.5f - 1.0f * s;
        b->brush->SetColor(ToD2d(pal.textPrimary));
        b->rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 4.2f * s, 4.2f * s), b->brush, 1.4f * s);
        b->rt->DrawLine(D2D1::Point2F(cx + 3.0f * s, cy + 3.0f * s), D2D1::Point2F(cx + 6.2f * s, cy + 6.2f * s), b->brush, 1.5f * s);
        rx = r.left - 2.0f * s;
    }

    // 4d. Volume Indicator
    {
        float bw = 26.0f * s;
        D2D1_RECT_F r = D2D1::RectF(rx - bw, padY, rx, h - padY);
        int idx = static_cast<int>(b->zones.size());
        b->zones.push_back({MenuBarHitZone::Volume, 0, r});
        drawHoverPill(r, idx);
        float cx = (r.left + r.right) * 0.5f;
        float cy = h * 0.5f;
        b->brush->SetColor(ToD2d(st.muted ? pal.textTertiary : pal.textPrimary));
        // Speaker cone
        b->rt->FillRectangle(D2D1::RectF(cx - 5.5f * s, cy - 2.4f * s, cx - 2.0f * s, cy + 2.4f * s), b->brush);
        b->rt->FillRectangle(D2D1::RectF(cx - 2.5f * s, cy - 4.2f * s, cx - 0.5f * s, cy + 4.2f * s), b->brush);
        if (!st.muted && st.volume > 0) {
            b->rt->DrawLine(D2D1::Point2F(cx + 2.0f * s, cy - 2.5f * s), D2D1::Point2F(cx + 2.5f * s, cy + 2.5f * s), b->brush, 1.3f * s);
            if (st.volume >= 50) {
                b->rt->DrawLine(D2D1::Point2F(cx + 4.5f * s, cy - 4.2f * s), D2D1::Point2F(cx + 5.2f * s, cy + 4.2f * s), b->brush, 1.3f * s);
            }
        } else {
            b->brush->SetColor(ToD2d(pal.accentRed));
            b->rt->DrawLine(D2D1::Point2F(cx + 1.5f * s, cy - 3.0f * s), D2D1::Point2F(cx + 6.0f * s, cy + 3.0f * s), b->brush, 1.4f * s);
        }
        rx = r.left - 2.0f * s;
    }

    // 4e. Battery Indicator (if laptop/UPS present)
    if (st.hasBattery) {
        wchar_t batTxt[16];
        swprintf_s(batTxt, L"%d%%", st.batteryPercent);
        float tw = MeasureTextWidth(b->fmtSmall, batTxt);
        float bw = tw + 30.0f * s;
        D2D1_RECT_F r = D2D1::RectF(rx - bw, padY, rx, h - padY);
        int idx = static_cast<int>(b->zones.size());
        b->zones.push_back({MenuBarHitZone::Battery, 0, r});
        drawHoverPill(r, idx);
        b->brush->SetColor(ToD2d(pal.textPrimary));
        if (b->fmtSmall) {
            b->rt->DrawText(batTxt, static_cast<UINT32>(wcslen(batTxt)), b->fmtSmall,
                            D2D1::RectF(r.left + 6.0f * s, 0, r.left + 6.0f * s + tw + 2.0f * s, h), b->brush);
        }
        float bx = r.right - 22.0f * s;
        float by = h * 0.5f - 4.8f * s;
        b->rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(bx, by, bx + 16.0f * s, by + 9.6f * s), 2.2f * s, 2.2f * s), b->brush, 1.1f * s);
        b->rt->FillRectangle(D2D1::RectF(bx + 16.5f * s, by + 3.0f * s, bx + 18.0f * s, by + 6.6f * s), b->brush);
        float fillW = 12.6f * s * (std::clamp(st.batteryPercent, 5, 100) / 100.0f);
        b->brush->SetColor(ToD2d(st.batteryCharging ? pal.accentGreen :
                                 (st.batteryPercent <= 20 ? pal.accentRed : pal.textPrimary)));
        b->rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(bx + 1.7f * s, by + 1.7f * s, bx + 1.7f * s + fillW, by + 7.9f * s), 1.0f * s, 1.0f * s), b->brush);
        rx = r.left - 2.0f * s;
    }

    // 4f. Wi-Fi Indicator
    if (st.wifiState >= 0) {
        float bw = 24.0f * s;
        D2D1_RECT_F r = D2D1::RectF(rx - bw, padY, rx, h - padY);
        int idx = static_cast<int>(b->zones.size());
        b->zones.push_back({MenuBarHitZone::Wifi, 0, r});
        drawHoverPill(r, idx);
        float cx = (r.left + r.right) * 0.5f;
        float cy = h * 0.5f + 4.0f * s;
        b->brush->SetColor(ToD2d(st.wifiState ? pal.textPrimary : pal.textTertiary));
        b->rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 1.6f * s, 1.6f * s), b->brush);
        if (st.wifiState) {
            b->rt->DrawLine(D2D1::Point2F(cx - 3.5f * s, cy - 3.0f * s), D2D1::Point2F(cx + 3.5f * s, cy - 3.0f * s), b->brush, 1.4f * s);
            b->rt->DrawLine(D2D1::Point2F(cx - 6.0f * s, cy - 6.0f * s), D2D1::Point2F(cx + 6.0f * s, cy - 6.0f * s), b->brush, 1.4f * s);
        }
        rx = r.left - 2.0f * s;
    }

    // 4g. Bluetooth Indicator
    if (st.btState >= 0) {
        float bw = 22.0f * s;
        D2D1_RECT_F r = D2D1::RectF(rx - bw, padY, rx, h - padY);
        int idx = static_cast<int>(b->zones.size());
        b->zones.push_back({MenuBarHitZone::Bluetooth, 0, r});
        drawHoverPill(r, idx);
        float cx = (r.left + r.right) * 0.5f;
        float cy = h * 0.5f;
        b->brush->SetColor(ToD2d(st.btState ? pal.accent : pal.textTertiary));
        b->rt->DrawLine(D2D1::Point2F(cx, cy - 5.5f * s), D2D1::Point2F(cx, cy + 5.5f * s), b->brush, 1.3f * s);
        b->rt->DrawLine(D2D1::Point2F(cx, cy - 5.5f * s), D2D1::Point2F(cx + 3.5f * s, cy - 2.5f * s), b->brush, 1.3f * s);
        b->rt->DrawLine(D2D1::Point2F(cx + 3.5f * s, cy - 2.5f * s), D2D1::Point2F(cx - 3.0f * s, cy + 2.5f * s), b->brush, 1.3f * s);
        b->rt->DrawLine(D2D1::Point2F(cx, cy + 5.5f * s), D2D1::Point2F(cx + 3.5f * s, cy + 2.5f * s), b->brush, 1.3f * s);
        b->rt->DrawLine(D2D1::Point2F(cx + 3.5f * s, cy + 2.5f * s), D2D1::Point2F(cx - 3.0f * s, cy - 2.5f * s), b->brush, 1.3f * s);
        rx = r.left - 2.0f * s;
    }

    // 4h. System Tray Overflow Pill (captured from Explorer WM_COPYDATA)
    if (!b->trayBmps.empty()) {
        if (b->trayExpanded) {
            float itemW = 22.0f * s;
            size_t shownCount = std::min<size_t>(b->trayBmps.size(), 10);
            float pillW = shownCount * itemW + 8.0f * s;
            D2D1_RECT_F pillBg = D2D1::RectF(rx - pillW, padY, rx, h - padY);
            b->brush->SetColor(ToD2d(pal.controlTile));
            b->rt->FillRoundedRectangle(D2D1::RoundedRect(pillBg, 8.0f * s, 8.0f * s), b->brush);
            float ix = pillBg.left + 4.0f * s;
            for (size_t i = 0; i < shownCount; i++) {
                D2D1_RECT_F ir = D2D1::RectF(ix, padY, ix + itemW, h - padY);
                int zIdx = static_cast<int>(b->zones.size());
                b->zones.push_back({MenuBarHitZone::TrayIcon, static_cast<int>(i), ir});
                drawHoverPill(ir, zIdx);
                if (b->trayBmps[i]) {
                    float iy = (h - 15.0f * s) * 0.5f;
                    b->rt->DrawBitmap(b->trayBmps[i], D2D1::RectF(ix + 3.5f * s, iy, ix + 18.5f * s, iy + 15.0f * s));
                }
                ix += itemW;
            }
            rx = pillBg.left - 4.0f * s;
        }
        float bw = 22.0f * s;
        D2D1_RECT_F r = D2D1::RectF(rx - bw, padY, rx, h - padY);
        int idx = static_cast<int>(b->zones.size());
        b->zones.push_back({MenuBarHitZone::TrayToggle, 0, r});
        drawHoverPill(r, idx);
        float cx = (r.left + r.right) * 0.5f;
        float cy = h * 0.5f;
        b->brush->SetColor(ToD2d(pal.textSecondary));
        float dir = b->trayExpanded ? 1.0f : -1.0f;
        b->rt->DrawLine(D2D1::Point2F(cx - 2.0f * s * dir, cy - 3.5f * s), D2D1::Point2F(cx + 2.0f * s * dir, cy), b->brush, 1.4f * s);
        b->rt->DrawLine(D2D1::Point2F(cx + 2.0f * s * dir, cy), D2D1::Point2F(cx - 2.0f * s * dir, cy + 3.5f * s), b->brush, 1.4f * s);
        rx = r.left - 4.0f * s;
    }

    // 5. Center Dynamic Island Pill (Media, Downloads, Clipboard, Battery, Timer)
    if (g_cfg.menuBarDynamicIsland) {
        DynamicIslandState isl;
        {
            AcquireSRWLockShared(&g_islandLock);
            isl = g_island;
            ReleaseSRWLockShared(&g_islandLock);
        }
        ULONGLONG now = GetTickCount64();
        bool alertLive = (isl.activeKind != IslandAlertKind::None && now < isl.alertExpiresAt);

        std::wstring pillText = L"";
        if (alertLive) {
            pillText = isl.badgeTitle;
        } else if (isl.timerRunning) {
            int rem = std::max(0, isl.timerRemainingSec);
            wchar_t tbuf[32];
            swprintf_s(tbuf, L"Timer %02d:%02d", rem / 60, rem % 60);
            pillText = tbuf;
        } else if (st.mediaHasSession && !st.mediaTitle.empty()) {
            pillText = st.mediaTitle;
        }

        float baseW = pillText.empty() ? (116.0f * s) : std::clamp(MeasureTextWidth(b->fmtSmall, pillText) + 74.0f * s, 148.0f * s, 268.0f * s);
        float maxAvail = std::max(120.0f * s, (rx - x) - 24.0f * s);
        float pillW = std::min(baseW, maxAvail);
        float pillH = h - 4.0f * s;
        float px = std::clamp((w - pillW) * 0.5f, x + 8.0f * s, rx - pillW - 8.0f * s);
        D2D1_RECT_F ir = D2D1::RectF(px, 2.0f * s, px + pillW, 2.0f * s + pillH);
        b->zones.push_back({MenuBarHitZone::IslandToggle, 0, ir});

        b->brush->SetColor(D2D1::ColorF(0.03f, 0.03f, 0.04f, 0.90f));
        b->rt->FillRoundedRectangle(D2D1::RoundedRect(ir, pillH * 0.5f, pillH * 0.5f), b->brush);
        b->brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f));
        b->rt->DrawRoundedRectangle(D2D1::RoundedRect(ir, pillH * 0.5f, pillH * 0.5f), b->brush, 1.0f);

        float contentLeft = ir.left + 8.0f * s;
        float contentRight = ir.right - 8.0f * s;
        if (b->mediaArtBmp && st.mediaHasSession && !alertLive) {
            float artSz = pillH - 6.0f * s;
            b->rt->DrawBitmap(b->mediaArtBmp, D2D1::RectF(contentLeft, ir.top + 3.0f * s,
                                                           contentLeft + artSz, ir.top + 3.0f * s + artSz));
            contentLeft += artSz + 6.0f * s;
        } else {
            // Subtle active status dot
            D2D1_COLOR_F dotCol = alertLive ? ToD2d(pal.accentGreen) :
                                  (st.mediaPlaying ? ToD2d(pal.accent) : D2D1::ColorF(0.45f, 0.48f, 0.54f, 0.8f));
            b->brush->SetColor(dotCol);
            b->rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(contentLeft + 4.0f * s, (ir.top + ir.bottom) * 0.5f), 3.0f * s, 3.0f * s), b->brush);
            contentLeft += 12.0f * s;
        }

        if (st.mediaHasSession && !alertLive && pillW > 170.0f * s) {
            // Inline compact play/pause + next buttons inside Island
            float btnSz = 16.0f * s;
            D2D1_RECT_F nextR = D2D1::RectF(contentRight - btnSz, ir.top, contentRight, ir.bottom);
            D2D1_RECT_F playR = D2D1::RectF(nextR.left - btnSz - 2.0f * s, ir.top, nextR.left - 2.0f * s, ir.bottom);
            b->zones.push_back({MenuBarHitZone::IslandPlay, 0, playR});
            b->zones.push_back({MenuBarHitZone::IslandNext, 0, nextR});

            b->brush->SetColor(D2D1::ColorF(1, 1, 1, 0.9f));
            float pmx = (playR.left + playR.right) * 0.5f;
            float pmy = (playR.top + playR.bottom) * 0.5f;
            if (st.mediaPlaying) {
                b->rt->FillRectangle(D2D1::RectF(pmx - 3.0f * s, pmy - 3.5f * s, pmx - 1.0f * s, pmy + 3.5f * s), b->brush);
                b->rt->FillRectangle(D2D1::RectF(pmx + 1.0f * s, pmy - 3.5f * s, pmx + 3.0f * s, pmy + 3.5f * s), b->brush);
            } else {
                b->rt->DrawLine(D2D1::Point2F(pmx - 2.0f * s, pmy - 3.5f * s), D2D1::Point2F(pmx + 3.5f * s, pmy), b->brush, 1.8f * s);
                b->rt->DrawLine(D2D1::Point2F(pmx - 2.0f * s, pmy + 3.5f * s), D2D1::Point2F(pmx + 3.5f * s, pmy), b->brush, 1.8f * s);
            }
            float nmx = (nextR.left + nextR.right) * 0.5f;
            b->rt->DrawLine(D2D1::Point2F(nmx - 3.0f * s, pmy - 3.0f * s), D2D1::Point2F(nmx + 1.5f * s, pmy), b->brush, 1.5f * s);
            b->rt->DrawLine(D2D1::Point2F(nmx - 3.0f * s, pmy + 3.0f * s), D2D1::Point2F(nmx + 1.5f * s, pmy), b->brush, 1.5f * s);
            b->rt->FillRectangle(D2D1::RectF(nmx + 2.0f * s, pmy - 3.0f * s, nmx + 3.4f * s, pmy + 3.0f * s), b->brush);
            contentRight = playR.left - 4.0f * s;
        }

        if (!pillText.empty() && b->fmtSmall && contentRight > contentLeft + 10.0f * s) {
            b->brush->SetColor(D2D1::ColorF(0.96f, 0.97f, 0.99f, 0.96f));
            b->rt->DrawText(pillText.c_str(), static_cast<UINT32>(pillText.size()), b->fmtSmall,
                            D2D1::RectF(contentLeft, ir.top, contentRight, ir.bottom), b->brush);
        } else if (pillText.empty() && b->fmtSmall) {
            b->brush->SetColor(D2D1::ColorF(0.75f, 0.78f, 0.84f, 0.70f));
            b->rt->DrawText(L"Dynamic Island", 14, b->fmtSmall,
                            D2D1::RectF(contentLeft, ir.top, contentRight, ir.bottom), b->brush);
        }
    }

    if (b->rt->EndDraw() == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        b->ReleaseRenderResources();
    }
}

inline void ShowBrandSystemMenu(MenuBarInstance* b, float xDip, float yDip) {
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING, 1, L"About This PC");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 2, L"System Settings…");
    AppendMenuW(m, MF_STRING, 3, L"Menu Bar & Dock Settings…");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 4, L"Force Quit Applications…");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 5, L"Sleep");
    AppendMenuW(m, MF_STRING, 6, L"Restart…");
    AppendMenuW(m, MF_STRING, 7, L"Shut Down…");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 8, L"Lock Screen");

    POINT pt{static_cast<LONG>(xDip), static_cast<LONG>(yDip)};
    ClientToScreen(b->hwnd, &pt);
    SetForegroundWindow(b->hwnd);
    UINT cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, b->hwnd, nullptr);
    DestroyMenu(m);

    switch (cmd) {
        case 1: ShowAboutPcWindow(); break;
        case 2: ShellExecuteW(nullptr, L"open", L"ms-settings:", nullptr, nullptr, SW_SHOWNORMAL); break;
        case 3: ToggleSettingsWindow(); break;
        case 4: ShowForceQuitWindow(); break;
        case 5: if (g_sys.pSetSuspendState) g_sys.pSetSuspendState(FALSE, FALSE, FALSE); break;
        case 6:
            if (MessageBoxW(b->hwnd, L"Restart Windows now?", L"MAC-MASTER", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/r /t 0", nullptr, SW_HIDE);
            }
            break;
        case 7:
            if (MessageBoxW(b->hwnd, L"Shut down Windows now?", L"MAC-MASTER", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                ShellExecuteW(nullptr, L"open", L"shutdown.exe", L"/s /t 0", nullptr, SW_HIDE);
            }
            break;
        case 8: LockWorkStation(); break;
    }
}

inline void SendShortcutToActiveApp(HWND target, WORD mods, WORD vk) {
    if (target && IsWindow(target)) {
        if (IsIconic(target)) ShowWindow(target, SW_RESTORE);
        SetForegroundWindow(target);
        Sleep(35);
    }
    INPUT in[6]{};
    int n = 0;
    auto pushKey = [&](WORD k, DWORD flags) {
        in[n].type = INPUT_KEYBOARD;
        in[n].ki.wVk = k;
        in[n].ki.dwFlags = flags;
        n++;
    };
    if (mods & MOD_CONTROL) pushKey(VK_CONTROL, 0);
    if (mods & MOD_SHIFT) pushKey(VK_SHIFT, 0);
    if (mods & MOD_ALT) pushKey(VK_MENU, 0);
    if (mods & MOD_WIN) pushKey(VK_LWIN, 0);
    pushKey(vk, 0);
    pushKey(vk, KEYEVENTF_KEYUP);
    if (mods & MOD_WIN) pushKey(VK_LWIN, KEYEVENTF_KEYUP);
    if (mods & MOD_ALT) pushKey(VK_MENU, KEYEVENTF_KEYUP);
    if (mods & MOD_SHIFT) pushKey(VK_SHIFT, KEYEVENTF_KEYUP);
    if (mods & MOD_CONTROL) pushKey(VK_CONTROL, KEYEVENTF_KEYUP);
    SendInput(n, in, sizeof(INPUT));
}

inline void ShowGlobalAppDropdown(MenuBarInstance* b, int menuIdx, const D2D1_RECT_F& rect) {
    HWND target = nullptr;
    {
        AcquireSRWLockShared(&g_activeAppLock);
        target = g_activeApp.hwnd;
        ReleaseSRWLockShared(&g_activeAppLock);
    }
    HMENU m = CreatePopupMenu();
    if (menuIdx == 0) {
        AppendMenuW(m, MF_STRING, 101, L"New Window\tCtrl+N");
        AppendMenuW(m, MF_STRING, 102, L"Open…\tCtrl+O");
        AppendMenuW(m, MF_STRING, 103, L"Save\tCtrl+S");
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(m, MF_STRING, 104, L"Close Window\tCtrl+W");
    } else if (menuIdx == 1) {
        AppendMenuW(m, MF_STRING, 201, L"Undo\tCtrl+Z");
        AppendMenuW(m, MF_STRING, 202, L"Redo\tCtrl+Y");
        AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(m, MF_STRING, 203, L"Cut\tCtrl+X");
        AppendMenuW(m, MF_STRING, 204, L"Copy\tCtrl+C");
        AppendMenuW(m, MF_STRING, 205, L"Paste\tCtrl+V");
        AppendMenuW(m, MF_STRING, 206, L"Select All\tCtrl+A");
    } else if (menuIdx == 2) {
        AppendMenuW(m, MF_STRING, 301, L"Zoom In\tCtrl++");
        AppendMenuW(m, MF_STRING, 302, L"Zoom Out\tCtrl+-");
        AppendMenuW(m, MF_STRING, 303, L"Toggle Full Screen\tF11");
    } else if (menuIdx == 3) {
        AppendMenuW(m, MF_STRING, 401, L"Minimize\tWin+Down");
        AppendMenuW(m, MF_STRING, 402, L"Maximize / Restore\tWin+Up");
        AppendMenuW(m, MF_STRING, 403, L"Tile Left\tWin+Left");
        AppendMenuW(m, MF_STRING, 404, L"Tile Right\tWin+Right");
    } else {
        AppendMenuW(m, MF_STRING, 501, L"MAC-MASTER Settings…");
        AppendMenuW(m, MF_STRING, 502, L"Windows Task Manager");
    }

    POINT pt{static_cast<LONG>(rect.left), static_cast<LONG>(rect.bottom)};
    ClientToScreen(b->hwnd, &pt);
    SetForegroundWindow(b->hwnd);
    UINT cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, b->hwnd, nullptr);
    DestroyMenu(m);

    switch (cmd) {
        case 101: SendShortcutToActiveApp(target, MOD_CONTROL, 'N'); break;
        case 102: SendShortcutToActiveApp(target, MOD_CONTROL, 'O'); break;
        case 103: SendShortcutToActiveApp(target, MOD_CONTROL, 'S'); break;
        case 104: if (target) PostMessageW(target, WM_CLOSE, 0, 0); break;
        case 201: SendShortcutToActiveApp(target, MOD_CONTROL, 'Z'); break;
        case 202: SendShortcutToActiveApp(target, MOD_CONTROL, 'Y'); break;
        case 203: SendShortcutToActiveApp(target, MOD_CONTROL, 'X'); break;
        case 204: SendShortcutToActiveApp(target, MOD_CONTROL, 'C'); break;
        case 205: SendShortcutToActiveApp(target, MOD_CONTROL, 'V'); break;
        case 206: SendShortcutToActiveApp(target, MOD_CONTROL, 'A'); break;
        case 301: SendShortcutToActiveApp(target, MOD_CONTROL, VK_OEM_PLUS); break;
        case 302: SendShortcutToActiveApp(target, MOD_CONTROL, VK_OEM_MINUS); break;
        case 303: SendShortcutToActiveApp(target, 0, VK_F11); break;
        case 401: if (target) ShowWindow(target, SW_MINIMIZE); break;
        case 402: if (target) ShowWindow(target, IsZoomed(target) ? SW_RESTORE : SW_MAXIMIZE); break;
        case 403: SendShortcutToActiveApp(target, MOD_WIN, VK_LEFT); break;
        case 404: SendShortcutToActiveApp(target, MOD_WIN, VK_RIGHT); break;
        case 501: ToggleSettingsWindow(); break;
        case 502: ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr, SW_SHOWNORMAL); break;
    }
}

inline void ShowIslandQuickMenu(MenuBarInstance* b, const D2D1_RECT_F& rect) {
    HMENU m = CreatePopupMenu();
    DynamicIslandState isl;
    {
        AcquireSRWLockShared(&g_islandLock);
        isl = g_island;
        ReleaseSRWLockShared(&g_islandLock);
    }
    if (isl.timerRunning) {
        AppendMenuW(m, MF_STRING, 10, isl.timerPaused ? L"Resume Timer" : L"Pause Timer");
        AppendMenuW(m, MF_STRING, 11, L"Cancel Timer");
    } else {
        AppendMenuW(m, MF_STRING, 1, L"Start 5-Minute Timer");
        AppendMenuW(m, MF_STRING, 2, L"Start 25-Minute Pomodoro");
    }
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(m, MF_STRING, 20, L"Play / Pause Media");
    AppendMenuW(m, MF_STRING, 21, L"Next Track");
    AppendMenuW(m, MF_STRING, 22, L"Previous Track");

    POINT pt{static_cast<LONG>(rect.left), static_cast<LONG>(rect.bottom)};
    ClientToScreen(b->hwnd, &pt);
    SetForegroundWindow(b->hwnd);
    UINT cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, b->hwnd, nullptr);
    DestroyMenu(m);

    if (cmd == 1 || cmd == 2) {
        AcquireSRWLockExclusive(&g_islandLock);
        g_island.timerRunning = true;
        g_island.timerPaused = false;
        g_island.timerTotalSec = (cmd == 1) ? 300 : 1500;
        g_island.timerRemainingSec = g_island.timerTotalSec;
        g_island.timerLastTick = GetTickCount64();
        ReleaseSRWLockExclusive(&g_islandLock);
    } else if (cmd == 10) {
        AcquireSRWLockExclusive(&g_islandLock);
        g_island.timerPaused = !g_island.timerPaused;
        g_island.timerLastTick = GetTickCount64();
        ReleaseSRWLockExclusive(&g_islandLock);
    } else if (cmd == 11) {
        AcquireSRWLockExclusive(&g_islandLock);
        g_island.timerRunning = false;
        ReleaseSRWLockExclusive(&g_islandLock);
    } else if (cmd == 20) QueueWorkerJob(JOB_MEDIA_TOGGLE);
    else if (cmd == 21) QueueWorkerJob(JOB_MEDIA_NEXT);
    else if (cmd == 22) QueueWorkerJob(JOB_MEDIA_PREV);

    InvalidateRect(b->hwnd, nullptr, FALSE);
}

inline void ForwardTrayClickToExplorer(int itemIdx, UINT mouseMsg) {
    TrayNotifyItemWire item{};
    {
        AcquireSRWLockShared(&g_capturedTrayLock);
        if (itemIdx < 0 || static_cast<size_t>(itemIdx) >= g_capturedTrayRaw.size()) {
            ReleaseSRWLockShared(&g_capturedTrayLock);
            return;
        }
        item = g_capturedTrayRaw[itemIdx];
        ReleaseSRWLockShared(&g_capturedTrayLock);
    }
    HWND expHwnd = g_ipc.ExplorerHwnd();
    if (!expHwnd || !IsWindow(expHwnd)) return;

    POINT cur{};
    GetCursorPos(&cur);
    TrayClickWire click{};
    click.ownerHwnd = item.ownerHwnd;
    click.id = item.id;
    click.callbackMsg = item.callbackMsg;
    click.mouseMsg = mouseMsg;
    click.version = item.version;
    click.screenX = cur.x;
    click.screenY = cur.y;

    COPYDATASTRUCT cds{};
    cds.dwData = IpcHub::kCopyTrayForwardClick;
    cds.cbData = sizeof(click);
    cds.lpData = &click;
    SendMessageTimeoutW(expHwnd, WM_COPYDATA, reinterpret_cast<WPARAM>(g_toolUiMainWnd),
                        reinterpret_cast<LPARAM>(&cds), SMTO_ABORTIFHUNG, 150, nullptr);
}

inline LRESULT CALLBACK MenuBarWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MenuBarInstance* b = FindBarByHwnd(hwnd);
    switch (msg) {
        case kBarAppBarMsg:
            if (wParam == ABN_FULLSCREENAPP && b && g_cfg.menuBarHideFullscreen) {
                b->hiddenByFullscreen = (lParam != 0);
                UpdateBarAppBar(b, !b->hiddenByFullscreen);
            } else if (wParam == ABN_POSCHANGED && b) {
                UpdateBarAppBar(b, true);
            }
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hwnd, &ps);
            if (b) PaintMenuBar(b);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (!b) break;
            if (!b->trackingMouse) {
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                b->trackingMouse = true;
            }
            float mx = static_cast<float>(GET_X_LPARAM(lParam));
            float my = static_cast<float>(GET_Y_LPARAM(lParam));
            int hit = -1;
            for (int i = 0; i < static_cast<int>(b->zones.size()); i++) {
                const auto& r = b->zones[i].rect;
                if (mx >= r.left && mx <= r.right && my >= r.top && my <= r.bottom) {
                    hit = i;
                    break;
                }
            }
            if (hit != b->hoveredZone) {
                b->hoveredZone = hit;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (b) {
                b->trackingMouse = false;
                if (b->hoveredZone != -1) {
                    b->hoveredZone = -1;
                    InvalidateRect(hwnd, nullptr, FALSE);
                }
            }
            return 0;
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN: {
            if (!b) break;
            float mx = static_cast<float>(GET_X_LPARAM(lParam));
            float my = static_cast<float>(GET_Y_LPARAM(lParam));
            for (const auto& z : b->zones) {
                if (mx < z.rect.left || mx > z.rect.right || my < z.rect.top || my > z.rect.bottom) continue;
                if (z.kind == MenuBarHitZone::TrayIcon) {
                    ForwardTrayClickToExplorer(z.index, msg == WM_LBUTTONDOWN ? WM_LBUTTONDOWN : WM_RBUTTONDOWN);
                    ForwardTrayClickToExplorer(z.index, msg == WM_LBUTTONDOWN ? WM_LBUTTONUP : WM_RBUTTONUP);
                    return 0;
                }
                if (msg == WM_RBUTTONDOWN) {
                    if (z.kind == MenuBarHitZone::Logo || z.kind == MenuBarHitZone::AppTitle) {
                        ToggleSettingsWindow();
                    }
                    return 0;
                }
                switch (z.kind) {
                    case MenuBarHitZone::Logo:
                    case MenuBarHitZone::AppTitle:
                        ShowBrandSystemMenu(b, z.rect.left, z.rect.bottom);
                        break;
                    case MenuBarHitZone::AppMenu:
                        ShowGlobalAppDropdown(b, z.index, z.rect);
                        break;
                    case MenuBarHitZone::IslandToggle:
                        ShowIslandQuickMenu(b, z.rect);
                        break;
                    case MenuBarHitZone::IslandPlay:
                        QueueWorkerJob(JOB_MEDIA_TOGGLE);
                        break;
                    case MenuBarHitZone::IslandNext:
                        QueueWorkerJob(JOB_MEDIA_NEXT);
                        break;
                    case MenuBarHitZone::TrayToggle:
                        b->trayExpanded = !b->trayExpanded;
                        InvalidateRect(hwnd, nullptr, FALSE);
                        break;
                    case MenuBarHitZone::Wifi:
                    case MenuBarHitZone::Bluetooth:
                    case MenuBarHitZone::Battery:
                    case MenuBarHitZone::Volume:
                    case MenuBarHitZone::ControlCenter: {
                        POINT pt{static_cast<LONG>(z.rect.right), static_cast<LONG>(z.rect.bottom)};
                        ClientToScreen(hwnd, &pt);
                        ToggleControlCenter(hwnd, pt.x);
                        break;
                    }
                    case MenuBarHitZone::Spotlight:
                        ToggleSpotlightOverlay();
                        break;
                    case MenuBarHitZone::Clock:
                        // Open native Windows Notification Center via Win+N
                        SendShortcutToActiveApp(nullptr, MOD_WIN, 'N');
                        break;
                    default: break;
                }
                return 0;
            }
            return 0;
        }
        case WM_TIMER:
            if (wParam == kBarClockTimer && b) {
                if (b->isPrimary) {
                    bool tickChanged = false;
                    AcquireSRWLockExclusive(&g_islandLock);
                    if (g_island.timerRunning && !g_island.timerPaused) {
                        ULONGLONG now = GetTickCount64();
                        if (now - g_island.timerLastTick >= 1000) {
                            int elapsed = static_cast<int>((now - g_island.timerLastTick) / 1000);
                            g_island.timerLastTick += static_cast<ULONGLONG>(elapsed) * 1000;
                            g_island.timerRemainingSec = std::max(0, g_island.timerRemainingSec - elapsed);
                            tickChanged = true;
                            if (g_island.timerRemainingSec == 0) {
                                g_island.timerRunning = false;
                                g_island.activeKind = IslandAlertKind::Timer;
                                g_island.badgeTitle = L"Timer Finished";
                                g_island.alertExpiresAt = now + 5000;
                            }
                        }
                    }
                    if (g_island.activeKind != IslandAlertKind::None && GetTickCount64() >= g_island.alertExpiresAt) {
                        g_island.activeKind = IslandAlertKind::None;
                        tickChanged = true;
                    }
                    ReleaseSRWLockExclusive(&g_islandLock);
                    (void)tickChanged;
                }
                if (g_cfg.menuBarHideFullscreen) {
                    bool fs = IsMonitorFullscreenAppActive(b->monitor, b->monitorRect);
                    if (fs != b->hiddenByFullscreen) {
                        b->hiddenByFullscreen = fs;
                        UpdateBarAppBar(b, !fs);
                    }
                }
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_DPICHANGED:
            if (b) {
                b->dpi = HIWORD(wParam);
                b->ReleaseRenderResources();
                UpdateBarAppBar(b, true);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_DESTROY:
            if (b) {
                KillTimer(hwnd, kBarClockTimer);
                UpdateBarAppBar(b, false);
                b->ReleaseRenderResources();
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---- Control Center Flyout (Real Toggles, Sliders, Output Switcher, Per-App Mixer) ----

struct ControlCenterHit {
    enum Kind {
        None, WifiTile, WifiExpand, WifiRow, BtTile, BtExpand, DarkTile, NightTile, DndTile, SaverTile,
        BriSlider, VolSlider, VolMute, OutExpand, OutRow, MixerExpand, MixerSlider, MixerMute,
        MediaPrev, MediaPlay, MediaNext
    };
    Kind kind = None;
    int index = 0;
    D2D1_RECT_F rect{};
};

struct ControlCenterState {
    HWND hwnd = nullptr;
    bool visible = false;
    UINT dpi = 96;
    ID2D1HwndRenderTarget* rt = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    IDWriteTextFormat* fmtTitle = nullptr;
    IDWriteTextFormat* fmtBody = nullptr;
    IDWriteTextFormat* fmtSub = nullptr;

    bool expandWifi = false;
    bool expandBt = false;
    bool expandOutputs = false;
    bool expandMixer = false;

    std::vector<ControlCenterHit> hits;
    int draggingKind = 0;  // 1=brightness, 2=master vol, 3=mixer slider
    int draggingMixerIdx = -1;

    void Release() {
        SafeRelease(fmtSub);
        SafeRelease(fmtBody);
        SafeRelease(fmtTitle);
        SafeRelease(brush);
        SafeRelease(rt);
    }
};

inline ControlCenterState g_cc;

inline float ControlCenterTotalHeightDip(const SystemStatusSnapshot& st) {
    float h = 14.0f + 96.0f + 10.0f + 64.0f + 10.0f + 66.0f + 10.0f + 78.0f + 14.0f;
    if (st.mediaHasSession) h += 68.0f + 10.0f;
    if (g_cc.expandWifi) h += 28.0f + std::min<int>(5, static_cast<int>(st.wifiList.size())) * 28.0f + 8.0f;
    if (g_cc.expandBt) h += 28.0f + std::min<int>(5, static_cast<int>(st.btDevices.size())) * 26.0f + 8.0f;
    if (g_cc.expandOutputs) h += 28.0f + std::min<int>(6, static_cast<int>(st.audioOutputs.size())) * 28.0f + 8.0f;
    if (g_cc.expandMixer) h += 28.0f + std::min<int>(6, static_cast<int>(st.mixerSessions.size())) * 34.0f + 8.0f;
    return h;
}

inline void LayoutAndShowControlCenter(int anchorRightPx) {
    if (!g_cc.hwnd) return;
    SystemStatusSnapshot st;
    {
        AcquireSRWLockShared(&g_statusLock);
        st = g_status;
        ReleaseSRWLockShared(&g_statusLock);
    }
    POINT pt{anchorRightPx, 0};
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    UINT dx = 96, dy = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy);
    g_cc.dpi = dx;
    float s = dx / 96.0f;
    int wPx = static_cast<int>(std::lround(LayoutMetrics::kControlCenterWidth * s));
    int hPx = static_cast<int>(std::lround(ControlCenterTotalHeightDip(st) * s));
    int topY = mi.rcMonitor.top + MulDiv(g_cfg.menuBarHeight + 8, dx, 96);
    int leftX = std::clamp<int>(anchorRightPx - wPx, static_cast<int>(mi.rcMonitor.left + 8),
                                 static_cast<int>(mi.rcMonitor.right - wPx - 8));
    g_theme.ApplyWindowBackdrop(g_cc.hwnd, true, true);
    SetWindowPos(g_cc.hwnd, HWND_TOPMOST, leftX, topY, wPx, hPx, SWP_SHOWWINDOW);
    SetForegroundWindow(g_cc.hwnd);
    g_cc.visible = true;
    g_controlCenterOpen = true;
    QueueWorkerJob(JOB_POLL_STATUS | JOB_ENUM_NET_AUDIO | JOB_MEDIA_REFRESH);
    InvalidateRect(g_cc.hwnd, nullptr, FALSE);
}

inline void ToggleControlCenter(HWND, int anchorRightPx) {
    if (!g_cc.hwnd) return;
    if (g_cc.visible && IsWindowVisible(g_cc.hwnd)) {
        ShowWindow(g_cc.hwnd, SW_HIDE);
        g_cc.visible = false;
        g_controlCenterOpen = false;
    } else {
        LayoutAndShowControlCenter(anchorRightPx);
    }
}

inline void PaintControlCenter() {
    if (!EnsureGraphicsFactories() || !g_cc.hwnd) return;
    float s = g_cc.dpi / 96.0f;
    if (!g_cc.fmtTitle) {
        g_cc.fmtTitle = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_SEMI_BOLD, 13.0f * s);
        g_cc.fmtBody = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_MEDIUM, 12.0f * s);
        g_cc.fmtSub = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_NORMAL, 11.0f * s);
    }
    RECT rc{};
    GetClientRect(g_cc.hwnd, &rc);
    UINT wPx = static_cast<UINT>(std::max<LONG>(1, rc.right - rc.left));
    UINT hPx = static_cast<UINT>(std::max<LONG>(1, rc.bottom - rc.top));
    if (!g_cc.rt) {
        if (CreateD2dHwndRt(g_cc.hwnd, wPx, hPx, &g_cc.rt) && g_cc.rt) {
            g_cc.rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            g_cc.rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &g_cc.brush);
        }
    } else if (g_cc.rt->GetPixelSize().width != wPx || g_cc.rt->GetPixelSize().height != hPx) {
        g_cc.rt->Resize(D2D1::SizeU(wPx, hPx));
    }
    if (!g_cc.rt || !g_cc.brush) return;

    SystemStatusSnapshot st;
    {
        AcquireSRWLockShared(&g_statusLock);
        st = g_status;
        ReleaseSRWLockShared(&g_statusLock);
    }
    const ThemePalette& pal = g_theme.palette;
    float w = static_cast<float>(wPx);
    float h = static_cast<float>(hPx);
    float pad = 14.0f * s;
    float gap = 10.0f * s;
    float innerW = w - 2.0f * pad;

    g_cc.hits.clear();
    g_cc.rt->BeginDraw();
    g_cc.rt->Clear(D2D1::ColorF(0, 0, 0, 0));
    DrawLiquidGlassCard(g_cc.rt, g_cc.brush, D2D1::RectF(0, 0, w, h), LayoutMetrics::kControlCenterRadius * s, pal, true);

    float y = pad;

    // Row 1: Connectivity (Left half: Wi-Fi + BT) + Quick Toggles (Right half: Dark, Night Light, DND, Energy Saver)
    float halfW = (innerW - gap) * 0.5f;
    D2D1_RECT_F connCard = D2D1::RectF(pad, y, pad + halfW, y + 96.0f * s);
    g_cc.brush->SetColor(ToD2d(pal.controlTile));
    g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(connCard, 14.0f * s, 14.0f * s), g_cc.brush);

    auto drawConnRow = [&](D2D1_RECT_F r, bool active, PCWSTR title, const std::wstring& sub,
                           ControlCenterHit::Kind toggleK, ControlCenterHit::Kind expK) {
        D2D1_RECT_F circleR = D2D1::RectF(r.left + 8.0f * s, r.top + 8.0f * s, r.left + 38.0f * s, r.top + 38.0f * s);
        g_cc.hits.push_back({toggleK, 0, circleR});
        g_cc.hits.push_back({expK, 0, D2D1::RectF(circleR.right, r.top, r.right, r.bottom)});

        g_cc.brush->SetColor(ToD2d(active ? pal.accent : pal.selectionPill));
        g_cc.rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F((circleR.left + circleR.right) * 0.5f,
                                                         (circleR.top + circleR.bottom) * 0.5f),
                                           14.0f * s, 14.0f * s), g_cc.brush);
        g_cc.brush->SetColor(ToD2d(active ? ColorRgba::FromRgb(0xFFFFFF) : pal.textPrimary));
        if (g_cc.fmtTitle) {
            g_cc.rt->DrawText(title, static_cast<UINT32>(wcslen(title)), g_cc.fmtTitle,
                              D2D1::RectF(circleR.right + 8.0f * s, r.top + 6.0f * s, r.right - 14.0f * s, r.top + 24.0f * s), g_cc.brush);
        }
        g_cc.brush->SetColor(ToD2d(pal.textSecondary));
        if (g_cc.fmtSub) {
            g_cc.rt->DrawText(sub.c_str(), static_cast<UINT32>(sub.size()), g_cc.fmtSub,
                              D2D1::RectF(circleR.right + 8.0f * s, r.top + 22.0f * s, r.right - 14.0f * s, r.top + 40.0f * s), g_cc.brush);
        }
    };

    std::wstring wifiSub = (st.wifiState == 1) ? (st.wifiSsid.empty() ? L"On" : st.wifiSsid) :
                           (st.wifiState == 0 ? L"Off" : L"Unavailable");
    std::wstring btSub = (st.btState == 1) ? (st.btConnectedCount > 0 ? std::to_wstring(st.btConnectedCount) + L" Connected" : L"On") :
                         (st.btState == 0 ? L"Off" : L"Unavailable");
    drawConnRow(D2D1::RectF(connCard.left, connCard.top, connCard.right, connCard.top + 46.0f * s),
                st.wifiState == 1, L"Wi-Fi", wifiSub, ControlCenterHit::WifiTile, ControlCenterHit::WifiExpand);
    drawConnRow(D2D1::RectF(connCard.left, connCard.top + 48.0f * s, connCard.right, connCard.bottom),
                st.btState == 1, L"Bluetooth", btSub, ControlCenterHit::BtTile, ControlCenterHit::BtExpand);

    // 2x2 Quick Toggle Grid on Right Half
    float qx = pad + halfW + gap;
    float qTileW = (halfW - 8.0f * s) * 0.5f;
    float qTileH = (96.0f * s - 8.0f * s) * 0.5f;
    auto drawMiniToggle = [&](float tx, float ty, bool active, ColorRgba actCol, PCWSTR label, ControlCenterHit::Kind k) {
        D2D1_RECT_F tr = D2D1::RectF(tx, ty, tx + qTileW, ty + qTileH);
        g_cc.hits.push_back({k, 0, tr});
        g_cc.brush->SetColor(ToD2d(active ? actCol : pal.controlTile));
        g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(tr, 12.0f * s, 12.0f * s), g_cc.brush);
        g_cc.brush->SetColor(ToD2d(active ? ColorRgba::FromRgb(0xFFFFFF) : pal.textPrimary));
        if (g_cc.fmtSub) {
            g_cc.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            g_cc.rt->DrawText(label, static_cast<UINT32>(wcslen(label)), g_cc.fmtSub, tr, g_cc.brush);
            g_cc.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
    };
    drawMiniToggle(qx, y, st.darkMode, pal.accentPurple, L"Dark Mode", ControlCenterHit::DarkTile);
    drawMiniToggle(qx + qTileW + 8.0f * s, y, st.nightLight, pal.accentOrange, L"Night Light", ControlCenterHit::NightTile);
    drawMiniToggle(qx, y + qTileH + 8.0f * s, st.dnd, pal.accentPurple, L"Focus / DND", ControlCenterHit::DndTile);
    drawMiniToggle(qx + qTileW + 8.0f * s, y + qTileH + 8.0f * s, st.energySaver, pal.accentGreen, L"Energy Saver", ControlCenterHit::SaverTile);

    y += 96.0f * s + gap;

    // Optional Expandable Wi-Fi Network Picker
    if (g_cc.expandWifi) {
        int rows = std::min<int>(5, static_cast<int>(st.wifiList.size()));
        float eh = (28.0f + rows * 28.0f + 8.0f) * s;
        D2D1_RECT_F er = D2D1::RectF(pad, y, pad + innerW, y + eh);
        g_cc.brush->SetColor(ToD2d(pal.controlTile));
        g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(er, 14.0f * s, 14.0f * s), g_cc.brush);
        g_cc.brush->SetColor(ToD2d(pal.textPrimary));
        if (g_cc.fmtTitle) {
            g_cc.rt->DrawText(L"Wi-Fi Networks", 14, g_cc.fmtTitle,
                              D2D1::RectF(er.left + 12.0f * s, er.top + 6.0f * s, er.right - 12.0f * s, er.top + 26.0f * s), g_cc.brush);
        }
        float ry = er.top + 28.0f * s;
        for (int i = 0; i < rows; i++) {
            D2D1_RECT_F rr = D2D1::RectF(er.left + 8.0f * s, ry, er.right - 8.0f * s, ry + 26.0f * s);
            g_cc.hits.push_back({ControlCenterHit::WifiRow, i, rr});
            if (st.wifiList[i].connected) {
                g_cc.brush->SetColor(ToD2d(pal.accent, 0.22f));
                g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(rr, 8.0f * s, 8.0f * s), g_cc.brush);
            }
            g_cc.brush->SetColor(ToD2d(pal.textPrimary));
            std::wstring label = st.wifiList[i].ssid + (st.wifiList[i].connected ? L"  ✓" : L"");
            if (g_cc.fmtBody) {
                g_cc.rt->DrawText(label.c_str(), static_cast<UINT32>(label.size()), g_cc.fmtBody,
                                  D2D1::RectF(rr.left + 8.0f * s, rr.top, rr.right - 8.0f * s, rr.bottom), g_cc.brush);
            }
            ry += 28.0f * s;
        }
        y += eh + gap;
    }

    // Optional Expandable Bluetooth Device List
    if (g_cc.expandBt) {
        int rows = std::min<int>(5, static_cast<int>(st.btDevices.size()));
        float eh = (28.0f + rows * 26.0f + 8.0f) * s;
        D2D1_RECT_F er = D2D1::RectF(pad, y, pad + innerW, y + eh);
        g_cc.brush->SetColor(ToD2d(pal.controlTile));
        g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(er, 14.0f * s, 14.0f * s), g_cc.brush);
        g_cc.brush->SetColor(ToD2d(pal.textPrimary));
        if (g_cc.fmtTitle) {
            g_cc.rt->DrawText(L"Bluetooth Devices", 17, g_cc.fmtTitle,
                              D2D1::RectF(er.left + 12.0f * s, er.top + 6.0f * s, er.right - 12.0f * s, er.top + 26.0f * s), g_cc.brush);
        }
        float ry = er.top + 28.0f * s;
        for (int i = 0; i < rows; i++) {
            std::wstring lbl = st.btDevices[i].name + (st.btDevices[i].connected ? L"  • Connected" : L"");
            g_cc.brush->SetColor(ToD2d(st.btDevices[i].connected ? pal.accent : pal.textSecondary));
            if (g_cc.fmtBody) {
                g_cc.rt->DrawText(lbl.c_str(), static_cast<UINT32>(lbl.size()), g_cc.fmtBody,
                                  D2D1::RectF(er.left + 14.0f * s, ry, er.right - 12.0f * s, ry + 24.0f * s), g_cc.brush);
            }
            ry += 26.0f * s;
        }
        y += eh + gap;
    }

    // Helper: Glass Capsule Slider
    auto drawSliderCard = [&](D2D1_RECT_F card, PCWSTR title, int valuePct, bool disabled, bool muted,
                              ControlCenterHit::Kind sliderK, PCWSTR extraBtn, ControlCenterHit::Kind extraK) {
        g_cc.brush->SetColor(ToD2d(pal.controlTile));
        g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(card, 14.0f * s, 14.0f * s), g_cc.brush);

        g_cc.brush->SetColor(ToD2d(pal.textPrimary));
        if (g_cc.fmtTitle) {
            g_cc.rt->DrawText(title, static_cast<UINT32>(wcslen(title)), g_cc.fmtTitle,
                              D2D1::RectF(card.left + 12.0f * s, card.top + 6.0f * s, card.right - 90.0f * s, card.top + 24.0f * s), g_cc.brush);
        }
        if (extraBtn) {
            D2D1_RECT_F btnR = D2D1::RectF(card.right - 104.0f * s, card.top + 6.0f * s, card.right - 10.0f * s, card.top + 24.0f * s);
            g_cc.hits.push_back({extraK, 0, btnR});
            g_cc.brush->SetColor(ToD2d(pal.accent));
            if (g_cc.fmtSub) {
                g_cc.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                g_cc.rt->DrawText(extraBtn, static_cast<UINT32>(wcslen(extraBtn)), g_cc.fmtSub, btnR, g_cc.brush);
                g_cc.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
        }

        D2D1_RECT_F track = D2D1::RectF(card.left + 12.0f * s, card.top + 30.0f * s, card.right - 12.0f * s, card.top + 52.0f * s);
        if (!disabled) g_cc.hits.push_back({sliderK, 0, track});
        float r = 11.0f * s;
        g_cc.brush->SetColor(ToD2d(pal.selectionPill));
        g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(track, r, r), g_cc.brush);

        float pct = disabled ? 0.0f : (std::clamp(valuePct, 0, 100) / 100.0f);
        float fillW = std::max(r * 2.0f, (track.right - track.left) * pct);
        if (!disabled && !muted) {
            g_cc.brush->SetColor(ToD2d(ColorRgba::FromRgb(0xFFFFFF, pal.isDark ? 0.88f : 0.96f)));
            g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(track.left, track.top, track.left + fillW, track.bottom), r, r), g_cc.brush);
        }
        wchar_t pctTxt[16];
        if (disabled) swprintf_s(pctTxt, L"N/A");
        else if (muted) swprintf_s(pctTxt, L"Muted");
        else swprintf_s(pctTxt, L"%d%%", valuePct);
        g_cc.brush->SetColor(ToD2d(pal.textSecondary));
        if (g_cc.fmtSub) {
            g_cc.rt->DrawText(pctTxt, static_cast<UINT32>(wcslen(pctTxt)), g_cc.fmtSub,
                              D2D1::RectF(track.left + 10.0f * s, track.top, track.right, track.bottom), g_cc.brush);
        }
    };

    // Row 2: Display Brightness Slider
    D2D1_RECT_F briCard = D2D1::RectF(pad, y, pad + innerW, y + 64.0f * s);
    drawSliderCard(briCard, L"Display", st.brightness, st.brightness < 0, false, ControlCenterHit::BriSlider, nullptr, ControlCenterHit::None);
    y += 64.0f * s + gap;

    // Row 3: Sound Slider + Output Device & Per-App Mixer Buttons
    D2D1_RECT_F volCard = D2D1::RectF(pad, y, pad + innerW, y + 78.0f * s);
    drawSliderCard(volCard, L"Sound", st.volume, false, st.muted, ControlCenterHit::VolSlider, L"Outputs  ▾", ControlCenterHit::OutExpand);
    D2D1_RECT_F muteBtn = D2D1::RectF(volCard.left + 12.0f * s, volCard.top + 55.0f * s, volCard.left + 84.0f * s, volCard.bottom - 4.0f * s);
    D2D1_RECT_F mixBtn = D2D1::RectF(volCard.right - 110.0f * s, volCard.top + 55.0f * s, volCard.right - 10.0f * s, volCard.bottom - 4.0f * s);
    g_cc.hits.push_back({ControlCenterHit::VolMute, 0, muteBtn});
    g_cc.hits.push_back({ControlCenterHit::MixerExpand, 0, mixBtn});
    g_cc.brush->SetColor(ToD2d(st.muted ? pal.accentRed : pal.textSecondary));
    if (g_cc.fmtSub) {
        g_cc.rt->DrawText(st.muted ? L"Unmute" : L"Mute", st.muted ? 6 : 4, g_cc.fmtSub, muteBtn, g_cc.brush);
        g_cc.brush->SetColor(ToD2d(pal.accent));
        g_cc.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
        g_cc.rt->DrawText(L"App Mixer  ▾", 12, g_cc.fmtSub, mixBtn, g_cc.brush);
        g_cc.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
    }
    y += 78.0f * s + gap;

    // Optional Expandable Output Device Switcher
    if (g_cc.expandOutputs) {
        int rows = std::min<int>(6, static_cast<int>(st.audioOutputs.size()));
        float eh = (28.0f + rows * 28.0f + 8.0f) * s;
        D2D1_RECT_F er = D2D1::RectF(pad, y, pad + innerW, y + eh);
        g_cc.brush->SetColor(ToD2d(pal.controlTile));
        g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(er, 14.0f * s, 14.0f * s), g_cc.brush);
        g_cc.brush->SetColor(ToD2d(pal.textPrimary));
        if (g_cc.fmtTitle) {
            g_cc.rt->DrawText(L"Audio Output", 12, g_cc.fmtTitle,
                              D2D1::RectF(er.left + 12.0f * s, er.top + 6.0f * s, er.right - 12.0f * s, er.top + 26.0f * s), g_cc.brush);
        }
        float ry = er.top + 28.0f * s;
        for (int i = 0; i < rows; i++) {
            D2D1_RECT_F rr = D2D1::RectF(er.left + 8.0f * s, ry, er.right - 8.0f * s, ry + 26.0f * s);
            g_cc.hits.push_back({ControlCenterHit::OutRow, i, rr});
            if (st.audioOutputs[i].isDefault) {
                g_cc.brush->SetColor(ToD2d(pal.accent, 0.24f));
                g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(rr, 8.0f * s, 8.0f * s), g_cc.brush);
            }
            g_cc.brush->SetColor(ToD2d(pal.textPrimary));
            std::wstring lbl = (st.audioOutputs[i].isDefault ? L"● " : L"○ ") + st.audioOutputs[i].name;
            if (g_cc.fmtBody) {
                g_cc.rt->DrawText(lbl.c_str(), static_cast<UINT32>(lbl.size()), g_cc.fmtBody,
                                  D2D1::RectF(rr.left + 8.0f * s, rr.top, rr.right - 8.0f * s, rr.bottom), g_cc.brush);
            }
            ry += 28.0f * s;
        }
        y += eh + gap;
    }

    // Optional Expandable Per-App Mixer
    if (g_cc.expandMixer) {
        int rows = std::min<int>(6, static_cast<int>(st.mixerSessions.size()));
        float eh = (28.0f + rows * 34.0f + 8.0f) * s;
        D2D1_RECT_F er = D2D1::RectF(pad, y, pad + innerW, y + eh);
        g_cc.brush->SetColor(ToD2d(pal.controlTile));
        g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(er, 14.0f * s, 14.0f * s), g_cc.brush);
        g_cc.brush->SetColor(ToD2d(pal.textPrimary));
        if (g_cc.fmtTitle) {
            g_cc.rt->DrawText(L"Per-App Volume Mixer", 20, g_cc.fmtTitle,
                              D2D1::RectF(er.left + 12.0f * s, er.top + 6.0f * s, er.right - 12.0f * s, er.top + 26.0f * s), g_cc.brush);
        }
        float ry = er.top + 28.0f * s;
        for (int i = 0; i < rows; i++) {
            const auto& sess = st.mixerSessions[i];
            D2D1_RECT_F lblR = D2D1::RectF(er.left + 12.0f * s, ry, er.left + 128.0f * s, ry + 30.0f * s);
            D2D1_RECT_F slR = D2D1::RectF(lblR.right + 6.0f * s, ry + 8.0f * s, er.right - 36.0f * s, ry + 22.0f * s);
            D2D1_RECT_F mutR = D2D1::RectF(slR.right + 4.0f * s, ry + 4.0f * s, er.right - 8.0f * s, ry + 26.0f * s);
            g_cc.hits.push_back({ControlCenterHit::MixerSlider, i, slR});
            g_cc.hits.push_back({ControlCenterHit::MixerMute, i, mutR});

            g_cc.brush->SetColor(ToD2d(pal.textPrimary));
            if (g_cc.fmtSub) g_cc.rt->DrawText(sess.displayName.c_str(), static_cast<UINT32>(sess.displayName.size()), g_cc.fmtSub, lblR, g_cc.brush);

            g_cc.brush->SetColor(ToD2d(pal.selectionPill));
            g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(slR, 7.0f * s, 7.0f * s), g_cc.brush);
            if (!sess.muted) {
                float fw = std::max(10.0f * s, (slR.right - slR.left) * std::clamp(sess.volume, 0.0f, 1.0f));
                g_cc.brush->SetColor(ToD2d(pal.accent));
                g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(slR.left, slR.top, slR.left + fw, slR.bottom), 7.0f * s, 7.0f * s), g_cc.brush);
            }
            g_cc.brush->SetColor(ToD2d(sess.muted ? pal.accentRed : pal.textSecondary));
            if (g_cc.fmtSub) g_cc.rt->DrawText(sess.muted ? L"M" : L"•", 1, g_cc.fmtSub, mutR, g_cc.brush);
            ry += 34.0f * s;
        }
        y += eh + gap;
    }

    // Row 4: Now Playing Card (when active SMTC session exists)
    if (st.mediaHasSession) {
        D2D1_RECT_F mc = D2D1::RectF(pad, y, pad + innerW, y + 66.0f * s);
        g_cc.brush->SetColor(ToD2d(pal.controlTile));
        g_cc.rt->FillRoundedRectangle(D2D1::RoundedRect(mc, 14.0f * s, 14.0f * s), g_cc.brush);
        g_cc.brush->SetColor(ToD2d(pal.textPrimary));
        if (g_cc.fmtTitle) {
            g_cc.rt->DrawText(st.mediaTitle.c_str(), static_cast<UINT32>(st.mediaTitle.size()), g_cc.fmtTitle,
                              D2D1::RectF(mc.left + 12.0f * s, mc.top + 8.0f * s, mc.right - 104.0f * s, mc.top + 28.0f * s), g_cc.brush);
        }
        g_cc.brush->SetColor(ToD2d(pal.textSecondary));
        if (g_cc.fmtSub) {
            g_cc.rt->DrawText(st.mediaArtist.c_str(), static_cast<UINT32>(st.mediaArtist.size()), g_cc.fmtSub,
                              D2D1::RectF(mc.left + 12.0f * s, mc.top + 28.0f * s, mc.right - 104.0f * s, mc.top + 48.0f * s), g_cc.brush);
        }
        float bx = mc.right - 96.0f * s;
        D2D1_RECT_F prevR{bx, mc.top + 16.0f * s, bx + 26.0f * s, mc.top + 48.0f * s};
        D2D1_RECT_F playR{bx + 30.0f * s, mc.top + 16.0f * s, bx + 56.0f * s, mc.top + 48.0f * s};
        D2D1_RECT_F nextR{bx + 60.0f * s, mc.top + 16.0f * s, bx + 86.0f * s, mc.top + 48.0f * s};
        g_cc.hits.push_back({ControlCenterHit::MediaPrev, 0, prevR});
        g_cc.hits.push_back({ControlCenterHit::MediaPlay, 0, playR});
        g_cc.hits.push_back({ControlCenterHit::MediaNext, 0, nextR});
        g_cc.brush->SetColor(ToD2d(pal.textPrimary));
        if (g_cc.fmtTitle) {
            g_cc.fmtTitle->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            g_cc.rt->DrawText(L"⏮", 1, g_cc.fmtTitle, prevR, g_cc.brush);
            g_cc.rt->DrawText(st.mediaPlaying ? L"⏸" : L"▶", 1, g_cc.fmtTitle, playR, g_cc.brush);
            g_cc.rt->DrawText(L"⏭", 1, g_cc.fmtTitle, nextR, g_cc.brush);
            g_cc.fmtTitle->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
    }

    if (g_cc.rt->EndDraw() == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        g_cc.Release();
    }
}

inline void HandleControlCenterSliderMove(int mx) {
    auto pctForRect = [&](const D2D1_RECT_F& r) -> int {
        float t = (mx - r.left) / std::max(1.0f, r.right - r.left);
        return static_cast<int>(std::lround(std::clamp(t, 0.0f, 1.0f) * 100.0f));
    };
    if (g_cc.draggingKind == 1) {
        for (const auto& hit : g_cc.hits) {
            if (hit.kind == ControlCenterHit::BriSlider) {
                int p = pctForRect(hit.rect);
                g_wantBrightness.store(p);
                QueueWorkerJob(JOB_SET_BRIGHTNESS);
                AcquireSRWLockExclusive(&g_statusLock);
                g_status.brightness = p;
                ReleaseSRWLockExclusive(&g_statusLock);
                InvalidateRect(g_cc.hwnd, nullptr, FALSE);
                break;
            }
        }
    } else if (g_cc.draggingKind == 2) {
        for (const auto& hit : g_cc.hits) {
            if (hit.kind == ControlCenterHit::VolSlider) {
                int p = pctForRect(hit.rect);
                if (g_audioCtrl) g_audioCtrl->SetMasterVolume(p);
                AcquireSRWLockExclusive(&g_statusLock);
                g_status.volume = p;
                g_status.muted = false;
                ReleaseSRWLockExclusive(&g_statusLock);
                InvalidateRect(g_cc.hwnd, nullptr, FALSE);
                break;
            }
        }
    } else if (g_cc.draggingKind == 3 && g_cc.draggingMixerIdx >= 0) {
        for (const auto& hit : g_cc.hits) {
            if (hit.kind == ControlCenterHit::MixerSlider && hit.index == g_cc.draggingMixerIdx) {
                int p = pctForRect(hit.rect);
                std::wstring exe;
                {
                    AcquireSRWLockExclusive(&g_statusLock);
                    if (g_cc.draggingMixerIdx < static_cast<int>(g_status.mixerSessions.size())) {
                        g_status.mixerSessions[g_cc.draggingMixerIdx].volume = p / 100.0f;
                        g_status.mixerSessions[g_cc.draggingMixerIdx].muted = false;
                        exe = g_status.mixerSessions[g_cc.draggingMixerIdx].exeName;
                    }
                    ReleaseSRWLockExclusive(&g_statusLock);
                }
                if (g_audioCtrl && !exe.empty()) g_audioCtrl->SetSessionVolume(exe, p / 100.0f, false);
                InvalidateRect(g_cc.hwnd, nullptr, FALSE);
                break;
            }
        }
    }
}

inline LRESULT CALLBACK ControlCenterWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hwnd, &ps);
            PaintControlCenter();
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE && g_cc.visible) {
                ShowWindow(hwnd, SW_HIDE);
                g_cc.visible = false;
                g_controlCenterOpen = false;
                g_cc.draggingKind = 0;
            }
            return 0;
        case WM_LBUTTONDOWN: {
            int mx = GET_X_LPARAM(lParam);
            int my = GET_Y_LPARAM(lParam);
            for (const auto& hit : g_cc.hits) {
                if (mx < hit.rect.left || mx > hit.rect.right || my < hit.rect.top || my > hit.rect.bottom) continue;
                switch (hit.kind) {
                    case ControlCenterHit::WifiTile: {
                        int next = 1;
                        AcquireSRWLockShared(&g_statusLock);
                        next = (g_status.wifiState == 1) ? 0 : 1;
                        ReleaseSRWLockShared(&g_statusLock);
                        g_wantWifi.store(next);
                        QueueWorkerJob(JOB_SET_WIFI);
                        break;
                    }
                    case ControlCenterHit::WifiExpand: {
                        g_cc.expandWifi = !g_cc.expandWifi;
                        RECT wr{};
                        GetWindowRect(hwnd, &wr);
                        LayoutAndShowControlCenter(wr.right);
                        break;
                    }
                    case ControlCenterHit::WifiRow: {
                        std::wstring prof;
                        AcquireSRWLockShared(&g_statusLock);
                        if (hit.index >= 0 && hit.index < static_cast<int>(g_status.wifiList.size())) {
                            prof = g_status.wifiList[hit.index].profile;
                        }
                        ReleaseSRWLockShared(&g_statusLock);
                        ConnectWifiProfile(prof);
                        break;
                    }
                    case ControlCenterHit::BtTile: {
                        int next = 1;
                        AcquireSRWLockShared(&g_statusLock);
                        next = (g_status.btState == 1) ? 0 : 1;
                        ReleaseSRWLockShared(&g_statusLock);
                        g_wantBt.store(next);
                        QueueWorkerJob(JOB_SET_BT);
                        break;
                    }
                    case ControlCenterHit::BtExpand: {
                        g_cc.expandBt = !g_cc.expandBt;
                        RECT wr{};
                        GetWindowRect(hwnd, &wr);
                        LayoutAndShowControlCenter(wr.right);
                        break;
                    }
                    case ControlCenterHit::DarkTile: {
                        bool next = !ReadSystemDarkMode();
                        SetSystemDarkMode(next);
                        g_theme.Refresh(false);
                        for (auto* b : g_bars) InvalidateRect(b->hwnd, nullptr, FALSE);
                        QueueWorkerJob(JOB_POLL_STATUS);
                        break;
                    }
                    case ControlCenterHit::NightTile: {
                        bool next = !ReadNightLightEnabled();
                        SetNightLightEnabled(next);
                        QueueWorkerJob(JOB_POLL_STATUS);
                        break;
                    }
                    case ControlCenterHit::DndTile: {
                        bool next = !ReadDndEnabled();
                        SetDndEnabled(next);
                        QueueWorkerJob(JOB_POLL_STATUS);
                        break;
                    }
                    case ControlCenterHit::SaverTile: {
                        bool next = !ReadEnergySaverEnabled();
                        SetEnergySaverEnabled(next);
                        QueueWorkerJob(JOB_POLL_STATUS);
                        break;
                    }
                    case ControlCenterHit::BriSlider:
                        g_cc.draggingKind = 1;
                        SetCapture(hwnd);
                        HandleControlCenterSliderMove(mx);
                        break;
                    case ControlCenterHit::VolSlider:
                        g_cc.draggingKind = 2;
                        SetCapture(hwnd);
                        HandleControlCenterSliderMove(mx);
                        break;
                    case ControlCenterHit::VolMute:
                        if (g_audioCtrl) g_audioCtrl->ToggleMute();
                        break;
                    case ControlCenterHit::OutExpand: {
                        g_cc.expandOutputs = !g_cc.expandOutputs;
                        RECT wr{};
                        GetWindowRect(hwnd, &wr);
                        LayoutAndShowControlCenter(wr.right);
                        break;
                    }
                    case ControlCenterHit::OutRow: {
                        std::wstring devId;
                        AcquireSRWLockShared(&g_statusLock);
                        if (hit.index >= 0 && hit.index < static_cast<int>(g_status.audioOutputs.size())) {
                            devId = g_status.audioOutputs[hit.index].id;
                        }
                        ReleaseSRWLockShared(&g_statusLock);
                        if (!devId.empty()) {
                            CoreAudioController::SetDefaultOutputDevice(devId);
                            QueueWorkerJob(JOB_ENUM_NET_AUDIO);
                        }
                        break;
                    }
                    case ControlCenterHit::MixerExpand: {
                        g_cc.expandMixer = !g_cc.expandMixer;
                        RECT wr{};
                        GetWindowRect(hwnd, &wr);
                        LayoutAndShowControlCenter(wr.right);
                        break;
                    }
                    case ControlCenterHit::MixerSlider:
                        g_cc.draggingKind = 3;
                        g_cc.draggingMixerIdx = hit.index;
                        SetCapture(hwnd);
                        HandleControlCenterSliderMove(mx);
                        break;
                    case ControlCenterHit::MixerMute: {
                        std::wstring exe;
                        AcquireSRWLockShared(&g_statusLock);
                        if (hit.index >= 0 && hit.index < static_cast<int>(g_status.mixerSessions.size())) {
                            exe = g_status.mixerSessions[hit.index].exeName;
                        }
                        ReleaseSRWLockShared(&g_statusLock);
                        if (g_audioCtrl && !exe.empty()) {
                            g_audioCtrl->SetSessionVolume(exe, 0.0f, true);
                            QueueWorkerJob(JOB_ENUM_NET_AUDIO);
                        }
                        break;
                    }
                    case ControlCenterHit::MediaPrev: QueueWorkerJob(JOB_MEDIA_PREV); break;
                    case ControlCenterHit::MediaPlay: QueueWorkerJob(JOB_MEDIA_TOGGLE); break;
                    case ControlCenterHit::MediaNext: QueueWorkerJob(JOB_MEDIA_NEXT); break;
                    default: break;
                }
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            return 0;
        }
        case WM_MOUSEMOVE:
            if (g_cc.draggingKind != 0) HandleControlCenterSliderMove(GET_X_LPARAM(lParam));
            return 0;
        case WM_LBUTTONUP:
            if (g_cc.draggingKind != 0) {
                g_cc.draggingKind = 0;
                ReleaseCapture();
            }
            return 0;
        case WM_DESTROY:
            g_cc.Release();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---- Liquid Glass OSD Pill (Volume / Brightness / Caps Lock) ----

struct OsdState {
    HWND hwnd = nullptr;
    bool visible = false;
    int kind = 0;  // 0=volume, 1=brightness, 2=capslock
    int value = 0;
    bool muted = false;
    std::wstring customLabel;
    ULONGLONG expiresAt = 0;
    SpringState reveal{};
    SpringState level{};

    ID2D1HwndRenderTarget* rt = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    IDWriteTextFormat* fmt = nullptr;

    void Release() {
        SafeRelease(fmt);
        SafeRelease(brush);
        SafeRelease(rt);
    }
};

inline OsdState g_osd;
inline constexpr UINT_PTR kOsdAnimTimer = 10;

inline void TriggerOsd(int kind, int value, bool muted, const std::wstring& label) {
    if (!g_cfg.osdEnabled || !g_osd.hwnd) return;
    if (kind == 0 && !g_cfg.osdShowVolume) return;
    if (kind == 1 && !g_cfg.osdShowBrightness) return;
    if (kind == 2 && !g_cfg.osdShowCapsLock) return;

    g_osd.kind = kind;
    g_osd.value = std::clamp(value, 0, 100);
    g_osd.muted = muted;
    g_osd.customLabel = label;
    g_osd.expiresAt = GetTickCount64() + 1450;
    g_osd.reveal.target = 1.0f;
    g_osd.level.target = g_osd.value / 100.0f;

    if (!g_osd.visible) {
        HMONITOR mon = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi{sizeof(mi)};
        GetMonitorInfoW(mon, &mi);
        UINT dx = 96, dy = 96;
        GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy);
        float s = dx / 96.0f;
        int wPx = static_cast<int>(std::lround(LayoutMetrics::kOsdWidth * s));
        int hPx = static_cast<int>(std::lround(LayoutMetrics::kOsdHeight * s));
        int x = mi.rcMonitor.left + ((mi.rcMonitor.right - mi.rcMonitor.left) - wPx) / 2;
        int y = mi.rcMonitor.bottom - MulDiv(g_cfg.osdBottomOffset, dx, 96) - hPx;

        g_theme.ApplyWindowBackdrop(g_osd.hwnd, true, true);
        SetWindowPos(g_osd.hwnd, HWND_TOPMOST, x, y, wPx, hPx, SWP_NOACTIVATE | SWP_SHOWWINDOW);
        g_osd.visible = true;
    }
    SetTimer(g_osd.hwnd, kOsdAnimTimer, 16, nullptr);
    InvalidateRect(g_osd.hwnd, nullptr, FALSE);
}

inline void PaintOsd() {
    if (!EnsureGraphicsFactories() || !g_osd.hwnd) return;
    RECT rc{};
    GetClientRect(g_osd.hwnd, &rc);
    UINT wPx = static_cast<UINT>(std::max<LONG>(1, rc.right - rc.left));
    UINT hPx = static_cast<UINT>(std::max<LONG>(1, rc.bottom - rc.top));
    if (!g_osd.rt) {
        if (CreateD2dHwndRt(g_osd.hwnd, wPx, hPx, &g_osd.rt) && g_osd.rt) {
            g_osd.rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            g_osd.rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &g_osd.brush);
        }
    } else if (g_osd.rt->GetPixelSize().width != wPx || g_osd.rt->GetPixelSize().height != hPx) {
        g_osd.rt->Resize(D2D1::SizeU(wPx, hPx));
    }
    if (!g_osd.fmt) g_osd.fmt = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_SEMI_BOLD, 12.5f);
    if (!g_osd.rt || !g_osd.brush) return;

    float w = static_cast<float>(wPx);
    float h = static_cast<float>(hPx);
    float alpha = std::clamp(g_osd.reveal.value, 0.0f, 1.0f);
    const ThemePalette& pal = g_theme.palette;

    g_osd.rt->BeginDraw();
    g_osd.rt->Clear(D2D1::ColorF(0, 0, 0, 0));
    DrawLiquidGlassCard(g_osd.rt, g_osd.brush, D2D1::RectF(0, 0, w, h), h * 0.5f, pal, true, alpha);

    if (g_osd.kind == 2) {
        g_osd.brush->SetColor(ToD2d(pal.textPrimary, alpha));
        if (g_osd.fmt) {
            g_osd.fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            g_osd.rt->DrawText(g_osd.customLabel.c_str(), static_cast<UINT32>(g_osd.customLabel.size()),
                               g_osd.fmt, D2D1::RectF(10, 0, w - 10, h), g_osd.brush);
            g_osd.fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
    } else {
        PCWSTR label = (g_osd.kind == 0) ? (g_osd.muted ? L"Muted" : L"Vol") : L"Bri";
        g_osd.brush->SetColor(ToD2d(pal.textPrimary, alpha));
        if (g_osd.fmt) {
            g_osd.rt->DrawText(label, static_cast<UINT32>(wcslen(label)), g_osd.fmt,
                               D2D1::RectF(16.0f, 0, 56.0f, h), g_osd.brush);
        }
        D2D1_RECT_F tr = D2D1::RectF(56.0f, h * 0.5f - 3.0f, w - 48.0f, h * 0.5f + 3.0f);
        g_osd.brush->SetColor(ToD2d(pal.selectionPill, alpha));
        g_osd.rt->FillRoundedRectangle(D2D1::RoundedRect(tr, 3.0f, 3.0f), g_osd.brush);
        if (!g_osd.muted) {
            float fw = (tr.right - tr.left) * std::clamp(g_osd.level.value, 0.0f, 1.0f);
            g_osd.brush->SetColor(ToD2d(pal.accent, alpha));
            g_osd.rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(tr.left, tr.top, tr.left + fw, tr.bottom), 3.0f, 3.0f), g_osd.brush);
        }
        wchar_t num[12];
        swprintf_s(num, L"%d%%", g_osd.value);
        g_osd.brush->SetColor(ToD2d(pal.textSecondary, alpha));
        if (g_osd.fmt) {
            g_osd.fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
            g_osd.rt->DrawText(num, static_cast<UINT32>(wcslen(num)), g_osd.fmt,
                               D2D1::RectF(w - 46.0f, 0, w - 14.0f, h), g_osd.brush);
            g_osd.fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
    }

    if (g_osd.rt->EndDraw() == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        g_osd.Release();
    }
}

inline LRESULT CALLBACK OsdWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND: return 1;
        case WM_APP_AUDIO_CHANGED:
            TriggerOsd(0, static_cast<int>(wParam), lParam != 0, L"");
            return 0;
        case WM_APP_CAPS_CHANGED: {
            bool on = (GetKeyState(VK_CAPITAL) & 1) != 0;
            TriggerOsd(2, on ? 100 : 0, false, on ? L"Caps Lock On" : L"Caps Lock Off");
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hwnd, &ps);
            PaintOsd();
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_TIMER:
            if (wParam == kOsdAnimTimer) {
                ULONGLONG now = GetTickCount64();
                if (now >= g_osd.expiresAt) g_osd.reveal.target = 0.0f;
                g_osd.reveal.Step(0.016f, 0.28f, 0.85f);
                g_osd.level.Step(0.016f, 0.24f, 0.78f);
                InvalidateRect(hwnd, nullptr, FALSE);
                if (g_osd.reveal.target == 0.0f && g_osd.reveal.IsSettled(0.02f)) {
                    KillTimer(hwnd, kOsdAnimTimer);
                    ShowWindow(hwnd, SW_HIDE);
                    g_osd.visible = false;
                } else if (g_osd.reveal.target == 1.0f && g_osd.reveal.IsSettled() && g_osd.level.IsSettled() &&
                           now + 20 < g_osd.expiresAt) {
                    // Nothing changing until expiry; still wait cleanly without heavy painting
                }
            }
            return 0;
        case WM_DESTROY:
            KillTimer(hwnd, kOsdAnimTimer);
            g_osd.Release();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---- About This PC & Force Quit Glass Dialogs ----

inline void ShowAboutPcWindow() {
    OSVERSIONINFOEXW osv{sizeof(osv)};
    using RtlGetVer_t = LONG(WINAPI*)(OSVERSIONINFOEXW*);
    if (auto fn = reinterpret_cast<RtlGetVer_t>(reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion")))) {
        fn(&osv);
    }
    MEMORYSTATUSEX mem{sizeof(mem)};
    GlobalMemoryStatusEx(&mem);
    SYSTEM_INFO si{};
    GetNativeSystemInfo(&si);
    double ramGb = static_cast<double>(mem.ullTotalPhys) / (1024.0 * 1024.0 * 1024.0);
    wchar_t cpuName[128] = L"x64 Processor";
    DWORD cpuSz = sizeof(cpuName);
    RegGetValueW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0", L"ProcessorNameString",
                 RRF_RT_REG_SZ, nullptr, cpuName, &cpuSz);

    wchar_t msg[512];
    swprintf_s(msg,
               L"MAC-MASTER Desktop Suite v1.0.0\n\n"
               L"Processor: %s (%u cores)\n"
               L"Memory: %.1f GB\n"
               L"Windows Build: %lu.%lu.%lu",
               cpuName, static_cast<unsigned>(si.dwNumberOfProcessors), ramGb,
               static_cast<unsigned long>(osv.dwMajorVersion),
               static_cast<unsigned long>(osv.dwMinorVersion),
               static_cast<unsigned long>(osv.dwBuildNumber));
    MessageBoxW(nullptr, msg, L"About This PC", MB_OK | MB_ICONINFORMATION | MB_TOPMOST);
}

inline void ShowForceQuitWindow() {
    struct AppWin { HWND hwnd; DWORD pid; std::wstring title; };
    std::vector<AppWin> apps;
    EnumWindows([](HWND w, LPARAM lp) -> BOOL {
        if (!IsWindowVisible(w) || GetWindow(w, GW_OWNER)) return TRUE;
        LONG_PTR ex = GetWindowLongPtrW(w, GWL_EXSTYLE);
        if (ex & WS_EX_TOOLWINDOW) return TRUE;
        wchar_t title[128]{};
        if (GetWindowTextW(w, title, ARRAYSIZE(title)) <= 0) return TRUE;
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        if (pid == GetCurrentProcessId()) return TRUE;
        auto* v = reinterpret_cast<std::vector<AppWin>*>(lp);
        v->push_back({w, pid, std::wstring(title) + L" (" + GetProcessBaseName(pid) + L")"});
        return TRUE;
    }, reinterpret_cast<LPARAM>(&apps));

    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING | MF_DISABLED, 0, L"Force Quit Application (Click to Terminate)");
    AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
    for (size_t i = 0; i < apps.size() && i < 20; i++) {
        AppendMenuW(m, MF_STRING, 100 + static_cast<UINT>(i), apps[i].title.c_str());
    }
    POINT pt{};
    GetCursorPos(&pt);
    HWND owner = g_toolUiMainWnd;
    SetForegroundWindow(owner);
    UINT cmd = TrackPopupMenu(m, TPM_RETURNCMD, pt.x, pt.y, 0, owner, nullptr);
    DestroyMenu(m);
    if (cmd >= 100 && cmd - 100 < apps.size()) {
        DWORD pid = apps[cmd - 100].pid;
        HANDLE hp = OpenProcess(PROCESS_TERMINATE, FALSE, pid);
        if (hp) {
            TerminateProcess(hp, 1);
            CloseHandle(hp);
        }
    }
}

// ---- Live Settings Window (Sidebar + Search + Live Reload + JSON Export/Import) ----

struct SettingsRow {
    int section = 0;  // 0=Appearance, 1=Menu Bar, 2=Dock, 3=OSD, 4=Spotlight, 5=Notifications, 6=Backup
    enum Kind { Header, Toggle, Slider, Choice, Action };
    Kind kind = Toggle;
    PCWSTR title = L"";
    PCWSTR subtitle = L"";
    PCWSTR ovrKey = L"";
    int minVal = 0;
    int maxVal = 100;
    int actionId = 0;
};

struct SettingsHit {
    int rowIdx = -1;
    D2D1_RECT_F rect{};
    D2D1_RECT_F controlRect{};
};

struct SettingsWndState {
    HWND hwnd = nullptr;
    HWND searchEdit = nullptr;
    bool visible = false;
    UINT dpi = 96;
    int activeCategory = 0;
    std::wstring searchFilter;
    int scrollY = 0;
    int maxScrollY = 0;

    ID2D1HwndRenderTarget* rt = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    IDWriteTextFormat* fmtHead = nullptr;
    IDWriteTextFormat* fmtTitle = nullptr;
    IDWriteTextFormat* fmtSub = nullptr;

    std::vector<D2D1_RECT_F> sidebarRects;
    std::vector<SettingsHit> rowHits;
    int draggingRow = -1;

    void Release() {
        SafeRelease(fmtSub);
        SafeRelease(fmtTitle);
        SafeRelease(fmtHead);
        SafeRelease(brush);
        SafeRelease(rt);
    }
};

inline SettingsWndState g_setWnd;

inline const std::vector<SettingsRow>& GetSettingsSchema() {
    static const std::vector<SettingsRow> rows = {
        {0, SettingsRow::Header, L"Appearance & Liquid Glass", L"Theme mode, adaptive tinting, and accent colors", L"", 0, 0, 0},
        {0, SettingsRow::Choice, L"Theme Mode", L"Cycle Auto -> Light -> Dark -> OLED", L"ovr.themeMode", 0, 3, 1},
        {0, SettingsRow::Toggle, L"Live Wallpaper-Adaptive Tinting", L"Samples desktop wallpaper on change only", L"ovr.adaptiveTint", 0, 1, 0},
        {0, SettingsRow::Toggle, L"Blend Windows Accent Color", L"Mixes system accent into Apple glass highlights", L"ovr.systemAccent", 0, 1, 0},

        {1, SettingsRow::Header, L"Top Menu Bar & Dynamic Island", L"Menu Bar sizing, global menus, and media island", L"", 0, 0, 0},
        {1, SettingsRow::Toggle, L"Enable Top Menu Bar", L"macOS top bar + AppBar workspace reservation", L"ovr.menuBar.enabled", 0, 1, 0},
        {1, SettingsRow::Slider, L"Menu Bar Height (px)", L"22px to 42px", L"ovr.menuBar.height", 22, 42, 0},
        {1, SettingsRow::Toggle, L"Show on All Monitors", L"Creates bar on secondary displays", L"ovr.menuBar.allMon", 0, 1, 0},
        {1, SettingsRow::Toggle, L"Auto-Hide on Fullscreen", L"Hides cleanly during fullscreen video/games", L"ovr.menuBar.hideFs", 0, 1, 0},
        {1, SettingsRow::Toggle, L"Active App Global Menus", L"File / Edit / View / Window / Help", L"ovr.menuBar.globalMenu", 0, 1, 0},
        {1, SettingsRow::Toggle, L"Dynamic Island Pill", L"Media, Downloads, Clipboard, Battery, Timer", L"ovr.menuBar.island", 0, 1, 0},
        {1, SettingsRow::Toggle, L"24-Hour Clock", L"Use 24-hour time format", L"ovr.menuBar.clock24", 0, 1, 0},
        {1, SettingsRow::Toggle, L"Show Clock Seconds", L"Include seconds in Menu Bar clock", L"ovr.menuBar.clockSec", 0, 1, 0},

        {2, SettingsRow::Header, L"macOS Dock (Native Taskbar Transform)", L"Floating frosted glass dock, magnification, smart auto-hide", L"", 0, 0, 0},
        {2, SettingsRow::Toggle, L"Enable macOS Dock", L"Transform Windows 11 taskbar into centered floating dock", L"ovr.dock.enabled", 0, 1, 0},
        {2, SettingsRow::Slider, L"Icon Size (px)", L"Base icon dimensions", L"ovr.dock.iconSize", 28, 72, 0},
        {2, SettingsRow::Slider, L"Hover Magnification (%)", L"Parabolic zoom peak on hover", L"ovr.dock.mag", 100, 210, 0},
        {2, SettingsRow::Slider, L"Dock Corner Radius (px)", L"Rounded pill corner curvature", L"ovr.dock.radius", 0, 32, 0},
        {2, SettingsRow::Toggle, L"Smart-Hide When Maximized", L"Auto-hides dock when active window overlaps", L"ovr.dock.smartHide", 0, 1, 0},
        {2, SettingsRow::Toggle, L"Always Auto-Hide Dock", L"Keep dock hidden until pointer touches bottom", L"ovr.dock.autoHide", 0, 1, 0},
        {2, SettingsRow::Toggle, L"Bounce on App Launch", L"Play spring launch bounce for new windows", L"ovr.dock.bounce", 0, 1, 0},
        {2, SettingsRow::Toggle, L"Hide Stock Taskbar Tray", L"Relocate tray icons into Top Menu Bar", L"ovr.dock.hideTray", 0, 1, 0},

        {3, SettingsRow::Header, L"OSD Pill", L"Liquid Glass HUD for Volume, Brightness & Caps Lock", L"", 0, 0, 0},
        {3, SettingsRow::Toggle, L"Enable OSD Pill", L"Suppress native Windows OSD and show Liquid Glass pill", L"ovr.osd.enabled", 0, 1, 0},
        {3, SettingsRow::Toggle, L"Volume OSD", L"Reacts to all audio device/mixer changes", L"ovr.osd.vol", 0, 1, 0},
        {3, SettingsRow::Toggle, L"Brightness OSD", L"Show pill when display brightness changes", L"ovr.osd.bri", 0, 1, 0},
        {3, SettingsRow::Toggle, L"Caps Lock OSD", L"Show Caps Lock state pill", L"ovr.osd.caps", 0, 1, 0},
        {3, SettingsRow::Slider, L"Bottom Offset (px)", L"Distance above screen bottom", L"ovr.osd.offset", 24, 240, 0},

        {4, SettingsRow::Header, L"Spotlight & Launchpad", L"Global launcher hotkey and full-screen app grid", L"", 0, 0, 0},
        {4, SettingsRow::Toggle, L"Enable Spotlight & Launchpad", L"Enable Alt+Space Spotlight and Launchpad overlay", L"ovr.spot.enabled", 0, 1, 0},
        {4, SettingsRow::Toggle, L"Override Start Menu with Launchpad", L"Intercept Start trigger inside StartMenuExperienceHost", L"ovr.spot.start", 0, 1, 0},

        {5, SettingsRow::Header, L"Notifications", L"Top-right placement and frosted glass toast restyling", L"", 0, 0, 0},
        {5, SettingsRow::Toggle, L"Pin Toasts to Top-Right", L"Places Windows notifications beneath Menu Bar", L"ovr.notif.enabled", 0, 1, 0},
        {5, SettingsRow::Toggle, L"Frosted Glass Toast Cards", L"Applies Liquid Glass corner radius & translucency", L"ovr.notif.restyle", 0, 1, 0},
        {5, SettingsRow::Slider, L"Right Margin (px)", L"Inset from right monitor edge", L"ovr.notif.right", 0, 64, 0},

        {6, SettingsRow::Header, L"Backup & Configuration", L"Live JSON configuration export and import", L"", 0, 0, 0},
        {6, SettingsRow::Action, L"Export Config to JSON…", L"Save all MAC-MASTER settings to a portable .json file", L"", 0, 0, 101},
        {6, SettingsRow::Action, L"Import Config from JSON…", L"Load and apply settings live without restarting", L"", 0, 0, 102},
    };
    return rows;
}

inline void BroadcastLiveReload() {
    LoadConfig(g_cfg);
    g_theme.Refresh(true);

    if (g_toolUiMainWnd && IsWindow(g_toolUiMainWnd)) {
        PostMessageW(g_toolUiMainWnd, g_ipc.msgReload, 0, 0);
    }
    if (HWND exp = g_ipc.ExplorerHwnd(); exp && IsWindow(exp)) {
        PostMessageW(exp, g_ipc.msgReload, 0, 0);
    }
    // Notify ShellExperienceHost notification windows if present
    EnumWindows([](HWND w, LPARAM lp) -> BOOL {
        wchar_t cls[64]{};
        if (GetClassNameW(w, cls, ARRAYSIZE(cls)) > 0 && wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
            DWORD pid = 0;
            GetWindowThreadProcessId(w, &pid);
            if (_wcsicmp(GetProcessBaseName(pid).c_str(), L"ShellExperienceHost.exe") == 0) {
                PostMessageW(w, static_cast<UINT>(lp), 0, 0);
            }
        }
        return TRUE;
    }, static_cast<LPARAM>(g_ipc.msgNotifSync));
}

inline void DoSettingsExportImport(bool isExport) {
    IFileDialog* dlg = nullptr;
    if (FAILED(CoCreateInstance(isExport ? CLSID_FileSaveDialog : CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
                                isExport ? IID_IFileSaveDialog : IID_IFileOpenDialog,
                                reinterpret_cast<void**>(&dlg))) || !dlg) {
        return;
    }
    COMDLG_FILTERSPEC spec[] = {{L"MAC-MASTER JSON Config (*.json)", L"*.json"}};
    dlg->SetFileTypes(1, spec);
    dlg->SetDefaultExtension(L"json");
    if (isExport) dlg->SetFileName(L"mac-master-config.json");
    dlg->SetTitle(isExport ? L"Export MAC-MASTER Configuration" : L"Import MAC-MASTER Configuration");
    std::wstring path;
    if (SUCCEEDED(dlg->Show(g_setWnd.hwnd))) {
        IShellItem* item = nullptr;
        if (SUCCEEDED(dlg->GetResult(&item)) && item) {
            PWSTR p = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &p)) && p) {
                path = p;
                CoTaskMemFree(p);
            }
            item->Release();
        }
    }
    dlg->Release();
    if (path.empty()) return;

    if (isExport) {
        std::string json = ExportConfigJson(g_cfg);
        HANDLE f = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (f != INVALID_HANDLE_VALUE) {
            DWORD wrote = 0;
            WriteFile(f, json.data(), static_cast<DWORD>(json.size()), &wrote, nullptr);
            CloseHandle(f);
            TriggerIslandAlert(IslandAlertKind::Clipboard, L"Config Exported", L"Saved JSON settings", 3000);
        }
    } else {
        HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
        if (f != INVALID_HANDLE_VALUE) {
            LARGE_INTEGER sz{};
            std::string json;
            if (GetFileSizeEx(f, &sz) && sz.QuadPart > 0 && sz.QuadPart < 1024 * 1024) {
                json.resize(static_cast<size_t>(sz.QuadPart));
                DWORD got = 0;
                if (ReadFile(f, json.data(), static_cast<DWORD>(json.size()), &got, nullptr)) {
                    json.resize(got);
                } else {
                    json.clear();
                }
            }
            CloseHandle(f);
            if (ImportConfigJson(json)) {
                BroadcastLiveReload();
                InvalidateRect(g_setWnd.hwnd, nullptr, FALSE);
                TriggerIslandAlert(IslandAlertKind::Clipboard, L"Config Imported", L"Applied live settings", 3000);
            } else {
                MessageBoxW(g_setWnd.hwnd, L"Invalid MAC-MASTER JSON config file.", L"Import Failed", MB_OK | MB_ICONWARNING);
            }
        }
    }
}

inline int ReadRowInt(const SettingsRow& r) {
    if (r.actionId == 1) {
        return static_cast<int>(g_cfg.themeMode);
    }
    if (wcscmp(r.ovrKey, L"ovr.adaptiveTint") == 0) return g_cfg.adaptiveWallpaperTint ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.systemAccent") == 0) return g_cfg.useSystemAccent ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.menuBar.enabled") == 0) return g_cfg.menuBarEnabled ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.menuBar.height") == 0) return g_cfg.menuBarHeight;
    if (wcscmp(r.ovrKey, L"ovr.menuBar.allMon") == 0) return g_cfg.menuBarAllMonitors ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.menuBar.hideFs") == 0) return g_cfg.menuBarHideFullscreen ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.menuBar.globalMenu") == 0) return g_cfg.menuBarGlobalMenu ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.menuBar.island") == 0) return g_cfg.menuBarDynamicIsland ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.menuBar.clock24") == 0) return g_cfg.clock24Hour ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.menuBar.clockSec") == 0) return g_cfg.clockShowSeconds ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.dock.enabled") == 0) return g_cfg.dockEnabled ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.dock.iconSize") == 0) return g_cfg.dockIconSize;
    if (wcscmp(r.ovrKey, L"ovr.dock.mag") == 0) return g_cfg.dockMagnification;
    if (wcscmp(r.ovrKey, L"ovr.dock.radius") == 0) return g_cfg.dockCornerRadius;
    if (wcscmp(r.ovrKey, L"ovr.dock.smartHide") == 0) return g_cfg.dockSmartHideMax ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.dock.autoHide") == 0) return g_cfg.dockAutoHide ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.dock.bounce") == 0) return g_cfg.dockBounceLaunch ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.dock.hideTray") == 0) return g_cfg.dockHideTaskbarTray ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.osd.enabled") == 0) return g_cfg.osdEnabled ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.osd.vol") == 0) return g_cfg.osdShowVolume ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.osd.bri") == 0) return g_cfg.osdShowBrightness ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.osd.caps") == 0) return g_cfg.osdShowCapsLock ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.osd.offset") == 0) return g_cfg.osdBottomOffset;
    if (wcscmp(r.ovrKey, L"ovr.spot.enabled") == 0) return g_cfg.spotlightEnabled ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.spot.start") == 0) return g_cfg.launchpadOverrideStart ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.notif.enabled") == 0) return g_cfg.notificationsEnabled ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.notif.restyle") == 0) return g_cfg.notificationsRestyle ? 1 : 0;
    if (wcscmp(r.ovrKey, L"ovr.notif.right") == 0) return g_cfg.notificationsRightMargin;
    return 0;
}

inline void PaintSettingsWindow() {
    if (!EnsureGraphicsFactories() || !g_setWnd.hwnd) return;
    float s = g_setWnd.dpi / 96.0f;
    if (!g_setWnd.fmtHead) {
        g_setWnd.fmtHead = CreateTextFmt(L"Segoe UI Variable Display", DWRITE_FONT_WEIGHT_BOLD, 19.0f * s);
        g_setWnd.fmtTitle = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_SEMI_BOLD, 13.5f * s);
        g_setWnd.fmtSub = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_NORMAL, 11.5f * s);
    }
    RECT rc{};
    GetClientRect(g_setWnd.hwnd, &rc);
    UINT wPx = static_cast<UINT>(std::max<LONG>(1, rc.right - rc.left));
    UINT hPx = static_cast<UINT>(std::max<LONG>(1, rc.bottom - rc.top));
    if (!g_setWnd.rt) {
        auto props = D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_DEFAULT,
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
        auto hprops = D2D1::HwndRenderTargetProperties(g_setWnd.hwnd, D2D1::SizeU(wPx, hPx));
        if (SUCCEEDED(g_d2dFactory->CreateHwndRenderTarget(props, hprops, &g_setWnd.rt)) && g_setWnd.rt) {
            g_setWnd.rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            g_setWnd.rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &g_setWnd.brush);
        }
    } else if (g_setWnd.rt->GetPixelSize().width != wPx || g_setWnd.rt->GetPixelSize().height != hPx) {
        g_setWnd.rt->Resize(D2D1::SizeU(wPx, hPx));
    }
    if (!g_setWnd.rt || !g_setWnd.brush) return;

    const ThemePalette& pal = g_theme.palette;
    float w = static_cast<float>(wPx);
    float h = static_cast<float>(hPx);
    float sideW = 220.0f * s;

    g_setWnd.sidebarRects.clear();
    g_setWnd.rowHits.clear();
    g_setWnd.rt->BeginDraw();
    g_setWnd.rt->Clear(ToD2d(pal.surfaceBase));

    // Left Sidebar backdrop
    g_setWnd.brush->SetColor(ToD2d(pal.surfaceElevated, 0.55f));
    g_setWnd.rt->FillRectangle(D2D1::RectF(0, 0, sideW, h), g_setWnd.brush);
    g_setWnd.brush->SetColor(ToD2d(pal.borderInner));
    g_setWnd.rt->FillRectangle(D2D1::RectF(sideW - 1.0f, 0, sideW, h), g_setWnd.brush);

    static const PCWSTR kCats[] = {
        L"Appearance", L"Menu Bar & Island", L"Dock", L"OSD Pill",
        L"Spotlight & Launchpad", L"Notifications", L"Backup & Config"
    };
    float sy = 56.0f * s;
    for (int i = 0; i < static_cast<int>(ARRAYSIZE(kCats)); i++) {
        D2D1_RECT_F sr = D2D1::RectF(12.0f * s, sy, sideW - 12.0f * s, sy + 34.0f * s);
        g_setWnd.sidebarRects.push_back(sr);
        if (g_setWnd.activeCategory == i && g_setWnd.searchFilter.empty()) {
            g_setWnd.brush->SetColor(ToD2d(pal.accent));
            g_setWnd.rt->FillRoundedRectangle(D2D1::RoundedRect(sr, 9.0f * s, 9.0f * s), g_setWnd.brush);
            g_setWnd.brush->SetColor(D2D1::ColorF(1, 1, 1, 1));
        } else {
            g_setWnd.brush->SetColor(ToD2d(pal.textPrimary));
        }
        if (g_setWnd.fmtTitle) {
            g_setWnd.rt->DrawText(kCats[i], static_cast<UINT32>(wcslen(kCats[i])), g_setWnd.fmtTitle,
                                  D2D1::RectF(sr.left + 12.0f * s, sr.top, sr.right - 8.0f * s, sr.bottom), g_setWnd.brush);
        }
        sy += 38.0f * s;
    }

    // Right Content Area (clipped)
    const auto& schema = GetSettingsSchema();
    std::wstring q = ToLower(g_setWnd.searchFilter);
    float cx = sideW + 24.0f * s;
    float cw = w - cx - 24.0f * s;
    float cy = 22.0f * s - static_cast<float>(g_setWnd.scrollY);
    float totalContentH = 22.0f * s;

    g_setWnd.rt->PushAxisAlignedClip(D2D1::RectF(sideW, 0, w, h), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    for (int idx = 0; idx < static_cast<int>(schema.size()); idx++) {
        const auto& row = schema[idx];
        if (q.empty()) {
            if (row.section != g_setWnd.activeCategory) continue;
        } else {
            if (row.kind == SettingsRow::Header) continue;
            if (ToLower(row.title).find(q) == std::wstring::npos &&
                ToLower(row.subtitle).find(q) == std::wstring::npos) {
                continue;
            }
        }

        if (row.kind == SettingsRow::Header) {
            D2D1_RECT_F hr = D2D1::RectF(cx, cy, cx + cw, cy + 48.0f * s);
            g_setWnd.brush->SetColor(ToD2d(pal.textPrimary));
            if (g_setWnd.fmtHead) g_setWnd.rt->DrawText(row.title, static_cast<UINT32>(wcslen(row.title)), g_setWnd.fmtHead,
                                                        D2D1::RectF(hr.left, hr.top, hr.right, hr.top + 26.0f * s), g_setWnd.brush);
            g_setWnd.brush->SetColor(ToD2d(pal.textSecondary));
            if (g_setWnd.fmtSub) g_setWnd.rt->DrawText(row.subtitle, static_cast<UINT32>(wcslen(row.subtitle)), g_setWnd.fmtSub,
                                                       D2D1::RectF(hr.left, hr.top + 26.0f * s, hr.right, hr.bottom), g_setWnd.brush);
            cy += 58.0f * s;
            totalContentH += 58.0f * s;
            continue;
        }

        D2D1_RECT_F rr = D2D1::RectF(cx, cy, cx + cw, cy + 56.0f * s);
        g_setWnd.brush->SetColor(ToD2d(pal.controlTile));
        g_setWnd.rt->FillRoundedRectangle(D2D1::RoundedRect(rr, 12.0f * s, 12.0f * s), g_setWnd.brush);
        g_setWnd.brush->SetColor(ToD2d(pal.borderInner, 0.55f));
        g_setWnd.rt->DrawRoundedRectangle(D2D1::RoundedRect(rr, 12.0f * s, 12.0f * s), g_setWnd.brush, 1.0f);

        g_setWnd.brush->SetColor(ToD2d(pal.textPrimary));
        if (g_setWnd.fmtTitle) {
            g_setWnd.rt->DrawText(row.title, static_cast<UINT32>(wcslen(row.title)), g_setWnd.fmtTitle,
                                  D2D1::RectF(rr.left + 14.0f * s, rr.top + 8.0f * s, rr.right - 170.0f * s, rr.top + 28.0f * s), g_setWnd.brush);
        }
        g_setWnd.brush->SetColor(ToD2d(pal.textSecondary));
        if (g_setWnd.fmtSub) {
            g_setWnd.rt->DrawText(row.subtitle, static_cast<UINT32>(wcslen(row.subtitle)), g_setWnd.fmtSub,
                                  D2D1::RectF(rr.left + 14.0f * s, rr.top + 28.0f * s, rr.right - 170.0f * s, rr.bottom - 6.0f * s), g_setWnd.brush);
        }

        int curVal = ReadRowInt(row);
        D2D1_RECT_F ctlR{};
        if (row.kind == SettingsRow::Toggle) {
            bool on = (curVal != 0);
            ctlR = D2D1::RectF(rr.right - 56.0f * s, rr.top + 16.0f * s, rr.right - 14.0f * s, rr.top + 40.0f * s);
            g_setWnd.brush->SetColor(ToD2d(on ? pal.accentGreen : pal.selectionPill));
            g_setWnd.rt->FillRoundedRectangle(D2D1::RoundedRect(ctlR, 12.0f * s, 12.0f * s), g_setWnd.brush);
            float kx = on ? (ctlR.right - 12.0f * s) : (ctlR.left + 12.0f * s);
            g_setWnd.brush->SetColor(D2D1::ColorF(1, 1, 1, 1));
            g_setWnd.rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(kx, (ctlR.top + ctlR.bottom) * 0.5f), 9.5f * s, 9.5f * s), g_setWnd.brush);
        } else if (row.kind == SettingsRow::Slider) {
            ctlR = D2D1::RectF(rr.right - 170.0f * s, rr.top + 20.0f * s, rr.right - 52.0f * s, rr.top + 36.0f * s);
            g_setWnd.brush->SetColor(ToD2d(pal.selectionPill));
            g_setWnd.rt->FillRoundedRectangle(D2D1::RoundedRect(ctlR, 8.0f * s, 8.0f * s), g_setWnd.brush);
            float t = static_cast<float>(curVal - row.minVal) / std::max(1, row.maxVal - row.minVal);
            float fw = std::max(12.0f * s, (ctlR.right - ctlR.left) * std::clamp(t, 0.0f, 1.0f));
            g_setWnd.brush->SetColor(ToD2d(pal.accent));
            g_setWnd.rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(ctlR.left, ctlR.top, ctlR.left + fw, ctlR.bottom), 8.0f * s, 8.0f * s), g_setWnd.brush);
            wchar_t vbuf[16];
            swprintf_s(vbuf, L"%d", curVal);
            g_setWnd.brush->SetColor(ToD2d(pal.textPrimary));
            if (g_setWnd.fmtSub) {
                g_setWnd.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                g_setWnd.rt->DrawText(vbuf, static_cast<UINT32>(wcslen(vbuf)), g_setWnd.fmtSub,
                                      D2D1::RectF(ctlR.right + 4.0f * s, rr.top, rr.right - 14.0f * s, rr.bottom), g_setWnd.brush);
                g_setWnd.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
        } else if (row.kind == SettingsRow::Choice) {
            ctlR = D2D1::RectF(rr.right - 134.0f * s, rr.top + 14.0f * s, rr.right - 14.0f * s, rr.top + 42.0f * s);
            g_setWnd.brush->SetColor(ToD2d(pal.selectionPill));
            g_setWnd.rt->FillRoundedRectangle(D2D1::RoundedRect(ctlR, 8.0f * s, 8.0f * s), g_setWnd.brush);
            static const PCWSTR kModes[] = {L"Auto", L"Light", L"Dark", L"OLED"};
            PCWSTR lbl = kModes[std::clamp(curVal, 0, 3)];
            g_setWnd.brush->SetColor(ToD2d(pal.textPrimary));
            if (g_setWnd.fmtSub) {
                g_setWnd.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                g_setWnd.rt->DrawText(lbl, static_cast<UINT32>(wcslen(lbl)), g_setWnd.fmtSub, ctlR, g_setWnd.brush);
                g_setWnd.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
        } else if (row.kind == SettingsRow::Action) {
            ctlR = D2D1::RectF(rr.right - 116.0f * s, rr.top + 14.0f * s, rr.right - 14.0f * s, rr.top + 42.0f * s);
            g_setWnd.brush->SetColor(ToD2d(pal.accent));
            g_setWnd.rt->FillRoundedRectangle(D2D1::RoundedRect(ctlR, 8.0f * s, 8.0f * s), g_setWnd.brush);
            PCWSTR btnTxt = (row.actionId == 101) ? L"Export…" : L"Import…";
            g_setWnd.brush->SetColor(D2D1::ColorF(1, 1, 1, 1));
            if (g_setWnd.fmtSub) {
                g_setWnd.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                g_setWnd.rt->DrawText(btnTxt, static_cast<UINT32>(wcslen(btnTxt)), g_setWnd.fmtSub, ctlR, g_setWnd.brush);
                g_setWnd.fmtSub->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
            }
        }

        g_setWnd.rowHits.push_back({idx, rr, ctlR});
        cy += 64.0f * s;
        totalContentH += 64.0f * s;
    }
    g_setWnd.maxScrollY = std::max(0, static_cast<int>(totalContentH - h + 20.0f * s));
    g_setWnd.rt->PopAxisAlignedClip();

    if (g_setWnd.rt->EndDraw() == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        g_setWnd.Release();
    }
}

inline void ApplySettingsRowClick(const SettingsHit& hit, int mx) {
    const auto& row = GetSettingsSchema()[hit.rowIdx];
    if (row.kind == SettingsRow::Toggle) {
        int cur = ReadRowInt(row);
        Wh_SetIntValue(row.ovrKey, cur ? 0 : 1);
        BroadcastLiveReload();
    } else if (row.kind == SettingsRow::Choice && row.actionId == 1) {
        int next = (static_cast<int>(g_cfg.themeMode) + 1) % 4;
        Wh_SetStringValue(L"ovr.themeMode", next == 1 ? L"light" : next == 2 ? L"dark" : next == 3 ? L"oled" : L"auto");
        BroadcastLiveReload();
    } else if (row.kind == SettingsRow::Slider) {
        float t = std::clamp((mx - hit.controlRect.left) / std::max(1.0f, hit.controlRect.right - hit.controlRect.left), 0.0f, 1.0f);
        int val = row.minVal + static_cast<int>(std::lround(t * (row.maxVal - row.minVal)));
        Wh_SetIntValue(row.ovrKey, val);
        BroadcastLiveReload();
    } else if (row.kind == SettingsRow::Action) {
        DoSettingsExportImport(row.actionId == 101);
    }
    InvalidateRect(g_setWnd.hwnd, nullptr, FALSE);
}

inline void ToggleSettingsWindow() {
    if (!g_setWnd.hwnd) return;
    if (IsWindowVisible(g_setWnd.hwnd)) {
        ShowWindow(g_setWnd.hwnd, SW_HIDE);
        g_setWnd.visible = false;
        return;
    }
    g_setWnd.dpi = GetDpiForWindow(g_setWnd.hwnd);
    if (g_setWnd.searchEdit) {
        float s = g_setWnd.dpi / 96.0f;
        MoveWindow(g_setWnd.searchEdit, static_cast<int>(14 * s), static_cast<int>(14 * s),
                   static_cast<int>(192 * s), static_cast<int>(26 * s), TRUE);
    }
    g_theme.ApplyWindowBackdrop(g_setWnd.hwnd, true, true);
    ShowWindow(g_setWnd.hwnd, SW_SHOWNORMAL);
    SetForegroundWindow(g_setWnd.hwnd);
    g_setWnd.visible = true;
    InvalidateRect(g_setWnd.hwnd, nullptr, FALSE);
}

inline LRESULT CALLBACK SettingsWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND: return 1;
        case WM_COMMAND:
            if (HIWORD(wParam) == EN_CHANGE && reinterpret_cast<HWND>(lParam) == g_setWnd.searchEdit) {
                wchar_t buf[128]{};
                GetWindowTextW(g_setWnd.searchEdit, buf, ARRAYSIZE(buf));
                g_setWnd.searchFilter = buf;
                g_setWnd.scrollY = 0;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hwnd, &ps);
            PaintSettingsWindow();
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            g_setWnd.scrollY = std::clamp(g_setWnd.scrollY - (delta / 3), 0, g_setWnd.maxScrollY);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        case WM_LBUTTONDOWN: {
            int mx = GET_X_LPARAM(lParam);
            int my = GET_Y_LPARAM(lParam);
            for (int i = 0; i < static_cast<int>(g_setWnd.sidebarRects.size()); i++) {
                const auto& r = g_setWnd.sidebarRects[i];
                if (mx >= r.left && mx <= r.right && my >= r.top && my <= r.bottom) {
                    g_setWnd.activeCategory = i;
                    g_setWnd.scrollY = 0;
                    if (g_setWnd.searchEdit) SetWindowTextW(g_setWnd.searchEdit, L"");
                    g_setWnd.searchFilter.clear();
                    InvalidateRect(hwnd, nullptr, FALSE);
                    return 0;
                }
            }
            for (const auto& hit : g_setWnd.rowHits) {
                if (mx >= hit.controlRect.left && mx <= hit.controlRect.right &&
                    my >= hit.controlRect.top && my <= hit.controlRect.bottom) {
                    if (GetSettingsSchema()[hit.rowIdx].kind == SettingsRow::Slider) {
                        g_setWnd.draggingRow = hit.rowIdx;
                        SetCapture(hwnd);
                    }
                    ApplySettingsRowClick(hit, mx);
                    return 0;
                }
            }
            return 0;
        }
        case WM_MOUSEMOVE:
            if (g_setWnd.draggingRow >= 0) {
                int mx = GET_X_LPARAM(lParam);
                for (const auto& hit : g_setWnd.rowHits) {
                    if (hit.rowIdx == g_setWnd.draggingRow) {
                        ApplySettingsRowClick(hit, mx);
                        break;
                    }
                }
            }
            return 0;
        case WM_LBUTTONUP:
            if (g_setWnd.draggingRow >= 0) {
                g_setWnd.draggingRow = -1;
                ReleaseCapture();
            }
            return 0;
        case WM_CLOSE:
            ShowWindow(hwnd, SW_HIDE);
            g_setWnd.visible = false;
            return 0;
        case WM_DESTROY:
            g_setWnd.Release();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---- ToolUI Window Class Names & Lifecycle ----

inline constexpr wchar_t kMenuBarClass[] = L"MacMaster_MenuBar_v1";
inline constexpr wchar_t kCcClass[] = L"MacMaster_ControlCenter_v1";
inline constexpr wchar_t kOsdClass[] = L"MacMaster_OsdPill_v1";
inline constexpr wchar_t kSettingsClass[] = L"MacMaster_Settings_v1";
inline constexpr wchar_t kToolIpcClass[] = L"MacMaster_ToolIpc_v1";

inline void RebuildMenuBars() {
    for (auto* b : g_bars) {
        UpdateBarAppBar(b, false);
        if (b->hwnd) DestroyWindow(b->hwnd);
        delete b;
    }
    g_bars.clear();

    if (!g_cfg.menuBarEnabled) return;

    struct MonEntry { HMONITOR hMon; RECT rc; bool primary; };
    std::vector<MonEntry> mons;
    EnumDisplayMonitors(nullptr, nullptr, [](HMONITOR m, HDC, LPRECT, LPARAM lp) -> BOOL {
        MONITORINFO mi{sizeof(mi)};
        if (GetMonitorInfoW(m, &mi)) {
            auto* vec = reinterpret_cast<std::vector<MonEntry>*>(lp);
            vec->push_back({m, mi.rcMonitor, (mi.dwFlags & MONITORINFOF_PRIMARY) != 0});
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&mons));

    for (const auto& m : mons) {
        if (!g_cfg.menuBarAllMonitors && !m.primary) continue;
        auto* b = new MenuBarInstance();
        b->monitor = m.hMon;
        b->monitorRect = m.rc;
        b->isPrimary = m.primary;
        UINT dx = 96, dy = 96;
        GetDpiForMonitor(m.hMon, MDT_EFFECTIVE_DPI, &dx, &dy);
        b->dpi = dx;
        int barH = MulDiv(g_cfg.menuBarHeight, dx, 96);
        b->hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
                                  kMenuBarClass, L"MAC-MASTER Menu Bar", WS_POPUP,
                                  m.rc.left, m.rc.top, m.rc.right - m.rc.left, barH,
                                  nullptr, nullptr, g_hMod, nullptr);
        if (b->hwnd) {
            g_theme.ApplyWindowBackdrop(b->hwnd, false, false);
            g_bars.push_back(b);
            UpdateBarAppBar(b, true);
            SetTimer(b->hwnd, kBarClockTimer, 1000, nullptr);
        } else {
            delete b;
        }
    }
}

inline void RefreshForegroundAppSnapshot(HWND fg) {
    if (!fg || !IsWindow(fg)) return;
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    if (pid == GetCurrentProcessId()) return;

    std::wstring name = FriendlyAppNameFromWindow(fg, pid);
    std::vector<uint8_t> ico;
    ExtractHwndIcon16(fg, pid, ico);

    AcquireSRWLockExclusive(&g_activeAppLock);
    g_activeApp.hwnd = fg;
    g_activeApp.pid = pid;
    g_activeApp.appName = std::move(name);
    g_activeApp.iconPixels.clear();
    if (ico.size() == 16 * 16 * 4) {
        g_activeApp.iconPixels.resize(16 * 16);
        memcpy(g_activeApp.iconPixels.data(), ico.data(), ico.size());
    }
    g_activeApp.serial++;
    ReleaseSRWLockExclusive(&g_activeAppLock);

    for (auto* b : g_bars) InvalidateRect(b->hwnd, nullptr, FALSE);
}

inline HHOOK g_kbdHook = nullptr;
inline HWINEVENTHOOK g_fgHook = nullptr;

inline LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN)) {
        const auto* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
        if (kb->vkCode == VK_CAPITAL && g_cfg.osdEnabled && g_cfg.osdShowCapsLock && g_osd.hwnd) {
            PostMessageW(g_osd.hwnd, WM_APP_CAPS_CHANGED, 0, 0);
        }
    }
    return CallNextHookEx(g_kbdHook, nCode, wParam, lParam);
}

inline void CALLBACK ForegroundWinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObj, LONG, DWORD, DWORD) {
    if (event == EVENT_SYSTEM_FOREGROUND && idObj == OBJID_WINDOW && hwnd) {
        if (g_toolUiMainWnd && IsWindow(g_toolUiMainWnd)) {
            PostMessageW(g_toolUiMainWnd, WM_APP_ACTIVE_APP_CHANGED, reinterpret_cast<WPARAM>(hwnd), 0);
        }
    }
}

inline void RegisterSpotlightHotkey(HWND hwnd) {
    UnregisterHotKey(hwnd, 1);
    UnregisterHotKey(hwnd, 2);
    if (g_cfg.spotlightEnabled) {
        UINT mod = (g_cfg.spotlightHotkey == HotkeyKind::CtrlSpace) ? MOD_CONTROL : MOD_ALT;
        RegisterHotKey(hwnd, 1, mod | MOD_NOREPEAT, VK_SPACE);
    }
}

inline LRESULT CALLBACK ToolIpcWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == g_ipc.msgReload && g_ipc.msgReload != 0) {
        LoadConfig(g_cfg);
        g_theme.Refresh(true);
        RegisterSpotlightHotkey(hwnd);
        RebuildMenuBars();
        if (g_cc.hwnd && g_cc.visible) InvalidateRect(g_cc.hwnd, nullptr, FALSE);
        if (g_setWnd.hwnd && g_setWnd.visible) {
            g_theme.ApplyWindowBackdrop(g_setWnd.hwnd, true, true);
            InvalidateRect(g_setWnd.hwnd, nullptr, FALSE);
        }
        return 0;
    }
    if (msg == g_ipc.msgOpenSettings && g_ipc.msgOpenSettings != 0) {
        ToggleSettingsWindow();
        return 0;
    }
    if (msg == g_ipc.msgToggleSpotlight && g_ipc.msgToggleSpotlight != 0) {
        ToggleSpotlightOverlay();
        return 0;
    }
    if (msg == g_ipc.msgToggleLaunchpad && g_ipc.msgToggleLaunchpad != 0) {
        ToggleLaunchpadOverlay();
        return 0;
    }

    switch (msg) {
        case WM_HOTKEY:
            if (wParam == 1) ToggleSpotlightOverlay();
            return 0;
        case WM_CLIPBOARDUPDATE:
            if (g_cfg.menuBarDynamicIsland) {
                TriggerIslandAlert(IslandAlertKind::Clipboard, L"Copied to Clipboard", L"Ready to paste", 2200);
            }
            return 0;
        case WM_DISPLAYCHANGE:
            RebuildMenuBars();
            return 0;
        case WM_SETTINGCHANGE:
        case WM_DWMCOLORIZATIONCOLORCHANGED:
            g_theme.Refresh(wParam == SPI_SETDESKWALLPAPER || msg == WM_DWMCOLORIZATIONCOLORCHANGED);
            for (auto* b : g_bars) InvalidateRect(b->hwnd, nullptr, FALSE);
            if (g_cc.hwnd && g_cc.visible) InvalidateRect(g_cc.hwnd, nullptr, FALSE);
            return 0;
        case WM_APP_ACTIVE_APP_CHANGED:
            RefreshForegroundAppSnapshot(reinterpret_cast<HWND>(wParam));
            return 0;
        case WM_APP_AUDIO_CHANGED:
        case WM_APP_STATUS_CHANGED:
        case WM_APP_ISLAND_EVENT:
            for (auto* b : g_bars) InvalidateRect(b->hwnd, nullptr, FALSE);
            if (g_cc.hwnd && g_cc.visible) InvalidateRect(g_cc.hwnd, nullptr, FALSE);
            return 0;
        case WM_APP_REBIND_AUDIO:
            if (g_audioCtrl) g_audioCtrl->RebindEndpoint();
            return 0;
        case WM_COPYDATA: {
            const auto* cds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
            if (cds && cds->dwData == IpcHub::kCopyTrayIcons) {
                size_t count = cds->cbData / sizeof(TrayNotifyItemWire);
                std::vector<TrayNotifyItemWire> next(count);
                if (count > 0 && cds->lpData) {
                    memcpy(next.data(), cds->lpData, count * sizeof(TrayNotifyItemWire));
                }
                AcquireSRWLockExclusive(&g_capturedTrayLock);
                g_capturedTrayRaw = std::move(next);
                g_capturedTraySerial++;
                ReleaseSRWLockExclusive(&g_capturedTrayLock);
                for (auto* b : g_bars) InvalidateRect(b->hwnd, nullptr, FALSE);
                return TRUE;
            }
            return 0;
        }
        case WM_DESTROY:
            UnregisterHotKey(hwnd, 1);
            RemoveClipboardFormatListener(hwnd);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// Phase 2 Forward Hooks for Spotlight & Launchpad Window Creation/Cleanup
inline void InitSpotlightAndLaunchpadWindows();
inline void DestroySpotlightAndLaunchpadWindows();

inline HANDLE g_toolUiThread = nullptr;
inline DWORD g_toolUiThreadId = 0;

inline DWORD WINAPI ToolUiThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    g_sys.InitToolUi();
    LoadConfig(g_cfg);
    g_theme.Refresh(true);

    auto regClass = [](PCWSTR name, WNDPROC proc) -> bool {
        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc = proc;
        wc.hInstance = g_hMod;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = name;
        if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
            Wh_Log(L"RegisterClassExW failed for %s (%lu)", name, GetLastError());
            return false;
        }
        return true;
    };

    if (!regClass(kToolIpcClass, ToolIpcWndProc) || !regClass(kMenuBarClass, MenuBarWndProc) ||
        !regClass(kCcClass, ControlCenterWndProc) || !regClass(kOsdClass, OsdWndProc) ||
        !regClass(kSettingsClass, SettingsWndProc)) {
        CoUninitialize();
        return 1;
    }

    g_toolUiMainWnd = CreateWindowExW(0, kToolIpcClass, L"MacMasterToolIpc", WS_OVERLAPPED,
                                      0, 0, 0, 0, nullptr, nullptr, g_hMod, nullptr);
    if (g_ipc.state && g_toolUiMainWnd) {
        g_ipc.state->toolUiPid = GetCurrentProcessId();
        g_ipc.state->toolUiHwnd = reinterpret_cast<uint64_t>(g_toolUiMainWnd);
    }

    g_cc.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kCcClass, L"Control Center", WS_POPUP,
                                0, 0, 336, 420, nullptr, nullptr, g_hMod, nullptr);
    g_osd.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                                 kOsdClass, L"OSD", WS_POPUP,
                                 0, 0, 216, 44, nullptr, nullptr, g_hMod, nullptr);
    g_osdWnd = g_osd.hwnd;

    g_setWnd.hwnd = CreateWindowExW(WS_EX_APPWINDOW, kSettingsClass, L"MAC-MASTER Settings",
                                    WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
                                    160, 120, 820, 560, nullptr, nullptr, g_hMod, nullptr);
    if (g_setWnd.hwnd) {
        g_setWnd.searchEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                                              WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                              14, 14, 192, 26, g_setWnd.hwnd, nullptr, g_hMod, nullptr);
        SendMessageW(g_setWnd.searchEdit, EM_SETCUEBANNER, TRUE, reinterpret_cast<LPARAM>(L"Search settings…"));
    }

    InitSpotlightAndLaunchpadWindows();
    RebuildMenuBars();
    RefreshForegroundAppSnapshot(GetForegroundWindow());

    if (g_toolUiMainWnd) {
        AddClipboardFormatListener(g_toolUiMainWnd);
        RegisterSpotlightHotkey(g_toolUiMainWnd);
    }
    g_fgHook = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                               ForegroundWinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    g_kbdHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, g_hMod, 0);

    g_audioCtrl = new CoreAudioController();
    g_audioCtrl->Init();

    g_workerStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_workerWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_workerThread = CreateThread(nullptr, 0, SystemWorkerThreadProc, nullptr, 0, nullptr);

    g_dlStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_dlThread = CreateThread(nullptr, 0, DownloadsWatcherProc, nullptr, 0, nullptr);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_dlStopEvent) SetEvent(g_dlStopEvent);
    if (g_dlThread) { WaitForSingleObject(g_dlThread, 3000); CloseHandle(g_dlThread); g_dlThread = nullptr; }
    if (g_dlStopEvent) { CloseHandle(g_dlStopEvent); g_dlStopEvent = nullptr; }

    if (g_workerStopEvent) SetEvent(g_workerStopEvent);
    if (g_workerThread) { WaitForSingleObject(g_workerThread, 4000); CloseHandle(g_workerThread); g_workerThread = nullptr; }
    if (g_workerWakeEvent) { CloseHandle(g_workerWakeEvent); g_workerWakeEvent = nullptr; }
    if (g_workerStopEvent) { CloseHandle(g_workerStopEvent); g_workerStopEvent = nullptr; }

    if (g_audioCtrl) {
        g_audioCtrl->Shutdown();
        g_audioCtrl->Release();
        g_audioCtrl = nullptr;
    }
    if (g_kbdHook) { UnhookWindowsHookEx(g_kbdHook); g_kbdHook = nullptr; }
    if (g_fgHook) { UnhookWinEvent(g_fgHook); g_fgHook = nullptr; }

    for (auto* b : g_bars) {
        UpdateBarAppBar(b, false);
        if (b->hwnd) DestroyWindow(b->hwnd);
        delete b;
    }
    g_bars.clear();

    DestroySpotlightAndLaunchpadWindows();
    if (g_setWnd.hwnd) { DestroyWindow(g_setWnd.hwnd); g_setWnd.hwnd = nullptr; }
    if (g_osd.hwnd) { DestroyWindow(g_osd.hwnd); g_osd.hwnd = nullptr; g_osdWnd = nullptr; }
    if (g_cc.hwnd) { DestroyWindow(g_cc.hwnd); g_cc.hwnd = nullptr; }
    if (g_toolUiMainWnd) { DestroyWindow(g_toolUiMainWnd); g_toolUiMainWnd = nullptr; }
    if (g_ipc.state) {
        g_ipc.state->toolUiHwnd = 0;
        g_ipc.state->toolUiPid = 0;
    }

    UnregisterClassW(kSettingsClass, g_hMod);
    UnregisterClassW(kOsdClass, g_hMod);
    UnregisterClassW(kCcClass, g_hMod);
    UnregisterClassW(kMenuBarClass, g_hMod);
    UnregisterClassW(kToolIpcClass, g_hMod);

    ReleaseGraphicsFactories();
    g_sys.Uninit();
    CoUninitialize();
    return 0;
}

}  // namespace MacMaster

// ============================================================================
// 8. PHASE 2 SPOTLIGHT & LAUNCHPAD OVERLAYS (ToolUI Process)
// ============================================================================
// BEGIN PHASE2_SPOTLIGHT_LAUNCHPAD
namespace MacMaster {

constexpr UINT WM_APP_APPS_CATALOG_READY = WM_APP + 240;
constexpr UINT WM_APP_SPOTLIGHT_FILES_READY = WM_APP + 241;
constexpr UINT_PTR kSpotSearchDebounceTimer = 41;
constexpr UINT_PTR kSpotCopiedClearTimer = 42;

struct CatalogApp {
    std::wstring name;
    std::wstring nameLower;
    std::wstring target;  // shell:AppsFolder\<parsingId>
    int iconPx = 0;
    std::vector<uint32_t> argbPixels;  // 48x48 premultiplied BGRA
};

struct SpotlightResultItem {
    enum Kind { Calc, App, QuickAction, File, SysCmd } kind = App;
    std::wstring title;
    std::wstring subtitle;
    std::wstring target;
    int sysCmdId = 0;
    int appIdx = -1;
};

struct SearchFolderFilesPayload {
    uint64_t generation = 0;
    std::vector<std::wstring> paths;
};

// Minimal Windows Search COM helpers (explicit GUIDs matching Windows SDK)
constexpr CLSID kClsidSearchFolderFactory = {0x14010e02, 0xbbbd, 0x41f0, {0x88, 0xe3, 0xed, 0xa3, 0x71, 0x21, 0x65, 0x84}};
constexpr CLSID kClsidConditionFactory    = {0xe03e85b0, 0x7be3, 0x4000, {0xba, 0x98, 0x6c, 0x13, 0xde, 0x9f, 0xa4, 0x86}};
constexpr IID   kIidSearchFolderFactory   = {0xa0ffbc28, 0x5482, 0x4366, {0xbe, 0x27, 0x3e, 0x81, 0xe7, 0x8e, 0x06, 0xc2}};
constexpr IID   kIidConditionFactory2     = {0x71d222e1, 0x432f, 0x429e, {0x8c, 0x13, 0xb6, 0xda, 0xfd, 0xe5, 0x07, 0x7a}};
constexpr IID   kIidCondition             = {0x0fc988d4, 0xc935, 0x4b97, {0xa9, 0x73, 0x46, 0x28, 0x2e, 0xa1, 0x75, 0xc8}};
constexpr IID   kIidShellItemImageFactory = {0xbcc18b79, 0xba16, 0x442f, {0x80, 0xc4, 0x8a, 0x59, 0xc3, 0x0c, 0x46, 0x3b}};
constexpr IID   kIidEnumShellItems        = {0x70629033, 0xe363, 0x4a28, {0xa5, 0x67, 0x0d, 0xb7, 0x80, 0x06, 0xe6, 0xd7}};
constexpr IID   kBhidEnumItemsGuid        = {0x94f60519, 0x2850, 0x4924, {0xaa, 0x5a, 0xd1, 0x5e, 0x84, 0x86, 0x80, 0x39}};
constexpr PROPERTYKEY kPkeyItemNameDisplay = {{0xb725f130, 0x47ef, 0x101a, {0xa5, 0xf1, 0x02, 0x60, 0x8c, 0x9e, 0xeb, 0xac}}, 10};
constexpr int kCopValueContains = 9;
constexpr int kCopWordStartsWith = 13;

struct IConditionFactory2Min : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE MakeNot() = 0;
    virtual HRESULT STDMETHODCALLTYPE MakeAndOr() = 0;
    virtual HRESULT STDMETHODCALLTYPE MakeLeaf() = 0;
    virtual HRESULT STDMETHODCALLTYPE Resolve() = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateTrueFalse() = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateNegation() = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateCompoundFromObjectArray() = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateCompoundFromArray() = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateStringLeaf(const PROPERTYKEY& key, int cop, LPCWSTR value,
                                                       LPCWSTR locale, int options, REFIID riid, void** ppv) = 0;
};

// Recursive-descent math evaluator for Spotlight inline calculator (+ - * / % ^ () functions)
inline bool TryEvaluateSpotlightMath(const std::wstring& exprIn, std::wstring& formattedOut) {
    struct Parser {
        std::wstring s;
        size_t pos = 0;
        bool hadOp = false;
        bool error = false;

        void SkipWs() {
            while (pos < s.size() && std::iswspace(s[pos])) pos++;
        }

        double ParseExpr() {
            double v = ParseTerm();
            while (!error) {
                SkipWs();
                if (pos < s.size() && (s[pos] == L'+' || s[pos] == L'-')) {
                    wchar_t op = s[pos++];
                    hadOp = true;
                    double r = ParseTerm();
                    v = (op == L'+') ? (v + r) : (v - r);
                } else {
                    break;
                }
            }
            return v;
        }

        double ParseTerm() {
            double v = ParsePower();
            while (!error) {
                SkipWs();
                if (pos < s.size() && (s[pos] == L'*' || s[pos] == L'/' || s[pos] == L'%')) {
                    wchar_t op = s[pos++];
                    hadOp = true;
                    double r = ParsePower();
                    if (op == L'*') v *= r;
                    else if (op == L'/') {
                        if (std::fabs(r) < 1e-15) { error = true; return 0.0; }
                        v /= r;
                    } else {
                        if (std::fabs(r) < 1e-15) { error = true; return 0.0; }
                        v = std::fmod(v, r);
                    }
                } else {
                    break;
                }
            }
            return v;
        }

        double ParsePower() {
            double v = ParseUnary();
            SkipWs();
            if (!error && pos < s.size() && s[pos] == L'^') {
                pos++;
                hadOp = true;
                double exp = ParsePower();
                v = std::pow(v, exp);
            }
            return v;
        }

        double ParseUnary() {
            SkipWs();
            if (pos < s.size() && (s[pos] == L'+' || s[pos] == L'-')) {
                wchar_t op = s[pos++];
                double v = ParseUnary();
                return (op == L'-') ? -v : v;
            }
            return ParsePrimary();
        }

        double ParsePrimary() {
            SkipWs();
            if (pos >= s.size()) { error = true; return 0.0; }
            if (s[pos] == L'(') {
                pos++;
                double v = ParseExpr();
                SkipWs();
                if (pos >= s.size() || s[pos] != L')') { error = true; return 0.0; }
                pos++;
                return v;
            }
            if (std::iswdigit(s[pos]) || s[pos] == L'.') {
                const wchar_t* start = s.c_str() + pos;
                wchar_t* end = nullptr;
                double v = std::wcstod(start, &end);
                if (end == start) { error = true; return 0.0; }
                pos += static_cast<size_t>(end - start);
                return v;
            }
            if (std::iswalpha(s[pos])) {
                size_t st = pos;
                while (pos < s.size() && std::iswalpha(s[pos])) pos++;
                std::wstring id = ToLower(s.substr(st, pos - st));
                if (id == L"pi") return 3.14159265358979323846;
                if (id == L"e") return 2.71828182845904523536;
                SkipWs();
                if (pos < s.size() && s[pos] == L'(') {
                    pos++;
                    double arg = ParseExpr();
                    SkipWs();
                    if (pos >= s.size() || s[pos] != L')') { error = true; return 0.0; }
                    pos++;
                    hadOp = true;
                    if (id == L"sqrt") {
                        if (arg < 0.0) { error = true; return 0.0; }
                        return std::sqrt(arg);
                    }
                    if (id == L"sin") return std::sin(arg);
                    if (id == L"cos") return std::cos(arg);
                    if (id == L"tan") return std::tan(arg);
                    if (id == L"abs") return std::fabs(arg);
                    if (id == L"log") {
                        if (arg <= 0.0) { error = true; return 0.0; }
                        return std::log10(arg);
                    }
                    if (id == L"ln") {
                        if (arg <= 0.0) { error = true; return 0.0; }
                        return std::log(arg);
                    }
                }
                error = true;
                return 0.0;
            }
            error = true;
            return 0.0;
        }
    };

    std::wstring trimmed = exprIn;
    while (!trimmed.empty() && (trimmed.front() == L'=' || std::iswspace(trimmed.front()))) trimmed.erase(trimmed.begin());
    while (!trimmed.empty() && std::iswspace(trimmed.back())) trimmed.pop_back();
    if (trimmed.empty()) return false;

    Parser p{trimmed, 0, false, false};
    double res = p.ParseExpr();
    p.SkipWs();
    if (p.error || p.pos != trimmed.size() || !p.hadOp || !std::isfinite(res)) return false;

    wchar_t buf[64]{};
    double rounded = std::round(res);
    if (std::fabs(res - rounded) < 1e-9 && std::fabs(rounded) < 1e14) {
        swprintf_s(buf, L"%.0f", rounded);
    } else {
        swprintf_s(buf, L"%.6f", res);
        size_t len = wcslen(buf);
        while (len > 0 && buf[len - 1] == L'0') buf[--len] = 0;
        if (len > 0 && buf[len - 1] == L'.') buf[--len] = 0;
    }
    formattedOut = buf;
    return true;
}

inline bool HbitmapToPremulBgra(HBITMAP hBmp, int targetW, int targetH, std::vector<uint32_t>& outPx) {
    if (!hBmp) return false;
    BITMAP bm{};
    if (!GetObjectW(hBmp, sizeof(bm), &bm) || bm.bmWidth <= 0 || bm.bmHeight <= 0) return false;

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = bm.bmWidth;
    bmi.bmiHeader.biHeight = -bm.bmHeight;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    std::vector<uint32_t> src(static_cast<size_t>(bm.bmWidth) * bm.bmHeight);
    HDC dc = GetDC(nullptr);
    int lines = GetDIBits(dc, hBmp, 0, static_cast<UINT>(bm.bmHeight), src.data(), &bmi, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);
    if (lines == 0) return false;

    // Resample cleanly with bilinear box filter to targetW x targetH
    outPx.resize(static_cast<size_t>(targetW) * targetH);
    bool hasAlpha = false;
    for (uint32_t v : src) {
        if ((v >> 24) != 0) { hasAlpha = true; break; }
    }
    for (int y = 0; y < targetH; y++) {
        int sy = std::clamp((y * static_cast<int>(bm.bmHeight)) / targetH, 0, static_cast<int>(bm.bmHeight) - 1);
        for (int x = 0; x < targetW; x++) {
            int sx = std::clamp((x * static_cast<int>(bm.bmWidth)) / targetW, 0, static_cast<int>(bm.bmWidth) - 1);
            uint32_t px = src[static_cast<size_t>(sy) * bm.bmWidth + sx];
            if (!hasAlpha && (px & 0x00FFFFFFu) != 0) px |= 0xFF000000u;
            outPx[static_cast<size_t>(y) * targetW + x] = px;
        }
    }
    return true;
}

inline bool ShouldSkipAppsFolderItem(const std::wstring& name, const std::wstring& parsing) {
    if (name.empty()) return true;
    std::wstring low = ToLower(parsing);
    if (low.rfind(L"http", 0) == 0) return true;
    static constexpr PCWSTR kSkipParts[] = {L"\\unins0", L"\\uninst.exe", L"\\uninstall.exe", L"uninstall"};
    static constexpr PCWSTR kSkipExt[] = {L".chm", L".txt", L".pdf", L".rtf", L".htm", L".html", L".url"};
    for (PCWSTR part : kSkipParts) {
        if (low.find(part) != std::wstring::npos) return true;
    }
    for (PCWSTR ext : kSkipExt) {
        size_t n = wcslen(ext);
        if (low.size() >= n && low.compare(low.size() - n, n, ext) == 0) return true;
    }
    return false;
}

inline void EnumerateInstalledApps(std::vector<CatalogApp>& outApps, std::atomic<bool>& cancelFlag) {
    outApps.clear();
    IShellItem* appsFolder = nullptr;
    IEnumShellItems* entries = nullptr;
    if (FAILED(SHCreateItemFromParsingName(L"shell:AppsFolder", nullptr, IID_PPV_ARGS(&appsFolder))) || !appsFolder) {
        return;
    }
    if (FAILED(appsFolder->BindToHandler(nullptr, kBhidEnumItemsGuid, kIidEnumShellItems, reinterpret_cast<void**>(&entries))) || !entries) {
        SafeRelease(appsFolder);
        return;
    }

    IShellItem* batch[16]{};
    ULONG count = 0;
    std::unordered_set<std::wstring> seenNames;
    while (!cancelFlag.load() && SUCCEEDED(entries->Next(ARRAYSIZE(batch), batch, &count)) && count > 0) {
        for (ULONG i = 0; i < count; i++) {
            IShellItem* item = batch[i];
            if (!item) continue;
            PWSTR disp = nullptr;
            PWSTR pars = nullptr;
            if (!cancelFlag.load() &&
                SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &disp)) && disp &&
                SUCCEEDED(item->GetDisplayName(SIGDN_PARENTRELATIVEPARSING, &pars)) && pars &&
                !ShouldSkipAppsFolderItem(disp, pars)) {
                std::wstring key = ToLower(disp);
                if (seenNames.insert(key).second) {
                    CatalogApp app;
                    app.name = disp;
                    app.nameLower = key;
                    app.target = L"shell:AppsFolder\\" + std::wstring(pars);
                    app.iconPx = 48;

                    IShellItemImageFactory* imgFac = nullptr;
                    if (SUCCEEDED(item->QueryInterface(kIidShellItemImageFactory, reinterpret_cast<void**>(&imgFac))) && imgFac) {
                        HBITMAP hBmp = nullptr;
                        if (SUCCEEDED(imgFac->GetImage(SIZE{48, 48}, static_cast<SIIGBF>(SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK), &hBmp)) && hBmp) {
                            HbitmapToPremulBgra(hBmp, 48, 48, app.argbPixels);
                            DeleteObject(hBmp);
                        }
                        SafeRelease(imgFac);
                    }
                    outApps.push_back(std::move(app));
                }
            }
            if (disp) CoTaskMemFree(disp);
            if (pars) CoTaskMemFree(pars);
            SafeRelease(item);
        }
    }
    SafeRelease(entries);
    SafeRelease(appsFolder);

    std::stable_sort(outApps.begin(), outApps.end(), [](const CatalogApp& a, const CatalogApp& b) {
        return StrCmpLogicalW(a.name.c_str(), b.name.c_str()) < 0;
    });
}

inline void FallbackScanFolderShallow(const std::wstring& dir, const std::wstring& needleLow, int depth,
                                      DWORD startTick, std::vector<std::wstring>& out,
                                      const std::atomic<uint64_t>& activeGen, uint64_t myGen) {
    if (out.size() >= 10 || depth > 2 || activeGen.load() != myGen) return;
    if ((GetTickCount() - startTick) > 250) return;

    std::wstring pat = dir + L"\\*";
    WIN32_FIND_DATAW fd{};
    HANDLE hFind = FindFirstFileW(pat.c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;
    do {
        if (activeGen.load() != myGen || (GetTickCount() - startTick) > 250) break;
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        if (fd.dwFileAttributes & (FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM)) continue;

        std::wstring full = dir + L"\\" + fd.cFileName;
        if (ToLower(fd.cFileName).find(needleLow) != std::wstring::npos) {
            out.push_back(full);
            if (out.size() >= 10) break;
        }
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && !(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
            FallbackScanFolderShallow(full, needleLow, depth + 1, startTick, out, activeGen, myGen);
        }
    } while (FindNextFileW(hFind, &fd) && out.size() < 10);
    FindClose(hFind);
}

inline bool QueryWindowsSearchIndexOp(const std::wstring& query, int op, std::vector<std::wstring>& outPaths) {
    ISearchFolderItemFactory* factory = nullptr;
    IConditionFactory2Min* condFac = nullptr;
    ICondition* cond = nullptr;
    if (FAILED(CoCreateInstance(kClsidSearchFolderFactory, nullptr, CLSCTX_INPROC_SERVER, kIidSearchFolderFactory, reinterpret_cast<void**>(&factory))) ||
        FAILED(CoCreateInstance(kClsidConditionFactory, nullptr, CLSCTX_INPROC_SERVER, kIidConditionFactory2, reinterpret_cast<void**>(&condFac))) ||
        FAILED(condFac->CreateStringLeaf(kPkeyItemNameDisplay, op, query.c_str(), nullptr, 0,
                                         kIidCondition, reinterpret_cast<void**>(&cond)))) {
        SafeRelease(cond);
        SafeRelease(condFac);
        SafeRelease(factory);
        return false;
    }

    PIDLIST_ABSOLUTE pidl = nullptr;
    IShellItemArray* scope = nullptr;
    IShellItem* searchFolder = nullptr;
    IEnumShellItems* entries = nullptr;

    if (SUCCEEDED(SHGetKnownFolderIDList(FOLDERID_Profile, 0, nullptr, &pidl)) && pidl) {
        PCIDLIST_ABSOLUTE list[] = {pidl};
        if (SUCCEEDED(SHCreateShellItemArrayFromIDLists(1, list, &scope)) && scope) {
            factory->SetScope(scope);
            factory->SetCondition(cond);
            if (SUCCEEDED(factory->GetShellItem(IID_IShellItem, reinterpret_cast<void**>(&searchFolder))) && searchFolder) {
                if (SUCCEEDED(searchFolder->BindToHandler(nullptr, kBhidEnumItemsGuid, kIidEnumShellItems, reinterpret_cast<void**>(&entries))) && entries) {
                    IShellItem* batch[10]{};
                    ULONG count = 0;
                    DWORD t0 = GetTickCount();
                    while (outPaths.size() < 10 && (GetTickCount() - t0) < 240 &&
                           SUCCEEDED(entries->Next(ARRAYSIZE(batch), batch, &count)) && count > 0) {
                        for (ULONG i = 0; i < count; i++) {
                            IShellItem* item = batch[i];
                            if (!item) continue;
                            PWSTR fsPath = nullptr;
                            if (outPaths.size() < 10 && SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &fsPath)) && fsPath) {
                                outPaths.emplace_back(fsPath);
                                CoTaskMemFree(fsPath);
                            }
                            SafeRelease(item);
                        }
                    }
                }
            }
        }
    }

    if (pidl) CoTaskMemFree(pidl);
    SafeRelease(entries);
    SafeRelease(searchFolder);
    SafeRelease(scope);
    SafeRelease(cond);
    SafeRelease(condFac);
    SafeRelease(factory);
    return !outPaths.empty();
}

inline bool QueryWindowsSearchIndex(const std::wstring& query, std::vector<std::wstring>& outPaths) {
    outPaths.clear();
    if (QueryWindowsSearchIndexOp(query, kCopWordStartsWith, outPaths)) return true;
    return QueryWindowsSearchIndexOp(query, kCopValueContains, outPaths);
}

// Shared Catalog State owned on ToolUI thread
inline std::vector<CatalogApp> g_catalogApps;
inline HANDLE g_appsLoaderThread = nullptr;
inline std::atomic<bool> g_catalogCancel{false};

inline std::atomic<uint64_t> g_spotSearchGen{0};
inline std::mutex g_spotThreadMtx;
inline HANDLE g_spotFileThread = nullptr;

inline constexpr wchar_t kSpotlightClass[] = L"MacMaster_Spotlight_v1";
inline constexpr wchar_t kLaunchpadClass[] = L"MacMaster_Launchpad_v1";

struct SpotlightState {
    HWND hwnd = nullptr;
    HWND edit = nullptr;
    bool visible = false;
    UINT dpi = 96;

    std::wstring query;
    std::vector<SpotlightResultItem> results;
    std::vector<std::wstring> fileResults;
    int selectedIdx = 0;
    bool copiedFeedback = false;

    ID2D1HwndRenderTarget* rt = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    IDWriteTextFormat* fmtTitle = nullptr;
    IDWriteTextFormat* fmtSub = nullptr;
    IDWriteTextFormat* fmtBadge = nullptr;
    std::unordered_map<int, ID2D1Bitmap*> appBmpCache;

    void Release() {
        for (auto& kv : appBmpCache) SafeRelease(kv.second);
        appBmpCache.clear();
        SafeRelease(fmtBadge);
        SafeRelease(fmtSub);
        SafeRelease(fmtTitle);
        SafeRelease(brush);
        SafeRelease(rt);
    }
};

struct LaunchpadState {
    HWND hwnd = nullptr;
    HWND searchEdit = nullptr;
    bool visible = false;
    UINT dpi = 96;

    std::wstring filter;
    std::vector<int> filteredIndices;
    int page = 0;
    int totalPages = 1;
    int hoverSlot = -1;

    ID2D1HwndRenderTarget* rt = nullptr;
    ID2D1SolidColorBrush* brush = nullptr;
    IDWriteTextFormat* fmtLabel = nullptr;
    IDWriteTextFormat* fmtEmpty = nullptr;
    std::vector<ID2D1Bitmap*> appBmps;
    std::vector<RECT> slotRects;
    std::vector<RECT> dotRects;

    void ReleaseBitmaps() {
        for (auto*& bmp : appBmps) SafeRelease(bmp);
        appBmps.clear();
    }
    void Release() {
        ReleaseBitmaps();
        SafeRelease(fmtEmpty);
        SafeRelease(fmtLabel);
        SafeRelease(brush);
        SafeRelease(rt);
    }
};

inline SpotlightState g_spot;
inline LaunchpadState g_lp;

inline void RebuildSpotlightResults();
inline void UpdateSpotlightWindowBounds();
inline void RebuildLaunchpadFilter();
inline void TriggerAsyncFileSearch(const std::wstring& q);

struct QuickSettingDef {
    PCWSTR title;
    PCWSTR keywords;
    PCWSTR uri;
    int sysCmdId;
};

inline const std::vector<QuickSettingDef>& GetSpotlightQuickActions() {
    static const std::vector<QuickSettingDef> defs = {
        {L"MAC-MASTER Settings…", L"mac master settings dock menu bar liquid glass", nullptr, 100},
        {L"Wi-Fi & Network Settings", L"wifi internet wireless network ethernet", L"ms-settings:network-wifi", 0},
        {L"Bluetooth & Devices", L"bluetooth bt pair headphones keyboard", L"ms-settings:bluetooth", 0},
        {L"Sound & Output Devices", L"sound audio volume speaker microphone", L"ms-settings:sound", 0},
        {L"Display & Brightness", L"display screen resolution refresh hdr brightness", L"ms-settings:display", 0},
        {L"Night Light", L"night light blue warmth color filter", L"ms-settings:nightlight", 0},
        {L"Power & Battery", L"power battery energy saver sleep", L"ms-settings:powersleep", 0},
        {L"Colors & Personalization", L"theme dark mode light accent wallpaper", L"ms-settings:personalization-colors", 0},
        {L"Windows Update", L"update windows patch check", L"ms-settings:windowsupdate", 0},
        {L"Installed Apps", L"apps uninstall programs features", L"ms-settings:appsfeatures", 0},
        {L"Open Recycle Bin", L"trash recycle bin deleted", L"shell:RecycleBinFolder", 0},
        {L"Force Quit Applications…", L"force quit kill hang process", nullptr, 101},
        {L"Lock Screen", L"lock screen sleep security", nullptr, 102},
        {L"Sleep PC", L"sleep suspend standby", nullptr, 103},
    };
    return defs;
}

inline void ExecuteSpotlightResult(const SpotlightResultItem& item) {
    if (item.kind == SpotlightResultItem::Calc) {
        if (OpenClipboard(g_spot.hwnd)) {
            EmptyClipboard();
            size_t bytes = (item.subtitle.size() + 1) * sizeof(wchar_t);
            HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes);
            if (hg) {
                void* p = GlobalLock(hg);
                if (p) {
                    memcpy(p, item.subtitle.c_str(), bytes);
                    GlobalUnlock(hg);
                    SetClipboardData(CF_UNICODETEXT, hg);
                }
            }
            CloseClipboard();
        }
        g_spot.copiedFeedback = true;
        InvalidateRect(g_spot.hwnd, nullptr, FALSE);
        SetTimer(g_spot.hwnd, kSpotCopiedClearTimer, 900, nullptr);
        return;
    }

    ShowWindow(g_spot.hwnd, SW_HIDE);
    g_spot.visible = false;

    if (item.kind == SpotlightResultItem::SysCmd) {
        if (item.sysCmdId == 100) ToggleSettingsWindow();
        else if (item.sysCmdId == 101) ShowForceQuitWindow();
        else if (item.sysCmdId == 102) LockWorkStation();
        else if (item.sysCmdId == 103 && g_sys.pSetSuspendState) g_sys.pSetSuspendState(FALSE, FALSE, FALSE);
        return;
    }
    if (!item.target.empty()) {
        ShellExecuteW(nullptr, L"open", item.target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    }
}

inline void RebuildSpotlightResults() {
    g_spot.results.clear();
    std::wstring q = g_spot.query;
    while (!q.empty() && std::iswspace(q.front())) q.erase(q.begin());
    while (!q.empty() && std::iswspace(q.back())) q.pop_back();
    if (q.empty()) {
        g_spot.selectedIdx = 0;
        UpdateSpotlightWindowBounds();
        return;
    }

    std::wstring calcRes;
    if (TryEvaluateSpotlightMath(q, calcRes)) {
        g_spot.results.push_back({SpotlightResultItem::Calc, L"= " + calcRes, calcRes, {}, 0, -1});
    }

    std::wstring low = ToLower(q);
    // Match installed apps (prefix matches prioritized cleanly over substring matches)
    std::vector<int> prefixMatches, subMatches;
    for (int i = 0; i < static_cast<int>(g_catalogApps.size()); i++) {
        const auto& app = g_catalogApps[i];
        size_t pos = app.nameLower.find(low);
        if (pos == 0) prefixMatches.push_back(i);
        else if (pos != std::wstring::npos) subMatches.push_back(i);
    }
    for (int idx : prefixMatches) {
        if (g_spot.results.size() >= 6) break;
        g_spot.results.push_back({SpotlightResultItem::App, g_catalogApps[idx].name, L"Application", g_catalogApps[idx].target, 0, idx});
    }
    for (int idx : subMatches) {
        if (g_spot.results.size() >= 6) break;
        g_spot.results.push_back({SpotlightResultItem::App, g_catalogApps[idx].name, L"Application", g_catalogApps[idx].target, 0, idx});
    }

    // Match Windows Settings & quick system commands
    for (const auto& qs : GetSpotlightQuickActions()) {
        if (g_spot.results.size() >= 9) break;
        std::wstring titleLow = ToLower(qs.title);
        std::wstring kwLow = qs.keywords ? qs.keywords : L"";
        if (titleLow.find(low) != std::wstring::npos || kwLow.find(low) != std::wstring::npos) {
            SpotlightResultItem r;
            r.kind = (qs.sysCmdId != 0) ? SpotlightResultItem::SysCmd : SpotlightResultItem::QuickAction;
            r.title = qs.title;
            r.subtitle = (qs.sysCmdId != 0) ? L"System Action" : L"System Settings";
            r.target = qs.uri ? qs.uri : L"";
            r.sysCmdId = qs.sysCmdId;
            g_spot.results.push_back(std::move(r));
        }
    }

    // Append async Windows Search / folder scan hits
    for (const auto& path : g_spot.fileResults) {
        if (g_spot.results.size() >= 11) break;
        PCWSTR base = wcsrchr(path.c_str(), L'\\');
        std::wstring name = base ? (base + 1) : path;
        g_spot.results.push_back({SpotlightResultItem::File, name, path, path, 0, -1});
    }

    if (g_spot.selectedIdx >= static_cast<int>(g_spot.results.size())) {
        g_spot.selectedIdx = std::max(0, static_cast<int>(g_spot.results.size()) - 1);
    }
    UpdateSpotlightWindowBounds();
}

inline void UpdateSpotlightWindowBounds() {
    if (!g_spot.hwnd || !g_spot.visible) return;
    POINT cur{};
    GetCursorPos(&cur);
    HMONITOR mon = MonitorFromPoint(cur, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    UINT dx = 96, dy = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy);
    g_spot.dpi = dx;

    int winW = MulDiv(620, dx, 96);
    int searchH = MulDiv(56, dx, 96);
    int rows = static_cast<int>(g_spot.results.size());
    int listH = rows > 0 ? (MulDiv(12 + rows * 44, dx, 96)) : 0;
    int winH = std::min(MulDiv(500, dx, 96), searchH + listH);

    int x = mi.rcWork.left + ((mi.rcWork.right - mi.rcWork.left) - winW) / 2;
    int y = mi.rcWork.top + std::max<int>(MulDiv(90, dx, 96), static_cast<int>((mi.rcWork.bottom - mi.rcWork.top) / 4));
    SetWindowPos(g_spot.hwnd, HWND_TOPMOST, x, y, winW, winH, SWP_SHOWWINDOW);
    if (g_spot.edit) {
        int pad = MulDiv(46, dx, 96);
        int ey = MulDiv(14, dx, 96);
        SetWindowPos(g_spot.edit, nullptr, pad, ey, winW - pad - MulDiv(24, dx, 96), MulDiv(28, dx, 96), SWP_NOZORDER | SWP_NOACTIVATE);
    }
    InvalidateRect(g_spot.hwnd, nullptr, FALSE);
}

inline DWORD WINAPI AsyncSpotlightFileSearchProc(LPVOID param) {
    struct Job { uint64_t gen; std::wstring query; };
    std::unique_ptr<Job> job(static_cast<Job*>(param));
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    auto* payload = new SearchFolderFilesPayload();
    payload->generation = job->gen;
    if (g_spotSearchGen.load() == job->gen && job->query.size() >= 2) {
        if (!QueryWindowsSearchIndex(job->query, payload->paths) && g_spotSearchGen.load() == job->gen) {
            std::wstring low = ToLower(job->query);
            DWORD t0 = GetTickCount();
            for (const KNOWNFOLDERID& kf : {FOLDERID_Desktop, FOLDERID_Documents, FOLDERID_Downloads}) {
                if (g_spotSearchGen.load() != job->gen || payload->paths.size() >= 10) break;
                PWSTR p = nullptr;
                if (SUCCEEDED(SHGetKnownFolderPath(kf, 0, nullptr, &p)) && p) {
                    FallbackScanFolderShallow(p, low, 0, t0, payload->paths, g_spotSearchGen, job->gen);
                    CoTaskMemFree(p);
                }
            }
        }
    }

    CoUninitialize();
    if (!g_unloading.load() && g_spot.hwnd && IsWindow(g_spot.hwnd) && g_spotSearchGen.load() == job->gen) {
        if (!PostMessageW(g_spot.hwnd, WM_APP_SPOTLIGHT_FILES_READY, 0, reinterpret_cast<LPARAM>(payload))) {
            delete payload;
        }
    } else {
        delete payload;
    }
    return 0;
}

inline void TriggerAsyncFileSearch(const std::wstring& q) {
    uint64_t nextGen = ++g_spotSearchGen;
    g_spot.fileResults.clear();
    if (q.size() < 2) return;

    struct Job { uint64_t gen; std::wstring query; };
    auto* j = new Job{nextGen, q};
    HANDLE h = CreateThread(nullptr, 0, AsyncSpotlightFileSearchProc, j, 0, nullptr);
    if (h) {
        std::lock_guard<std::mutex> lk(g_spotThreadMtx);
        if (g_spotFileThread) CloseHandle(g_spotFileThread);
        g_spotFileThread = h;
    } else {
        delete j;
    }
}

inline void PaintSpotlight() {
    if (!g_spot.hwnd || !EnsureGraphicsFactories()) return;
    RECT rc{};
    GetClientRect(g_spot.hwnd, &rc);
    if (rc.right <= 0 || rc.bottom <= 0) return;

    UINT wPx = static_cast<UINT>(std::max<LONG>(1, rc.right - rc.left));
    UINT hPx = static_cast<UINT>(std::max<LONG>(1, rc.bottom - rc.top));
    if (!g_spot.rt) {
        if (!CreateD2dHwndRt(g_spot.hwnd, wPx, hPx, &g_spot.rt)) return;
        g_spot.rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        g_spot.rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1), &g_spot.brush);
        g_spot.fmtTitle = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_SEMI_BOLD, 14.0f, DWRITE_TEXT_ALIGNMENT_LEADING);
        g_spot.fmtSub = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_REGULAR, 11.5f, DWRITE_TEXT_ALIGNMENT_LEADING);
        g_spot.fmtBadge = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_SEMI_BOLD, 11.0f, DWRITE_TEXT_ALIGNMENT_TRAILING);
    } else if (g_spot.rt->GetPixelSize().width != wPx || g_spot.rt->GetPixelSize().height != hPx) {
        g_spot.rt->Resize(D2D1::SizeU(wPx, hPx));
    }

    const auto& pal = g_theme.palette;
    float s = std::max(1.0f, g_spot.dpi / 96.0f);
    float w = static_cast<float>(rc.right - rc.left);
    float h = static_cast<float>(rc.bottom - rc.top);

    g_spot.rt->BeginDraw();
    g_spot.rt->Clear(D2D1::ColorF(0, 0, 0, 0));
    DrawLiquidGlassCard(g_spot.rt, g_spot.brush, D2D1::RectF(1.0f, 1.0f, w - 1.0f, h - 1.0f), 16.0f * s, pal, true, 0.96f);

    // Search magnifier glyph on left
    g_spot.brush->SetColor(ToD2d(pal.textSecondary));
    g_spot.rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(22.0f * s, 26.0f * s), 6.5f * s, 6.5f * s), g_spot.brush, 1.8f * s);
    g_spot.rt->DrawLine(D2D1::Point2F(27.0f * s, 31.0f * s), D2D1::Point2F(32.5f * s, 36.5f * s), g_spot.brush, 2.0f * s);

    if (!g_spot.results.empty()) {
        float rowTop = 56.0f * s;
        g_spot.brush->SetColor(ToD2d(pal.borderInner));
        g_spot.rt->DrawLine(D2D1::Point2F(14.0f * s, rowTop), D2D1::Point2F(w - 14.0f * s, rowTop), g_spot.brush, 1.0f);

        float cy = rowTop + 6.0f * s;
        for (int i = 0; i < static_cast<int>(g_spot.results.size()); i++) {
            const auto& item = g_spot.results[i];
            float rowH = 42.0f * s;
            if (cy + rowH > h - 6.0f * s) break;
            D2D1_RECT_F rr = D2D1::RectF(10.0f * s, cy, w - 10.0f * s, cy + rowH);
            if (i == g_spot.selectedIdx) {
                g_spot.brush->SetColor(ToD2d(pal.accent, 0.28f));
                g_spot.rt->FillRoundedRectangle(D2D1::RoundedRect(rr, 9.0f * s, 9.0f * s), g_spot.brush);
            }

            // Icon box
            D2D1_RECT_F ir = D2D1::RectF(rr.left + 10.0f * s, cy + 7.0f * s, rr.left + 38.0f * s, cy + 35.0f * s);
            if (item.appIdx >= 0 && item.appIdx < static_cast<int>(g_catalogApps.size()) &&
                !g_catalogApps[item.appIdx].argbPixels.empty()) {
                ID2D1Bitmap* bmp = nullptr;
                auto it = g_spot.appBmpCache.find(item.appIdx);
                if (it != g_spot.appBmpCache.end()) {
                    bmp = it->second;
                } else {
                    const auto& app = g_catalogApps[item.appIdx];
                    D2D1_BITMAP_PROPERTIES bp = D2D1::BitmapProperties(
                        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
                    if (SUCCEEDED(g_spot.rt->CreateBitmap(D2D1::SizeU(48, 48), app.argbPixels.data(), 48 * 4, bp, &bmp)) && bmp) {
                        g_spot.appBmpCache[item.appIdx] = bmp;
                    }
                }
                if (bmp) g_spot.rt->DrawBitmap(bmp, ir);
            } else {
                g_spot.brush->SetColor(ToD2d(item.kind == SpotlightResultItem::Calc ? pal.accentOrange : pal.controlTileHover));
                g_spot.rt->FillRoundedRectangle(D2D1::RoundedRect(ir, 7.0f * s, 7.0f * s), g_spot.brush);
            }

            g_spot.brush->SetColor(ToD2d(pal.textPrimary));
            if (g_spot.fmtTitle) {
                g_spot.rt->DrawText(item.title.c_str(), static_cast<UINT32>(item.title.size()), g_spot.fmtTitle,
                                    D2D1::RectF(ir.right + 12.0f * s, cy + 2.0f * s, rr.right - 130.0f * s, cy + 23.0f * s), g_spot.brush);
            }
            g_spot.brush->SetColor(ToD2d(pal.textSecondary));
            std::wstring sub = (item.kind == SpotlightResultItem::Calc && g_spot.copiedFeedback) ? L"Copied to Clipboard!" : item.subtitle;
            if (g_spot.fmtSub) {
                g_spot.rt->DrawText(sub.c_str(), static_cast<UINT32>(sub.size()), g_spot.fmtSub,
                                    D2D1::RectF(ir.right + 12.0f * s, cy + 20.0f * s, rr.right - 130.0f * s, cy + 39.0f * s), g_spot.brush);
            }
            if (g_spot.fmtBadge) {
                PCWSTR badge = item.kind == SpotlightResultItem::Calc ? L"Calculator" :
                               item.kind == SpotlightResultItem::App ? L"App" :
                               item.kind == SpotlightResultItem::File ? L"File" : L"Action";
                g_spot.brush->SetColor(ToD2d(pal.textTertiary));
                g_spot.rt->DrawText(badge, static_cast<UINT32>(wcslen(badge)), g_spot.fmtBadge,
                                    D2D1::RectF(rr.right - 125.0f * s, cy, rr.right - 12.0f * s, cy + rowH), g_spot.brush);
            }
            cy += rowH + 2.0f * s;
        }
    }

    if (g_spot.rt->EndDraw() == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        g_spot.Release();
    }
}

inline LRESULT CALLBACK SpotlightEditSubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR, DWORD_PTR) {
    if (msg == WM_KEYDOWN) {
        if (wParam == VK_ESCAPE) {
            ShowWindow(g_spot.hwnd, SW_HIDE);
            g_spot.visible = false;
            return 0;
        }
        if (wParam == VK_DOWN) {
            if (!g_spot.results.empty()) {
                g_spot.selectedIdx = (g_spot.selectedIdx + 1) % static_cast<int>(g_spot.results.size());
                InvalidateRect(g_spot.hwnd, nullptr, FALSE);
            }
            return 0;
        }
        if (wParam == VK_UP) {
            if (!g_spot.results.empty()) {
                g_spot.selectedIdx = (g_spot.selectedIdx - 1 + static_cast<int>(g_spot.results.size())) %
                                     static_cast<int>(g_spot.results.size());
                InvalidateRect(g_spot.hwnd, nullptr, FALSE);
            }
            return 0;
        }
        if (wParam == VK_RETURN) {
            if (g_spot.selectedIdx >= 0 && g_spot.selectedIdx < static_cast<int>(g_spot.results.size())) {
                ExecuteSpotlightResult(g_spot.results[g_spot.selectedIdx]);
            }
            return 0;
        }
    } else if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(hwnd, SpotlightEditSubclassProc, 1);
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

inline LRESULT CALLBACK SpotlightWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_CTLCOLOREDIT: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            const auto& pal = g_theme.palette;
            SetTextColor(hdc, RGB(static_cast<BYTE>(pal.textPrimary.r * 255),
                                  static_cast<BYTE>(pal.textPrimary.g * 255),
                                  static_cast<BYTE>(pal.textPrimary.b * 255)));
            SetBkMode(hdc, TRANSPARENT);
            return reinterpret_cast<LRESULT>(GetStockObject(NULL_BRUSH));
        }
        case WM_COMMAND:
            if (HIWORD(wParam) == EN_CHANGE && reinterpret_cast<HWND>(lParam) == g_spot.edit) {
                wchar_t buf[256]{};
                GetWindowTextW(g_spot.edit, buf, ARRAYSIZE(buf));
                g_spot.query = buf;
                g_spot.copiedFeedback = false;
                RebuildSpotlightResults();
                SetTimer(hwnd, kSpotSearchDebounceTimer, 80, nullptr);
            }
            return 0;
        case WM_TIMER:
            if (wParam == kSpotSearchDebounceTimer) {
                KillTimer(hwnd, kSpotSearchDebounceTimer);
                TriggerAsyncFileSearch(g_spot.query);
                return 0;
            }
            if (wParam == kSpotCopiedClearTimer) {
                KillTimer(hwnd, kSpotCopiedClearTimer);
                g_spot.copiedFeedback = false;
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            break;
        case WM_APP_SPOTLIGHT_FILES_READY: {
            std::unique_ptr<SearchFolderFilesPayload> p(reinterpret_cast<SearchFolderFilesPayload*>(lParam));
            if (p && p->generation == g_spotSearchGen.load()) {
                g_spot.fileResults = std::move(p->paths);
                RebuildSpotlightResults();
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            int my = GET_Y_LPARAM(lParam);
            float s = std::max(1.0f, g_spot.dpi / 96.0f);
            float rowTop = 62.0f * s;
            float rowStep = 44.0f * s;
            if (my >= static_cast<int>(rowTop) && !g_spot.results.empty()) {
                int idx = static_cast<int>((my - rowTop) / rowStep);
                if (idx >= 0 && idx < static_cast<int>(g_spot.results.size())) {
                    g_spot.selectedIdx = idx;
                    ExecuteSpotlightResult(g_spot.results[idx]);
                }
            }
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE && g_spot.visible) {
                ShowWindow(hwnd, SW_HIDE);
                g_spot.visible = false;
            }
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hwnd, &ps);
            PaintSpotlight();
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_DESTROY:
            KillTimer(hwnd, kSpotSearchDebounceTimer);
            KillTimer(hwnd, kSpotCopiedClearTimer);
            g_spot.Release();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ---- Launchpad 7x5 Grid Overlay ----

inline void RebuildLaunchpadFilter() {
    g_lp.filteredIndices.clear();
    std::wstring low = ToLower(g_lp.filter);
    for (int i = 0; i < static_cast<int>(g_catalogApps.size()); i++) {
        if (low.empty() || g_catalogApps[i].nameLower.find(low) != std::wstring::npos) {
            g_lp.filteredIndices.push_back(i);
        }
    }
    constexpr int perPage = 35;  // 7 columns x 5 rows
    g_lp.totalPages = std::max(1, static_cast<int>((g_lp.filteredIndices.size() + perPage - 1) / perPage));
    g_lp.page = std::clamp(g_lp.page, 0, g_lp.totalPages - 1);
    g_lp.hoverSlot = -1;
}

inline void PaintLaunchpad() {
    if (!g_lp.hwnd || !EnsureGraphicsFactories()) return;
    RECT rc{};
    GetClientRect(g_lp.hwnd, &rc);
    if (rc.right <= 0 || rc.bottom <= 0) return;

    UINT wPx = static_cast<UINT>(std::max<LONG>(1, rc.right - rc.left));
    UINT hPx = static_cast<UINT>(std::max<LONG>(1, rc.bottom - rc.top));
    if (!g_lp.rt) {
        if (!CreateD2dHwndRt(g_lp.hwnd, wPx, hPx, &g_lp.rt)) return;
        g_lp.rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
        g_lp.rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1), &g_lp.brush);
        g_lp.fmtLabel = CreateTextFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_MEDIUM, 13.0f, DWRITE_TEXT_ALIGNMENT_CENTER);
        if (g_lp.fmtLabel) g_lp.fmtLabel->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
        g_lp.fmtEmpty = CreateTextFmt(L"Segoe UI Variable Display", DWRITE_FONT_WEIGHT_SEMI_BOLD, 18.0f, DWRITE_TEXT_ALIGNMENT_CENTER);
    } else if (g_lp.rt->GetPixelSize().width != wPx || g_lp.rt->GetPixelSize().height != hPx) {
        g_lp.rt->Resize(D2D1::SizeU(wPx, hPx));
    }

    if (g_lp.appBmps.size() != g_catalogApps.size()) {
        g_lp.ReleaseBitmaps();
        g_lp.appBmps.resize(g_catalogApps.size(), nullptr);
        D2D1_BITMAP_PROPERTIES bp = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
        for (size_t i = 0; i < g_catalogApps.size(); i++) {
            if (!g_catalogApps[i].argbPixels.empty()) {
                g_lp.rt->CreateBitmap(D2D1::SizeU(48, 48), g_catalogApps[i].argbPixels.data(), 48 * 4, bp, &g_lp.appBmps[i]);
            }
        }
    }

    const auto& pal = g_theme.palette;
    float s = std::max(1.0f, g_lp.dpi / 96.0f);
    float w = static_cast<float>(rc.right - rc.left);
    float h = static_cast<float>(rc.bottom - rc.top);

    g_lp.slotRects.clear();
    g_lp.dotRects.clear();

    g_lp.rt->BeginDraw();
    g_lp.rt->Clear(D2D1::ColorF(0.05f, 0.06f, 0.09f, 0.74f));

    // Top search pill outline
    float sw = 280.0f * s, sh = 34.0f * s;
    D2D1_RECT_F sRect = D2D1::RectF((w - sw) * 0.5f, 44.0f * s, (w + sw) * 0.5f, 44.0f * s + sh);
    DrawLiquidGlassCard(g_lp.rt, g_lp.brush, sRect, 17.0f * s, pal, false, 0.85f);

    if (g_lp.filteredIndices.empty()) {
        if (g_lp.fmtEmpty) {
            g_lp.brush->SetColor(D2D1::ColorF(0.9f, 0.92f, 0.95f, 0.7f));
            PCWSTR msg = g_catalogApps.empty() ? L"Indexing Applications…" : L"No Matching Applications";
            g_lp.rt->DrawText(msg, static_cast<UINT32>(wcslen(msg)), g_lp.fmtEmpty,
                              D2D1::RectF(0, 120.0f * s, w, h - 80.0f * s), g_lp.brush);
        }
    } else {
        constexpr int cols = 7, rows = 5;
        float gridW = std::min(w * 0.82f, 1180.0f * s);
        float gridH = std::max(360.0f * s, h - 180.0f * s);
        float gridX = (w - gridW) * 0.5f;
        float gridY = 104.0f * s;
        float cellW = gridW / cols;
        float cellH = gridH / rows;
        float iconSz = 64.0f * s;

        int baseIdx = g_lp.page * (cols * rows);
        for (int slot = 0; slot < cols * rows; slot++) {
            int listPos = baseIdx + slot;
            if (listPos >= static_cast<int>(g_lp.filteredIndices.size())) break;
            int appIdx = g_lp.filteredIndices[listPos];
            const auto& app = g_catalogApps[appIdx];

            int r = slot / cols, c = slot % cols;
            float cx = gridX + (c + 0.5f) * cellW;
            float cy = gridY + r * cellH;
            float curIcon = (slot == g_lp.hoverSlot) ? (iconSz * 1.12f) : iconSz;

            RECT hit{
                static_cast<LONG>(cx - cellW * 0.42f),
                static_cast<LONG>(cy + 6.0f * s),
                static_cast<LONG>(cx + cellW * 0.42f),
                static_cast<LONG>(cy + cellH - 8.0f * s),
            };
            g_lp.slotRects.push_back(hit);

            D2D1_RECT_F ir = D2D1::RectF(cx - curIcon * 0.5f, cy + 14.0f * s - (curIcon - iconSz) * 0.5f,
                                          cx + curIcon * 0.5f, cy + 14.0f * s + iconSz + (curIcon - iconSz) * 0.5f);
            if (slot == g_lp.hoverSlot) {
                g_lp.brush->SetColor(D2D1::ColorF(1, 1, 1, 0.14f));
                g_lp.rt->FillRoundedRectangle(D2D1::RoundedRect(
                    D2D1::RectF(static_cast<float>(hit.left), static_cast<float>(hit.top), static_cast<float>(hit.right), static_cast<float>(hit.bottom)),
                    14.0f * s, 14.0f * s), g_lp.brush);
            }
            if (appIdx < static_cast<int>(g_lp.appBmps.size()) && g_lp.appBmps[appIdx]) {
                g_lp.rt->DrawBitmap(g_lp.appBmps[appIdx], ir);
            } else {
                g_lp.brush->SetColor(ToD2d(pal.accent, 0.8f));
                g_lp.rt->FillRoundedRectangle(D2D1::RoundedRect(ir, 14.0f * s, 14.0f * s), g_lp.brush);
            }

            if (g_lp.fmtLabel) {
                g_lp.brush->SetColor(D2D1::ColorF(0.96f, 0.97f, 0.99f, 0.96f));
                g_lp.rt->DrawText(app.name.c_str(), static_cast<UINT32>(app.name.size()), g_lp.fmtLabel,
                                  D2D1::RectF(cx - cellW * 0.45f, ir.bottom + 8.0f * s, cx + cellW * 0.45f, cy + cellH - 4.0f * s), g_lp.brush);
            }
        }
    }

    // Page indicator dots
    if (g_lp.totalPages > 1) {
        float dotGap = 18.0f * s;
        float dotsW = (g_lp.totalPages - 1) * dotGap;
        float dx0 = (w - dotsW) * 0.5f;
        float dy = h - 46.0f * s;
        for (int p = 0; p < g_lp.totalPages; p++) {
            float px = dx0 + p * dotGap;
            g_lp.brush->SetColor(p == g_lp.page ? D2D1::ColorF(1, 1, 1, 0.95f) : D2D1::ColorF(1, 1, 1, 0.35f));
            g_lp.rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(px, dy), 4.0f * s, 4.0f * s), g_lp.brush);
            g_lp.dotRects.push_back({static_cast<LONG>(px - 8 * s), static_cast<LONG>(dy - 8 * s),
                                     static_cast<LONG>(px + 8 * s), static_cast<LONG>(dy + 8 * s)});
        }
    }

    if (g_lp.rt->EndDraw() == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        g_lp.Release();
    }
}

inline LRESULT CALLBACK LaunchpadEditSubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR, DWORD_PTR) {
    if (msg == WM_KEYDOWN) {
        if (wParam == VK_ESCAPE) {
            ShowWindow(g_lp.hwnd, SW_HIDE);
            g_lp.visible = false;
            return 0;
        }
        if (wParam == VK_LEFT && g_lp.filter.empty()) {
            if (g_lp.page > 0) { g_lp.page--; InvalidateRect(g_lp.hwnd, nullptr, FALSE); }
            return 0;
        }
        if (wParam == VK_RIGHT && g_lp.filter.empty()) {
            if (g_lp.page + 1 < g_lp.totalPages) { g_lp.page++; InvalidateRect(g_lp.hwnd, nullptr, FALSE); }
            return 0;
        }
        if (wParam == VK_RETURN && !g_lp.filteredIndices.empty()) {
            int appIdx = g_lp.filteredIndices[g_lp.page * 35];
            ShowWindow(g_lp.hwnd, SW_HIDE);
            g_lp.visible = false;
            ShellExecuteW(nullptr, L"open", g_catalogApps[appIdx].target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            return 0;
        }
    } else if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(hwnd, LaunchpadEditSubclassProc, 1);
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

inline LRESULT CALLBACK LaunchpadWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_CTLCOLOREDIT: {
            HDC hdc = reinterpret_cast<HDC>(wParam);
            SetTextColor(hdc, RGB(245, 247, 252));
            SetBkMode(hdc, TRANSPARENT);
            return reinterpret_cast<LRESULT>(GetStockObject(NULL_BRUSH));
        }
        case WM_COMMAND:
            if (HIWORD(wParam) == EN_CHANGE && reinterpret_cast<HWND>(lParam) == g_lp.searchEdit) {
                wchar_t buf[128]{};
                GetWindowTextW(g_lp.searchEdit, buf, ARRAYSIZE(buf));
                g_lp.filter = buf;
                g_lp.page = 0;
                RebuildLaunchpadFilter();
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_MOUSEWHEEL: {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            if (delta < 0 && g_lp.page + 1 < g_lp.totalPages) g_lp.page++;
            else if (delta > 0 && g_lp.page > 0) g_lp.page--;
            g_lp.hoverSlot = -1;
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        }
        case WM_MOUSEMOVE: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int found = -1;
            for (int i = 0; i < static_cast<int>(g_lp.slotRects.size()); i++) {
                if (PtInRect(&g_lp.slotRects[i], pt)) { found = i; break; }
            }
            if (found != g_lp.hoverSlot) {
                g_lp.hoverSlot = found;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONDOWN: {
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            for (int i = 0; i < static_cast<int>(g_lp.dotRects.size()); i++) {
                if (PtInRect(&g_lp.dotRects[i], pt)) {
                    g_lp.page = i;
                    InvalidateRect(hwnd, nullptr, FALSE);
                    return 0;
                }
            }
            for (int i = 0; i < static_cast<int>(g_lp.slotRects.size()); i++) {
                if (PtInRect(&g_lp.slotRects[i], pt)) {
                    int listPos = g_lp.page * 35 + i;
                    if (listPos < static_cast<int>(g_lp.filteredIndices.size())) {
                        int appIdx = g_lp.filteredIndices[listPos];
                        ShowWindow(hwnd, SW_HIDE);
                        g_lp.visible = false;
                        ShellExecuteW(nullptr, L"open", g_catalogApps[appIdx].target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                        return 0;
                    }
                }
            }
            // Clicking empty Launchpad backdrop closes Launchpad just like macOS.
            ShowWindow(hwnd, SW_HIDE);
            g_lp.visible = false;
            return 0;
        }
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE && g_lp.visible) {
                ShowWindow(hwnd, SW_HIDE);
                g_lp.visible = false;
            }
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            BeginPaint(hwnd, &ps);
            PaintLaunchpad();
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_DESTROY:
            g_lp.Release();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

inline DWORD WINAPI LoadCatalogAppsThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    auto* apps = new std::vector<CatalogApp>();
    EnumerateInstalledApps(*apps, g_catalogCancel);
    CoUninitialize();
    if (!g_catalogCancel.load() && g_spot.hwnd && IsWindow(g_spot.hwnd)) {
        if (!PostMessageW(g_spot.hwnd, WM_APP_APPS_CATALOG_READY, 0, reinterpret_cast<LPARAM>(apps))) {
            delete apps;
        }
    } else {
        delete apps;
    }
    return 0;
}

inline LRESULT CALLBACK SpotlightCatalogProxyProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR, DWORD_PTR) {
    if (msg == WM_APP_APPS_CATALOG_READY && lParam) {
        std::unique_ptr<std::vector<CatalogApp>> loaded(reinterpret_cast<std::vector<CatalogApp>*>(lParam));
        g_catalogApps = std::move(*loaded);
        g_spot.Release();
        g_lp.ReleaseBitmaps();
        if (g_spot.visible) RebuildSpotlightResults();
        RebuildLaunchpadFilter();
        if (g_lp.visible) InvalidateRect(g_lp.hwnd, nullptr, FALSE);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(hwnd, SpotlightCatalogProxyProc, 2);
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

inline void InitSpotlightAndLaunchpadWindows() {
    auto regOverlay = [](PCWSTR cls, WNDPROC proc) -> bool {
        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc = proc;
        wc.hInstance = g_hMod;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = cls;
        return RegisterClassExW(&wc) || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
    };

    if (regOverlay(kSpotlightClass, SpotlightWndProc)) {
        g_spot.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kSpotlightClass, L"Spotlight", WS_POPUP,
                                      0, 0, 620, 56, nullptr, nullptr, g_hMod, nullptr);
        if (g_spot.hwnd) {
            g_theme.ApplyWindowBackdrop(g_spot.hwnd, true, true);
            SetWindowSubclass(g_spot.hwnd, SpotlightCatalogProxyProc, 2, 0);
            g_spot.edit = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                          46, 14, 540, 28, g_spot.hwnd, nullptr, g_hMod, nullptr);
            if (g_spot.edit) {
                SendMessageW(g_spot.edit, EM_SETCUEBANNER, TRUE, reinterpret_cast<LPARAM>(L"Spotlight Search"));
                SetWindowSubclass(g_spot.edit, SpotlightEditSubclassProc, 1, 0);
            }
        }
    }

    if (regOverlay(kLaunchpadClass, LaunchpadWndProc)) {
        g_lp.hwnd = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, kLaunchpadClass, L"Launchpad", WS_POPUP,
                                    0, 0, 800, 600, nullptr, nullptr, g_hMod, nullptr);
        if (g_lp.hwnd) {
            g_theme.ApplyWindowBackdrop(g_lp.hwnd, false, false);
            g_lp.searchEdit = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL | ES_CENTER,
                                               260, 48, 260, 24, g_lp.hwnd, nullptr, g_hMod, nullptr);
            if (g_lp.searchEdit) {
                SendMessageW(g_lp.searchEdit, EM_SETCUEBANNER, TRUE, reinterpret_cast<LPARAM>(L"Search Apps"));
                SetWindowSubclass(g_lp.searchEdit, LaunchpadEditSubclassProc, 1, 0);
            }
        }
    }

    g_catalogCancel.store(false);
    g_appsLoaderThread = CreateThread(nullptr, 0, LoadCatalogAppsThreadProc, nullptr, 0, nullptr);
}

inline void DestroySpotlightAndLaunchpadWindows() {
    g_catalogCancel.store(true);
    ++g_spotSearchGen;

    if (g_appsLoaderThread) {
        WaitForSingleObject(g_appsLoaderThread, 3000);
        CloseHandle(g_appsLoaderThread);
        g_appsLoaderThread = nullptr;
    }
    HANDLE fileThread = nullptr;
    {
        std::lock_guard<std::mutex> lk(g_spotThreadMtx);
        fileThread = g_spotFileThread;
        g_spotFileThread = nullptr;
    }
    if (fileThread) {
        WaitForSingleObject(fileThread, 2000);
        CloseHandle(fileThread);
    }

    if (g_lp.hwnd) { DestroyWindow(g_lp.hwnd); g_lp.hwnd = nullptr; }
    if (g_spot.hwnd) { DestroyWindow(g_spot.hwnd); g_spot.hwnd = nullptr; }
    UnregisterClassW(kLaunchpadClass, g_hMod);
    UnregisterClassW(kSpotlightClass, g_hMod);
    g_catalogApps.clear();
}

inline void ToggleSpotlightOverlay() {
    if (!g_spot.hwnd || !g_cfg.spotlightEnabled) return;
    if (g_spot.visible) {
        ShowWindow(g_spot.hwnd, SW_HIDE);
        g_spot.visible = false;
        return;
    }
    if (g_lp.visible && g_lp.hwnd) {
        ShowWindow(g_lp.hwnd, SW_HIDE);
        g_lp.visible = false;
    }
    g_theme.ApplyWindowBackdrop(g_spot.hwnd, true, true);
    g_spot.visible = true;
    g_spot.query.clear();
    g_spot.results.clear();
    g_spot.fileResults.clear();
    g_spot.selectedIdx = 0;
    if (g_spot.edit) SetWindowTextW(g_spot.edit, L"");
    UpdateSpotlightWindowBounds();
    SetForegroundWindow(g_spot.hwnd);
    if (g_spot.edit) SetFocus(g_spot.edit);
}

inline void ToggleLaunchpadOverlay() {
    if (!g_lp.hwnd || !g_cfg.spotlightEnabled) return;
    if (g_lp.visible) {
        ShowWindow(g_lp.hwnd, SW_HIDE);
        g_lp.visible = false;
        return;
    }
    if (g_spot.visible && g_spot.hwnd) {
        ShowWindow(g_spot.hwnd, SW_HIDE);
        g_spot.visible = false;
    }

    POINT cur{};
    GetCursorPos(&cur);
    HMONITOR mon = MonitorFromPoint(cur, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);
    UINT dx = 96, dy = 96;
    GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy);
    g_lp.dpi = dx;

    int monW = mi.rcMonitor.right - mi.rcMonitor.left;
    int monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
    float s = std::max(1.0f, dx / 96.0f);

    g_lp.filter.clear();
    g_lp.page = 0;
    RebuildLaunchpadFilter();
    g_theme.ApplyWindowBackdrop(g_lp.hwnd, false, false);
    g_lp.visible = true;

    SetWindowPos(g_lp.hwnd, HWND_TOPMOST, mi.rcMonitor.left, mi.rcMonitor.top, monW, monH, SWP_SHOWWINDOW);
    if (g_lp.searchEdit) {
        SetWindowTextW(g_lp.searchEdit, L"");
        int sw = static_cast<int>(260.0f * s);
        SetWindowPos(g_lp.searchEdit, nullptr, (monW - sw) / 2, static_cast<int>(49.0f * s), sw, static_cast<int>(24.0f * s), SWP_NOZORDER);
    }
    SetForegroundWindow(g_lp.hwnd);
    if (g_lp.searchEdit) SetFocus(g_lp.searchEdit);
    InvalidateRect(g_lp.hwnd, nullptr, FALSE);
}

}  // namespace MacMaster
// END PHASE2_SPOTLIGHT_LAUNCHPAD

// ============================================================================
// 9. PHASE 1 EXPLORER HOST (Dock, Tray Capture, OSD Suppression, Genie IPC)
// ============================================================================

namespace MacMaster::ExplorerHost {

using namespace MacMaster::Tokens;

namespace winrt {
using namespace ::winrt;
using namespace ::winrt::Windows::Foundation;
using namespace ::winrt::Windows::Foundation::Numerics;
using namespace ::winrt::Windows::UI;
using namespace ::winrt::Windows::UI::Composition;
using namespace ::winrt::Windows::UI::Xaml;
using namespace ::winrt::Windows::UI::Xaml::Controls;
using namespace ::winrt::Windows::UI::Xaml::Hosting;
using namespace ::winrt::Windows::UI::Xaml::Input;
using namespace ::winrt::Windows::UI::Xaml::Media;
}  // namespace winrt

#pragma pack(push, 4)
struct NotifyIconData32 {
    DWORD cbSize;
    DWORD hWnd;
    UINT uID;
    UINT uFlags;
    UINT uCallbackMessage;
    DWORD hIcon;
    WCHAR szTip[128];
    DWORD dwState;
    DWORD dwStateMask;
    WCHAR szInfo[256];
    UINT uVersion;
    WCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
    GUID guidItem;
    DWORD hBalloonIcon;
};
struct TrayNotifyData {
    DWORD signature;
    DWORD message;
    NotifyIconData32 nid;
};
#pragma pack(pop)
constexpr DWORD kTrayNotifySignature = 0x34753423;

#ifndef NIN_SELECT
#define NIN_SELECT (WM_USER + 0)
#endif
#ifndef NINF_KEY
#define NINF_KEY 0x1
#endif
#ifndef NIN_KEYSELECT
#define NIN_KEYSELECT (NIN_SELECT | NINF_KEY)
#endif

struct ExplorerConfigSnapshot {
    bool dockEnabled = true;
    int iconSize = 46;
    int magPercent = 155;
    int magRadius = 115;
    int cornerRadius = 20;
    bool autoHide = false;
    bool smartHideMax = true;
    bool bounceLaunch = true;
    bool showRecycleBin = true;
    bool hideTaskbarTray = true;
    bool osdEnabled = true;
    bool isDark = true;
    bool isOled = false;
    uint32_t glassArgb = 0xAD181A20;
    uint32_t borderArgb = 0x29FFFFFF;
    uint32_t accentArgb = 0xFF0A84FF;
};

inline SRWLOCK g_cfgLock = SRWLOCK_INIT;
inline ExplorerConfigSnapshot g_cfgSnap;

inline ExplorerConfigSnapshot GetSnap() {
    AcquireSRWLockShared(&g_cfgLock);
    ExplorerConfigSnapshot copy = g_cfgSnap;
    ReleaseSRWLockShared(&g_cfgLock);
    return copy;
}

inline void RefreshExplorerSnapshotFromWhAndIpc() {
    ExplorerConfigSnapshot next;
    if (g_ipc.state) {
        next.dockEnabled = (g_ipc.state->dockEnabled != 0);
        next.osdEnabled = (g_ipc.state->osdEnabled != 0);
        next.isDark = (g_ipc.state->isDark != 0);
        next.isOled = (g_ipc.state->isOled != 0);
        next.glassArgb = g_ipc.state->glassArgb;
        next.borderArgb = g_ipc.state->borderArgb;
        next.accentArgb = g_ipc.state->accentArgb;
    } else {
        next.dockEnabled = (Wh_GetIntSetting(L"dock.enabled") != 0);
        next.osdEnabled = (Wh_GetIntSetting(L"osd.enabled") != 0);
    }

    auto ovrInt = [](PCWSTR valName, PCWSTR settingName, int defVal) -> int {
        int v = Wh_GetIntValue(valName, -999999);
        if (v != -999999) return v;
        return Wh_GetIntSetting(settingName, defVal);
    };
    next.dockEnabled = (ovrInt(L"ovr.dock.enabled", L"dock.enabled", 1) != 0);
    next.iconSize = std::clamp(ovrInt(L"ovr.dock.iconSize", L"dock.iconSize", 46), 28, 72);
    next.magPercent = std::clamp(ovrInt(L"ovr.dock.mag", L"dock.magnification", 155), 100, 210);
    next.magRadius = std::clamp(ovrInt(L"ovr.dock.magRad", L"dock.magnificationRadius", 115), 50, 240);
    next.cornerRadius = std::clamp(ovrInt(L"ovr.dock.radius", L"dock.cornerRadius", 20), 0, 32);
    next.autoHide = (ovrInt(L"ovr.dock.autoHide", L"dock.autoHide", 0) != 0);
    next.smartHideMax = (ovrInt(L"ovr.dock.smartHide", L"dock.smartHideWhenMaximized", 1) != 0);
    next.bounceLaunch = (ovrInt(L"ovr.dock.bounce", L"dock.bounceOnLaunch", 1) != 0);
    next.showRecycleBin = (ovrInt(L"ovr.dock.trash", L"dock.showRecycleBin", 1) != 0);
    next.hideTaskbarTray = (ovrInt(L"ovr.dock.hideTray", L"dock.hideTaskbarTray", 1) != 0);
    next.osdEnabled = (ovrInt(L"ovr.osd.enabled", L"osd.enabled", 1) != 0);

    AcquireSRWLockExclusive(&g_cfgLock);
    g_cfgSnap = next;
    ReleaseSRWLockExclusive(&g_cfgLock);
}

// ---- ToolMod Launcher (spawns isolated UI process windhawk.exe -tool-mod) ----

inline std::wstring FindWindhawkExePath() {
    DWORD pids[1024]{};
    DWORD bytesNeeded = 0;
    if (EnumProcesses(pids, sizeof(pids), &bytesNeeded)) {
        DWORD count = bytesNeeded / sizeof(DWORD);
        for (DWORD i = 0; i < count; i++) {
            if (!pids[i]) continue;
            HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pids[i]);
            if (!hp) continue;
            wchar_t img[MAX_PATH * 2]{};
            DWORD sz = ARRAYSIZE(img);
            if (QueryFullProcessImageNameW(hp, 0, img, &sz) && sz > 12) {
                if (_wcsicmp(img + sz - 13, L"\\windhawk.exe") == 0 &&
                    GetFileAttributesW(img) != INVALID_FILE_ATTRIBUTES) {
                    CloseHandle(hp);
                    return img;
                }
            }
            CloseHandle(hp);
        }
    }

    wchar_t pathBuf[MAX_PATH]{};
    DWORD bytes = sizeof(pathBuf);
    if (RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Windhawk\\Engine", L"AppPath", RRF_RT_REG_SZ, nullptr, pathBuf, &bytes) == ERROR_SUCCESS ||
        RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Windhawk", L"InstallPath", RRF_RT_REG_SZ, nullptr, pathBuf, &bytes) == ERROR_SUCCESS) {
        std::wstring dir = pathBuf;
        if (dir.size() > 4 && _wcsicmp(dir.c_str() + dir.size() - 4, L".exe") == 0) {
            if (GetFileAttributesW(dir.c_str()) != INVALID_FILE_ATTRIBUTES) return dir;
        }
        std::wstring exe = dir + L"\\windhawk.exe";
        if (GetFileAttributesW(exe.c_str()) != INVALID_FILE_ATTRIBUTES) return exe;
    }
    const wchar_t* candidates[] = {
        L"%ProgramFiles%\\Windhawk\\windhawk.exe",
        L"%LOCALAPPDATA%\\Programs\\Windhawk\\windhawk.exe",
    };
    for (const wchar_t* tmpl : candidates) {
        wchar_t exp[MAX_PATH]{};
        if (ExpandEnvironmentStringsW(tmpl, exp, ARRAYSIZE(exp)) > 0) {
            if (GetFileAttributesW(exp) != INVALID_FILE_ATTRIBUTES) return exp;
        }
    }
    return {};
}

inline HANDLE g_launcherThread = nullptr;
inline HANDLE g_launcherStopEvent = nullptr;

inline void EnsureToolModProcessRunning() {
    if (g_unloading.load()) return;
    HWND cur = g_ipc.ToolUiHwnd();
    if (cur && IsWindow(cur)) return;

    HANDLE mut = OpenMutexW(SYNCHRONIZE, FALSE, L"windhawk-tool-mod_" WH_MOD_ID);
    if (mut) {
        CloseHandle(mut);
        return;
    }

    std::wstring whExe = FindWindhawkExePath();
    if (whExe.empty()) return;

    std::wstring cmd = L"\"" + whExe + L"\" -tool-mod \"";
    cmd += WH_MOD_ID;
    cmd += L"\"";
    std::vector<wchar_t> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back(L'\0');

    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(whExe.c_str(), cmdBuf.data(), nullptr, nullptr, FALSE,
                       CREATE_NO_WINDOW | CREATE_DEFAULT_ERROR_MODE, nullptr, nullptr, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

inline DWORD WINAPI ToolModWatchdogProc(LPVOID) {
    // Allow desktop windhawk.exe tool-mod launcher 600ms first before fallback launch from Explorer.
    if (WaitForSingleObject(g_launcherStopEvent, 600) == WAIT_OBJECT_0) return 0;
    while (!g_unloading.load()) {
        EnsureToolModProcessRunning();
        if (WaitForSingleObject(g_launcherStopEvent, 4000) == WAIT_OBJECT_0) break;
    }
    return 0;
}

// ---- Native OSD Suppression (ShowWindow hook on XamlExplorerHostIslandWindow) ----

inline std::mutex g_osdSuppMtx;
inline std::vector<HWND> g_suppressedOsdHwnds;
inline wchar_t g_learnedOsdThreadDesc[128] = L"";
inline DWORD g_learnedOsdBand = 0;
inline bool g_learnedOsdSig = false;

using GetThreadDescription_t = HRESULT(WINAPI*)(HANDLE, PWSTR*);

inline std::wstring QueryThreadDesc(HWND hwnd) {
    static auto pGetThreadDescription = reinterpret_cast<GetThreadDescription_t>(
        (void*)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetThreadDescription"));
    if (!pGetThreadDescription) return {};
    DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
    if (!tid) return {};
    HANDLE th = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
    if (!th) return {};
    PWSTR desc = nullptr;
    std::wstring out;
    if (SUCCEEDED(pGetThreadDescription(th, &desc)) && desc) {
        out = desc;
        LocalFree(desc);
    }
    CloseHandle(th);
    return out;
}

inline bool IsNonOsdFlyoutWindow(HWND hwnd) {
    std::wstring desc = QueryThreadDesc(hwnd);
    if (!desc.empty()) {
        std::wstring low = ToLower(desc);
        if (low == L"multitaskingview" || low.find(L"snap") != std::wstring::npos ||
            low.find(L"taskview") != std::wstring::npos) {
            return true;
        }
    }
    RECT rc{};
    if (GetWindowRect(hwnd, &rc)) {
        UINT dpi = GetDpiForWindow(hwnd);
        if (dpi == 0) dpi = 96;
        int wDip = MulDiv(rc.right - rc.left, 96, dpi);
        int hDip = MulDiv(rc.bottom - rc.top, 96, dpi);
        // Oversized islands (Alt+Tab, Snap Assist, Task View) are never suppressed.
        if (wDip > 560 || hDip > 340) return true;
    }
    return false;
}

inline bool MatchesNativeOsdSignature(HWND hwnd) {
    std::wstring desc = QueryThreadDesc(hwnd);
    DWORD band = 0;
    if (g_sys.pGetWindowBand) g_sys.pGetWindowBand(hwnd, &band);

    std::lock_guard<std::mutex> lk(g_osdSuppMtx);
    if (!g_learnedOsdSig) {
        // Bootstrap safely only when class is XamlExplorerHostIslandWindow and non-AltTab/Snap.
        if (!desc.empty()) {
            wcsncpy_s(g_learnedOsdThreadDesc, desc.c_str(), _TRUNCATE);
        }
        g_learnedOsdBand = band;
        g_learnedOsdSig = true;
        return true;
    }
    if (g_learnedOsdThreadDesc[0]) {
        return desc == g_learnedOsdThreadDesc;
    }
    return g_learnedOsdBand == 0 || band == g_learnedOsdBand;
}

inline void TrackHiddenOsdHwnd(HWND hwnd) {
    std::lock_guard<std::mutex> lk(g_osdSuppMtx);
    for (HWND h : g_suppressedOsdHwnds) {
        if (h == hwnd) return;
    }
    g_suppressedOsdHwnds.push_back(hwnd);
}

inline void RestoreAllSuppressedOsdWindows() {
    std::vector<HWND> list;
    {
        std::lock_guard<std::mutex> lk(g_osdSuppMtx);
        list = std::move(g_suppressedOsdHwnds);
        g_suppressedOsdHwnds.clear();
    }
    for (HWND h : list) {
        if (IsWindow(h)) {
            SetWindowRgn(h, nullptr, TRUE);
        }
    }
}

using ShowWindow_t = decltype(&ShowWindow);
inline ShowWindow_t ShowWindow_Original = nullptr;

inline BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (!g_unloading.load() && hWnd && nCmdShow != SW_HIDE) {
        auto snap = GetSnap();
        if (snap.osdEnabled) {
            wchar_t cls[64]{};
            if (GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) > 0 &&
                wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0 &&
                !IsNonOsdFlyoutWindow(hWnd) &&
                MatchesNativeOsdSignature(hWnd)) {
                HRGN empty = CreateRectRgn(0, 0, 0, 0);
                if (empty) SetWindowRgn(hWnd, empty, FALSE);
                TrackHiddenOsdHwnd(hWnd);
                if (HWND tool = g_ipc.ToolUiHwnd(); tool && IsWindow(tool)) {
                    PostMessageW(tool, g_ipc.msgOsdPing, 0, 0);
                }
            }
        }
    }
    return ShowWindow_Original ? ShowWindow_Original(hWnd, nCmdShow) : FALSE;
}

// ---- Captured Tray Icons -> ToolUI Menu Bar ----

struct CapturedTrayEntry {
    HWND owner = nullptr;
    UINT id = 0;
    UINT callbackMsg = 0;
    UINT version = 0;
    bool hidden = false;
    DWORD pid = 0;
    GUID guid{};
    bool hasGuid = false;
    std::wstring tip;
    std::array<uint32_t, 16 * 16> px{};
};

inline SRWLOCK g_trayLock = SRWLOCK_INIT;
inline std::vector<CapturedTrayEntry> g_trayEntries;
inline DWORD g_lastTrayShipTick = 0;
inline bool g_trayDirty = false;

inline bool HiconTo16x16Pbgra(HICON hIcon, std::array<uint32_t, 16 * 16>& outPx) {
    if (!hIcon) return false;
    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = 16;
    bmi.bmiHeader.biHeight = -16;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC screenDc = GetDC(nullptr);
    HBITMAP dib = CreateDIBSection(screenDc, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, screenDc);
    if (!dib || !bits) return false;

    HDC memDc = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(memDc, dib);
    memset(bits, 0, 16 * 16 * 4);
    DrawIconEx(memDc, 0, 0, hIcon, 16, 16, 0, nullptr, DI_NORMAL);
    GdiFlush();

    auto* argb = static_cast<const uint32_t*>(bits);
    bool hasAlpha = false;
    for (int i = 0; i < 256; i++) {
        if ((argb[i] >> 24) != 0) {
            hasAlpha = true;
            break;
        }
    }
    for (int i = 0; i < 256; i++) {
        uint32_t v = argb[i];
        if (!hasAlpha && (v & 0x00FFFFFFu) != 0) {
            v |= 0xFF000000u;
        }
        outPx[i] = v;
    }

    SelectObject(memDc, old);
    DeleteDC(memDc);
    DeleteObject(dib);
    return true;
}

inline void ShipTraySnapshotToToolUi(bool force = false) {
    HWND dst = g_ipc.ToolUiHwnd();
    if (!dst || !IsWindow(dst)) return;

    DWORD now = GetTickCount();
    if (!force && (now - g_lastTrayShipTick) < 120 && !g_trayDirty) return;

    std::vector<TrayNotifyItemWire> wire;
    AcquireSRWLockShared(&g_trayLock);
    wire.reserve(g_trayEntries.size());
    for (size_t i = 0; i < g_trayEntries.size();) {
        const auto& e = g_trayEntries[i];
        if (!IsWindow(e.owner)) {
            ReleaseSRWLockShared(&g_trayLock);
            AcquireSRWLockExclusive(&g_trayLock);
            if (i < g_trayEntries.size() && !IsWindow(g_trayEntries[i].owner)) {
                g_trayEntries.erase(g_trayEntries.begin() + static_cast<ptrdiff_t>(i));
            }
            ReleaseSRWLockExclusive(&g_trayLock);
            AcquireSRWLockShared(&g_trayLock);
            continue;
        }
        TrayNotifyItemWire item{};
        item.ownerHwnd = reinterpret_cast<uint64_t>(e.owner);
        item.id = e.id;
        item.callbackMsg = e.callbackMsg;
        item.version = e.version;
        item.hidden = e.hidden ? 1u : 0u;
        item.processId = e.pid;
        item.width = 16;
        item.height = 16;
        wcsncpy_s(item.tip, e.tip.c_str(), _TRUNCATE);
        memcpy(item.bgraPixels, e.px.data(), sizeof(item.bgraPixels));
        wire.push_back(item);
        i++;
    }
    g_trayDirty = false;
    g_lastTrayShipTick = now;
    ReleaseSRWLockShared(&g_trayLock);

    COPYDATASTRUCT cds{};
    cds.dwData = IpcHub::kCopyTrayIcons;
    cds.cbData = static_cast<DWORD>(wire.size() * sizeof(TrayNotifyItemWire));
    cds.lpData = wire.empty() ? nullptr : wire.data();
    SendMessageTimeoutW(dst, WM_COPYDATA, reinterpret_cast<WPARAM>(g_ipc.ExplorerHwnd()),
                        reinterpret_cast<LPARAM>(&cds), SMTO_ABORTIFHUNG | SMTO_BLOCK, 120, nullptr);
}

inline void HandleShellNotifyCopyData(const COPYDATASTRUCT* cds) {
    if (!cds || !cds->lpData || cds->cbData < offsetof(TrayNotifyData, nid) + sizeof(DWORD) * 6) return;
    const auto* data = static_cast<const TrayNotifyData*>(cds->lpData);
    if (data->signature != kTrayNotifySignature) return;

    const auto& nid = data->nid;
    HWND owner = reinterpret_cast<HWND>(static_cast<ULONG_PTR>(nid.hWnd));
    if (!owner) return;

    bool hasGuid = (nid.uFlags & NIF_GUID) != 0 && cds->cbData >= offsetof(TrayNotifyData, nid) + offsetof(NotifyIconData32, hBalloonIcon);
    if (hasGuid && nid.guidItem.Data1 >= 0x7820AE70 && nid.guidItem.Data1 <= 0x7820AE7F) {
        // Ignore stock Windows network/volume/action-center/input indicators; Control Center replaces them.
        return;
    }

    DWORD pid = 0;
    GetWindowThreadProcessId(owner, &pid);

    AcquireSRWLockExclusive(&g_trayLock);
    auto it = std::find_if(g_trayEntries.begin(), g_trayEntries.end(), [&](const CapturedTrayEntry& e) {
        if (hasGuid && e.hasGuid) {
            return IsEqualGUID(e.guid, nid.guidItem) != FALSE;
        }
        return e.owner == owner && e.id == nid.uID;
    });

    if (data->message == NIM_DELETE) {
        if (it != g_trayEntries.end()) {
            g_trayEntries.erase(it);
            g_trayDirty = true;
        }
        ReleaseSRWLockExclusive(&g_trayLock);
        ShipTraySnapshotToToolUi(true);
        return;
    }

    if (data->message == NIM_ADD || data->message == NIM_MODIFY || data->message == NIM_SETVERSION) {
        if (it == g_trayEntries.end()) {
            if (data->message == NIM_SETVERSION) {
                ReleaseSRWLockExclusive(&g_trayLock);
                return;
            }
            g_trayEntries.push_back({});
            it = std::prev(g_trayEntries.end());
            it->owner = owner;
            it->id = nid.uID;
            it->pid = pid;
            it->hasGuid = hasGuid;
            if (hasGuid) it->guid = nid.guidItem;
        }
        if ((nid.uFlags & NIF_MESSAGE) && nid.uCallbackMessage) {
            it->callbackMsg = nid.uCallbackMessage;
        }
        if ((nid.uFlags & NIF_ICON) && nid.hIcon) {
            HICON hIcon = reinterpret_cast<HICON>(static_cast<ULONG_PTR>(nid.hIcon));
            HiconTo16x16Pbgra(hIcon, it->px);
        }
        if (nid.uFlags & NIF_TIP) {
            wchar_t tip[128]{};
            wcsncpy_s(tip, nid.szTip, _TRUNCATE);
            it->tip = tip;
        }
        if (nid.uFlags & NIF_STATE) {
            if (nid.dwStateMask & NIS_HIDDEN) {
                it->hidden = (nid.dwState & NIS_HIDDEN) != 0;
            }
        }
        if (data->message == NIM_SETVERSION) {
            it->version = nid.uVersion;
        }
        g_trayDirty = true;
    }
    ReleaseSRWLockExclusive(&g_trayLock);
    ShipTraySnapshotToToolUi(false);
}

inline void ForwardTrayClickFromToolUi(const TrayClickWire& clk) {
    HWND owner = reinterpret_cast<HWND>(static_cast<ULONG_PTR>(clk.ownerHwnd));
    if (!owner || !IsWindow(owner) || !clk.callbackMsg) return;

    UINT version = clk.version;
    if (version == 0) {
        AcquireSRWLockShared(&g_trayLock);
        for (const auto& e : g_trayEntries) {
            if (e.owner == owner && e.id == clk.id) {
                version = e.version;
                break;
            }
        }
        ReleaseSRWLockShared(&g_trayLock);
    }

    auto postMsg = [&](UINT msg) {
        if (version >= 4) {
            PostMessageW(owner, clk.callbackMsg, MAKEWPARAM(clk.screenX, clk.screenY), MAKELPARAM(msg, clk.id));
        } else {
            PostMessageW(owner, clk.callbackMsg, clk.id, msg);
        }
    };

    postMsg(clk.mouseMsg);
    if (clk.mouseMsg == WM_LBUTTONUP && version >= 3) {
        postMsg(NIN_SELECT);
    } else if (clk.mouseMsg == WM_RBUTTONUP && version >= 3) {
        postMsg(WM_CONTEXTMENU);
    }
}

inline void ReplayTaskbarCreatedForTrayCapture() {
    UINT msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    if (!msgTaskbarCreated) return;
    EnumWindows([](HWND w, LPARAM lp) -> BOOL {
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        if (pid != GetCurrentProcessId()) {
            PostMessageW(w, static_cast<UINT>(lp), 0, 0);
        }
        return TRUE;
    }, static_cast<LPARAM>(msgTaskbarCreated));
}

// ---- Taskbar-to-Dock Transform, Fixes (Disappearing Icons, Wake Pulse, Edge Clipping, Multi-Mon) & Genie Protocol ----

struct DockHoverItem {
    std::wstring name;
    RECT screenRect{};
    float springPos = 1.0f;
    float springVel = 0.0f;
    float bouncePos = 0.0f;
    float bounceVel = 0.0f;
    winrt::weak_ref<winrt::FrameworkElement> element{nullptr};
};

struct DockWindowState {
    HWND hwnd = nullptr;
    HMONITOR hMon = nullptr;
    bool isPrimary = false;
    UINT dpi = 96;

    winrt::weak_ref<winrt::FrameworkElement> taskbarFrame{nullptr};
    winrt::weak_ref<winrt::Border> bgBorder{nullptr};
    winrt::weak_ref<winrt::FrameworkElement> stockBgControl{nullptr};
    double origBgOpacity = 1.0;
    bool savedOrigBgOpacity = false;
    winrt::weak_ref<winrt::FrameworkElement> systemTrayFrame{nullptr};
    double origTrayOpacity = 1.0;
    bool savedOrigTrayOpacity = false;
    winrt::weak_ref<winrt::Border> dockPlate{nullptr};
    winrt::weak_ref<winrt::Panel> dockPlateHost{nullptr};
    winrt::FrameworkElement::LayoutUpdated_revoker layoutUpdatedRevoker{};
    bool hasLayoutHook = false;
    bool savedOrigStyles = false;
    bool hasAppliedStyle = false;
    bool hasRegion = false;

    double frameLeftDip = 0.0;
    double frameWidthDip = 320.0;
    double frameHeightDip = 64.0;
    float scaleMax = 1.0f;

    bool cursorInside = false;
    bool hoverDirty = false;
    double pointerX = 0.0;
    double pointerY = 0.0;
    DWORD lastFrameMs = 0;
    bool animTimerActive = false;

    bool smartHidden = false;
    std::vector<DockHoverItem> items;
};

inline std::mutex g_dockMtx;
inline std::vector<std::shared_ptr<DockWindowState>> g_docks;
inline UINT g_origAppBarState = 0;
inline bool g_savedAppBarState = false;
inline bool g_changedAppBarState = false;

inline std::atomic<int> g_wakePulsePhase{0};
inline std::atomic<int> g_stockIconOverrideDepth{0};
inline HPOWERNOTIFY g_powerNotify = nullptr;
inline HWINEVENTHOOK g_explorerWinHook = nullptr;
inline HWND g_explorerIpcWnd = nullptr;
inline HANDLE g_explorerIpcThread = nullptr;
inline DWORD g_explorerIpcTid = 0;

inline constexpr UINT_PTR kDockAnimTimer = 7701;
inline constexpr UINT_PTR kDockWakeTimer = 7702;
inline constexpr UINT_PTR kDockTrayFlushTimer = 7703;
inline UINT g_msgTaskbarApply = 0;
inline UINT g_msgDockHoverUpdate = 0;
inline UINT g_msgDockSmartHideCheck = 0;
inline UINT g_msgDockBouncePid = 0;
inline UINT g_msgRestoreTaskbarOnUninit = 0;
inline UINT g_msgGenieLookupV3 = 0;

inline double ComputeDockFrameHeightDip(const ExplorerConfigSnapshot& snap) {
    if (!snap.dockEnabled) return 48.0;
    return static_cast<double>(snap.iconSize + 20);
}

inline std::shared_ptr<DockWindowState> FindDockByHwnd(HWND hwnd) {
    std::lock_guard<std::mutex> lk(g_dockMtx);
    for (auto& d : g_docks) {
        if (d->hwnd == hwnd) return d;
    }
    return nullptr;
}

inline std::shared_ptr<DockWindowState> FindDockForMonitor(HMONITOR mon) {
    std::lock_guard<std::mutex> lk(g_dockMtx);
    for (auto& d : g_docks) {
        if (d->hMon == mon) return d;
    }
    for (auto& d : g_docks) {
        if (d->isPrimary) return d;
    }
    return g_docks.empty() ? nullptr : g_docks.front();
}

inline void UpdateDockGenieProperties(const std::shared_ptr<DockWindowState>& dock) {
    if (!dock || !IsWindow(dock->hwnd)) return;
    RECT tbRc{};
    GetWindowRect(dock->hwnd, &tbRc);
    int cx = (tbRc.left + tbRc.right) / 2;
    int cy = (tbRc.top + tbRc.bottom) / 2;
    SetPropW(dock->hwnd, L"WinMac.Dock.GenieEdge.v2", reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(ABE_BOTTOM)));
    SetPropW(dock->hwnd, L"WinMac.Dock.GenieCenter.v2",
             reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>((static_cast<DWORD>(static_cast<uint16_t>(cy)) << 16) |
                                                             static_cast<uint16_t>(cx))));
}

inline void ApplyDockWindowRegion(const std::shared_ptr<DockWindowState>& dock, const ExplorerConfigSnapshot&) {
    if (!dock || !IsWindow(dock->hwnd)) return;
    if (dock->hasRegion) {
        SetWindowRgn(dock->hwnd, nullptr, TRUE);
        dock->hasRegion = false;
    }
}

inline void WalkVisualTreeDockElements(const winrt::DependencyObject& root,
                                       winrt::FrameworkElement& outBgControl,
                                       winrt::FrameworkElement& outTrayHost,
                                       winrt::Border& outExistingPlate,
                                       std::vector<winrt::FrameworkElement>& outButtons) {
    if (!root) return;
    int count = winrt::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = winrt::VisualTreeHelper::GetChild(root, i);
        if (!child) continue;
        if (auto fe = child.try_as<winrt::FrameworkElement>()) {
            auto name = fe.Name();
            if (name == L"MacMasterDockPlate") {
                if (auto brd = fe.try_as<winrt::Border>()) outExistingPlate = brd;
                continue;
            }
            if (name == L"BackgroundControl") {
                if (!outBgControl) outBgControl = fe;
            } else if (!outBgControl && (name == L"BackgroundFill" || name == L"BackgroundStroke")) {
                outBgControl = fe;
            }
            if (name == L"SystemTrayFrame" || name == L"SystemTraySecondaryFrame") {
                if (!outTrayHost) outTrayHost = fe;
            } else {
                auto cls = winrt::get_class_name(fe);
                if (cls == L"Taskbar.TaskListButton") {
                    outButtons.push_back(fe);
                    continue;
                }
                if (!outTrayHost && (cls == L"SystemTray.SystemTrayFrame" || cls == L"SystemTray.SystemTraySecondaryFrame")) {
                    outTrayHost = fe;
                }
            }
        }
        WalkVisualTreeDockElements(child, outBgControl, outTrayHost, outExistingPlate, outButtons);
    }
}

inline void RestoreDockWindowVisuals(const std::shared_ptr<DockWindowState>& dock) {
    if (!dock) return;
    try {
        dock->layoutUpdatedRevoker.revoke();
        dock->hasLayoutHook = false;
    } catch (...) {
    }
    try {
        if (auto plate = dock->dockPlate.get()) {
            if (auto host = dock->dockPlateHost.get()) {
                uint32_t idx = 0;
                if (host.Children().IndexOf(plate, idx)) {
                    host.Children().RemoveAt(idx);
                }
            }
        }
        dock->dockPlate = nullptr;
        dock->dockPlateHost = nullptr;
    } catch (...) {
    }
    try {
        if (auto bg = dock->stockBgControl.get(); bg && dock->savedOrigBgOpacity) {
            bg.Opacity(dock->origBgOpacity);
        }
        dock->savedOrigBgOpacity = false;
    } catch (...) {
    }
    try {
        if (auto tray = dock->systemTrayFrame.get(); tray && dock->savedOrigTrayOpacity) {
            tray.Opacity(dock->origTrayOpacity);
            tray.IsHitTestVisible(true);
        }
        dock->savedOrigTrayOpacity = false;
    } catch (...) {
    }
    try {
        if (auto legacyBg = dock->bgBorder.get(); legacyBg && dock->hasAppliedStyle) {
            legacyBg.ClearValue(winrt::Border::BackgroundProperty());
            legacyBg.ClearValue(winrt::Border::BorderBrushProperty());
            legacyBg.ClearValue(winrt::Border::BorderThicknessProperty());
            legacyBg.ClearValue(winrt::Border::CornerRadiusProperty());
        }
    } catch (...) {
    }
    try {
        if (auto frame = dock->taskbarFrame.get()) {
            frame.ClearValue(winrt::FrameworkElement::MarginProperty());
            frame.ClearValue(winrt::FrameworkElement::MaxHeightProperty());
        }
    } catch (...) {
    }
    dock->hasAppliedStyle = false;
    if (dock->hwnd && IsWindow(dock->hwnd) && dock->hasRegion) {
        SetWindowRgn(dock->hwnd, nullptr, TRUE);
        dock->hasRegion = false;
    }
}

inline thread_local bool t_inDockStyleApply = false;

inline void ApplyDockXamlStylingOnUiThread(const std::shared_ptr<DockWindowState>& dock) {
    if (!dock || !IsWindow(dock->hwnd) || t_inDockStyleApply) return;
    struct ReentryGuard {
        bool& f;
        explicit ReentryGuard(bool& b) : f(b) { f = true; }
        ~ReentryGuard() { f = false; }
    } guard{t_inDockStyleApply};

    auto snap = GetSnap();
    ApplyDockWindowRegion(dock, snap);

    try {
        auto frame = dock->taskbarFrame.get();
        if (!frame) return;

        if (!snap.dockEnabled || g_unloading.load()) {
            RestoreDockWindowVisuals(dock);
            return;
        }

        winrt::FrameworkElement stockBg{nullptr};
        winrt::FrameworkElement trayHost{nullptr};
        winrt::Border existingPlate{nullptr};
        std::vector<winrt::FrameworkElement> buttons;
        WalkVisualTreeDockElements(frame, stockBg, trayHost, existingPlate, buttons);

        if (stockBg) {
            dock->stockBgControl = winrt::make_weak(stockBg);
            if (!dock->savedOrigBgOpacity) {
                dock->origBgOpacity = stockBg.Opacity();
                dock->savedOrigBgOpacity = true;
            }
            if (stockBg.Opacity() != 0.0) {
                stockBg.Opacity(0.0);
            }
        }

        if (trayHost) {
            dock->systemTrayFrame = winrt::make_weak(trayHost);
            if (!dock->savedOrigTrayOpacity) {
                dock->origTrayOpacity = trayHost.Opacity();
                dock->savedOrigTrayOpacity = true;
            }
            if (snap.hideTaskbarTray && dock->isPrimary) {
                if (trayHost.Opacity() != 0.0) trayHost.Opacity(0.0);
                if (trayHost.IsHitTestVisible()) trayHost.IsHitTestVisible(false);
            } else {
                if (trayHost.Opacity() != dock->origTrayOpacity) trayHost.Opacity(dock->origTrayOpacity);
                if (!trayHost.IsHitTestVisible()) trayHost.IsHitTestVisible(true);
            }
        }

        winrt::Panel hostPanel{nullptr};
        if (stockBg) {
            hostPanel = winrt::VisualTreeHelper::GetParent(stockBg).try_as<winrt::Panel>();
        }
        if (!hostPanel) {
            int childCount = winrt::VisualTreeHelper::GetChildrenCount(frame);
            if (childCount > 0) {
                hostPanel = winrt::VisualTreeHelper::GetChild(frame, 0).try_as<winrt::Panel>();
            }
        }
        if (!hostPanel) hostPanel = frame.try_as<winrt::Panel>();

        winrt::Border plate = dock->dockPlate.get();
        if (!plate && existingPlate) {
            plate = existingPlate;
            dock->dockPlate = winrt::make_weak(plate);
        }

        if (hostPanel) {
            dock->dockPlateHost = winrt::make_weak(hostPanel);
            if (!plate) {
                plate = winrt::Border();
                plate.Name(L"MacMasterDockPlate");
                plate.IsHitTestVisible(false);
                if (auto gridHost = hostPanel.try_as<winrt::Grid>()) {
                    (void)gridHost;
                    winrt::Grid::SetRow(plate, 0);
                    winrt::Grid::SetRowSpan(plate, 16);
                    winrt::Grid::SetColumn(plate, 0);
                    winrt::Grid::SetColumnSpan(plate, 16);
                }
                uint32_t insertIdx = 0;
                if (stockBg) {
                    uint32_t bgIdx = 0;
                    if (hostPanel.Children().IndexOf(stockBg, bgIdx)) {
                        insertIdx = bgIdx + 1;
                    }
                }
                hostPanel.Children().InsertAt(std::min<uint32_t>(insertIdx, hostPanel.Children().Size()), plate);
                dock->dockPlate = winrt::make_weak(plate);
            }
        }

        double frameH = ComputeDockFrameHeightDip(snap);
        dock->frameHeightDip = frameH;
        frame.MaxHeight(std::numeric_limits<double>::infinity());
        frame.Margin(winrt::Thickness{0.0, 0.0, 0.0, 6.0});

        if (plate && hostPanel) {
            double minLeft = 1e9;
            double maxRight = -1e9;
            int visCount = 0;
            for (auto& btn : buttons) {
                double bw = btn.ActualWidth();
                double bh = btn.ActualHeight();
                if (bw < 1.0 || bh < 1.0) continue;
                auto xf = btn.TransformToVisual(hostPanel);
                auto pt = xf.TransformPoint(winrt::Point{0.0f, 0.0f});
                minLeft = std::min(minLeft, static_cast<double>(pt.X));
                maxRight = std::max(maxRight, static_cast<double>(pt.X) + bw);
                visCount++;
            }

            if (visCount > 0 && maxRight > minLeft) {
                double padX = std::max(10.0, snap.iconSize * 0.22);
                double left = std::max(2.0, minLeft - padX);
                double width = (maxRight - minLeft) + padX * 2.0;
                double height = std::max(36.0, frameH - 8.0);

                if (!dock->hasAppliedStyle ||
                    std::abs(dock->frameLeftDip - left) > 0.5 ||
                    std::abs(dock->frameWidthDip - width) > 0.5 ||
                    std::abs(plate.Height() - height) > 0.5) {
                    plate.Width(width);
                    plate.Height(height);
                    plate.HorizontalAlignment(winrt::HorizontalAlignment::Left);
                    plate.VerticalAlignment(winrt::VerticalAlignment::Center);
                    plate.Margin(winrt::Thickness{left, 0.0, 0.0, 0.0});
                    dock->frameLeftDip = left;
                    dock->frameWidthDip = width;
                }

                auto argbToColor = [](uint32_t argb) -> winrt::Color {
                    return winrt::Color{
                        static_cast<uint8_t>((argb >> 24) & 0xFF),
                        static_cast<uint8_t>((argb >> 16) & 0xFF),
                        static_cast<uint8_t>((argb >> 8) & 0xFF),
                        static_cast<uint8_t>(argb & 0xFF),
                    };
                };

                winrt::AcrylicBrush acrylic{};
                acrylic.BackgroundSource(winrt::AcrylicBackgroundSource::HostBackdrop);
                acrylic.TintColor(argbToColor(snap.glassArgb | 0xFF000000u));
                acrylic.FallbackColor(argbToColor(snap.glassArgb));
                acrylic.TintOpacity(snap.isOled ? 0.90 : (snap.isDark ? 0.62 : 0.68));
                plate.Background(acrylic);

                winrt::SolidColorBrush rimBrush{argbToColor(snap.borderArgb)};
                plate.BorderBrush(rimBrush);
                plate.BorderThickness(winrt::Thickness{1.0, 1.0, 1.0, 1.0});
                const double cr = static_cast<double>(snap.cornerRadius);
                plate.CornerRadius(winrt::CornerRadius{cr, cr, cr, cr});
                plate.Visibility(winrt::Visibility::Visible);
                dock->hasAppliedStyle = true;
            } else {
                plate.Visibility(winrt::Visibility::Collapsed);
            }
        }

        if (!dock->hasLayoutHook) {
            std::weak_ptr<DockWindowState> weakDock = dock;
            dock->layoutUpdatedRevoker = frame.LayoutUpdated(
                winrt::auto_revoke,
                [weakDock](const winrt::Windows::Foundation::IInspectable&, const winrt::Windows::Foundation::IInspectable&) {
                    if (g_unloading.load()) return;
                    if (auto d = weakDock.lock()) {
                        ApplyDockXamlStylingOnUiThread(d);
                    }
                });
            dock->hasLayoutHook = true;
        }

        UpdateDockGenieProperties(dock);
    } catch (...) {
    }
}

// ---- Recycle Bin Query & Dock Smart Auto-Hide ----

inline bool IsRecycleBinEmpty() {
    SHQUERYRBINFO rbi{sizeof(rbi)};
    if (SUCCEEDED(SHQueryRecycleBinW(nullptr, &rbi))) {
        return rbi.i64NumItems == 0;
    }
    return true;
}

inline bool MonitorHasMaximizedAppWindow(HMONITOR targetMon) {
    struct CheckCtx {
        HMONITOR mon;
        bool hasMax = false;
    } ctx{targetMon, false};

    EnumWindows([](HWND w, LPARAM lp) -> BOOL {
        auto* c = reinterpret_cast<CheckCtx*>(lp);
        if (!IsWindowVisible(w) || IsIconic(w)) return TRUE;
        DWORD exStyle = static_cast<DWORD>(GetWindowLongPtrW(w, GWL_EXSTYLE));
        if (exStyle & WS_EX_TOOLWINDOW) return TRUE;

        int cloaked = 0;
        DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
        if (cloaked) return TRUE;

        if (IsZoomed(w) && MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST) == c->mon) {
            wchar_t cls[64]{};
            if (GetClassNameW(w, cls, ARRAYSIZE(cls)) > 0) {
                if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
                    wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                    return TRUE;
                }
            }
            c->hasMax = true;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&ctx));
    return ctx.hasMax;
}

inline void EvaluateDockSmartAutoHide(const std::shared_ptr<DockWindowState>& dock) {
    if (!dock || !IsWindow(dock->hwnd)) return;
    auto snap = GetSnap();
    if (!snap.dockEnabled || g_unloading.load()) {
        if (dock->smartHidden) {
            ShowWindow(dock->hwnd, SW_SHOWNA);
            dock->smartHidden = false;
        }
        return;
    }

    bool wantHide = false;
    if (snap.smartHideMax && MonitorHasMaximizedAppWindow(dock->hMon)) {
        wantHide = true;
    }

    POINT cursor{};
    if (wantHide && GetCursorPos(&cursor)) {
        MONITORINFO mi{sizeof(mi)};
        if (GetMonitorInfoW(dock->hMon, &mi)) {
            if (PtInRect(&mi.rcMonitor, cursor) && cursor.y >= mi.rcMonitor.bottom - 6) {
                wantHide = false;  // Reveal smoothly when cursor hits bottom 6px edge
            }
        }
    }

    if (wantHide != dock->smartHidden) {
        dock->smartHidden = wantHide;
        ShowWindow(dock->hwnd, wantHide ? SW_HIDE : SW_SHOWNA);
    }
}

// ---- 60fps Parabolic Hover Magnification + Launch Bounce (Zero Idle CPU) ----

inline void CollectTaskListButtonsRecursive(const winrt::DependencyObject& root,
                                            std::vector<winrt::FrameworkElement>& outBtns) {
    if (!root) return;
    int count = winrt::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = winrt::VisualTreeHelper::GetChild(root, i);
        if (!child) continue;
        if (auto fe = child.try_as<winrt::FrameworkElement>()) {
            // TaskListButton items carry Name=="Icon" or AutomationProperties / Taskbar.TaskListButton class.
            if (winrt::get_class_name(fe) == L"Taskbar.TaskListButton") {
                outBtns.push_back(fe);
                continue;
            }
        }
        CollectTaskListButtonsRecursive(child, outBtns);
    }
}

inline void StepDockAnimationsOnUiThread(const std::shared_ptr<DockWindowState>& dock) {
    if (!dock || !IsWindow(dock->hwnd)) return;
    auto snap = GetSnap();
    if (!snap.dockEnabled || g_unloading.load()) {
        if (dock->animTimerActive) {
            KillTimer(dock->hwnd, kDockAnimTimer);
            dock->animTimerActive = false;
        }
        return;
    }

    DWORD now = GetTickCount();
    float dt = (dock->lastFrameMs > 0) ? std::clamp((now - dock->lastFrameMs) / 1000.0f, 0.004f, 0.035f) : 0.016f;
    dock->lastFrameMs = now;

    try {
        auto frame = dock->taskbarFrame.get();
        if (!frame) return;

        std::vector<winrt::FrameworkElement> btns;
        CollectTaskListButtonsRecursive(frame, btns);

        if (dock->items.size() != btns.size()) {
            dock->items.resize(btns.size());
        }

        double maxScale = snap.magPercent / 100.0;
        double radDip = static_cast<double>(snap.magRadius);
        float maxScaleSeen = 1.0f;
        bool anyUnsettled = false;

        for (size_t i = 0; i < btns.size(); i++) {
            auto& fe = btns[i];
            auto& item = dock->items[i];
            item.element = winrt::make_weak(fe);

            float w = static_cast<float>(fe.ActualWidth());
            float h = static_cast<float>(fe.ActualHeight());
            if (w <= 1.0f || h <= 1.0f) continue;

            // Compute button center relative to TaskbarFrame coordinates
            auto ptTopLeft = fe.TransformToVisual(frame).TransformPoint(winrt::Point{0.0f, 0.0f});
            double btnCenterX = ptTopLeft.X + w * 0.5;

            double targetScale = 1.0;
            if (dock->cursorInside && maxScale > 1.01) {
                double dist = std::fabs(dock->pointerX - btnCenterX);
                if (dist < radDip) {
                    // Smooth parabolic raised-cosine curve matching macOS Dock physics
                    double t = 0.5 * (1.0 + std::cos((dist / radDip) * 3.14159265358979323846));
                    targetScale = 1.0 + (maxScale - 1.0) * t * t;
                }
            }

            SpringState ss{item.springPos, item.springVel, static_cast<float>(targetScale)};
            ss.Step(dt, 0.22f, 0.82f);
            item.springPos = ss.value;
            item.springVel = ss.velocity;
            if (!ss.IsSettled()) anyUnsettled = true;

            SpringState bs{item.bouncePos, item.bounceVel, 0.0f};
            bs.Step(dt, 0.18f, 0.55f);
            item.bouncePos = bs.value;
            item.bounceVel = bs.velocity;
            if (!bs.IsSettled()) anyUnsettled = true;

            float sc = std::clamp(item.springPos, 1.0f, 2.2f);
            maxScaleSeen = std::max(maxScaleSeen, sc);
            float liftY = -((sc - 1.0f) * h * 0.45f) - std::fabs(item.bouncePos);

            auto vis = winrt::ElementCompositionPreview::GetElementVisual(fe);
            if (vis) {
                vis.CenterPoint(winrt::float3{w * 0.5f, h * 0.9f, 0.0f});
                vis.Scale(winrt::float3{sc, sc, 1.0f});
                vis.Offset(winrt::float3{0.0f, liftY, 0.0f});
            }
        }

        bool prevExpanded = (dock->scaleMax > 1.02f);
        dock->scaleMax = maxScaleSeen;
        bool nowExpanded = (dock->scaleMax > 1.02f);
        if (prevExpanded != nowExpanded) {
            ApplyDockWindowRegion(dock, snap);
        }

        if (!dock->cursorInside && !anyUnsettled) {
            KillTimer(dock->hwnd, kDockAnimTimer);
            dock->animTimerActive = false;
            dock->lastFrameMs = 0;
            ApplyDockWindowRegion(dock, snap);  // Contract region only AFTER springs settle!
        } else if (!dock->animTimerActive) {
            SetTimer(dock->hwnd, kDockAnimTimer, 16, nullptr);
            dock->animTimerActive = true;
        }
    } catch (...) {
        if (dock->animTimerActive) {
            KillTimer(dock->hwnd, kDockAnimTimer);
            dock->animTimerActive = false;
        }
    }
}

inline void TriggerDockBounceOnUiThread(const std::shared_ptr<DockWindowState>& dock, int preferredIndex = -1) {
    if (!dock || !GetSnap().bounceLaunch) return;
    if (dock->items.empty()) return;
    size_t idx = (preferredIndex >= 0 && static_cast<size_t>(preferredIndex) < dock->items.size())
                     ? static_cast<size_t>(preferredIndex)
                     : dock->items.size() - 1;
    dock->items[idx].bouncePos = 14.0f;
    dock->items[idx].bounceVel = 220.0f;
    StepDockAnimationsOnUiThread(dock);
}

// ---- Symbol Hooks on Taskbar.dll / Taskbar.View.dll / SystemTray.dll ----

using TrayUI_GetMinSize_t = void(WINAPI*)(void* pThis, HMONITOR mon, SIZE* sz);
inline TrayUI_GetMinSize_t TrayUI_GetMinSize_Original = nullptr;

inline void WINAPI TrayUI_GetMinSize_Hook(void* pThis, HMONITOR mon, SIZE* sz) {
    if (TrayUI_GetMinSize_Original) TrayUI_GetMinSize_Original(pThis, mon, sz);
    if (!sz || g_unloading.load()) return;

    auto snap = GetSnap();
    if (!snap.dockEnabled) return;

    UINT dx = 96, dy = 96;
    if (mon) GetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy);
    int desiredH = MulDiv(static_cast<int>(ComputeDockFrameHeightDip(snap)) + 10, dx, 96);
    if (g_wakePulsePhase.load() == 1) {
        desiredH += 1;  // Disappearing-icons wake-from-sleep 1px pulse
    }
    sz->cy = std::max<LONG>(sz->cy, desiredH);
}

using VoidMethod_t = void(WINAPI*)(void* pThis);
inline VoidMethod_t TrayUI__Hide_Original = nullptr;
inline VoidMethod_t TrayUI__StuckTrayChange_Original = nullptr;

using TrayUI__HandleSettingChange_t = void(WINAPI*)(void*, void*, void*, void*, void*);
inline TrayUI__HandleSettingChange_t TrayUI__HandleSettingChange_Original = nullptr;

inline void WINAPI TrayUI__HandleSettingChange_Hook(void* pThis, void* p1, void* p2, void* p3, void* p4) {
    if (TrayUI__HandleSettingChange_Original) TrayUI__HandleSettingChange_Original(pThis, p1, p2, p3, p4);
    if (g_wakePulsePhase.load() > 0 && TrayUI__StuckTrayChange_Original) {
        TrayUI__StuckTrayChange_Original(pThis);
    }
}

using CSecondaryTray__AutoHide_t = void(WINAPI*)(void* pThis, bool autoHide);
inline CSecondaryTray__AutoHide_t CSecondaryTray__AutoHide_Original = nullptr;

inline void WINAPI CSecondaryTray__AutoHide_Hook(void* pThis, bool autoHide) {
    auto snap = GetSnap();
    if (CSecondaryTray__AutoHide_Original) {
        CSecondaryTray__AutoHide_Original(pThis, (!g_unloading.load() && snap.dockEnabled && snap.autoHide) ? true : autoHide);
    }
}

using IconContainer_IsStorageRecReq_t = bool(WINAPI*)(void* pThis, const void* arr, int flags);
inline IconContainer_IsStorageRecReq_t IconContainer_IsStorageRecReq_Original = nullptr;

inline bool WINAPI IconContainer_IsStorageRecReq_Hook(void* pThis, const void* arr, int flags) {
    if (!g_unloading.load() && g_wakePulsePhase.load() == 0 && GetSnap().dockEnabled) {
        // Prevent spurious icon cache drops on monitor wake / DPI transition unless explicit pulse requested.
        return false;
    }
    return IconContainer_IsStorageRecReq_Original ? IconContainer_IsStorageRecReq_Original(pThis, arr, flags) : false;
}

using CTaskBand_OnSetProgressState_t = void(WINAPI*)(void* pThis, HWND hwnd, TBPFLAG flags);
inline CTaskBand_OnSetProgressState_t CTaskBand_OnSetProgressState_Original = nullptr;
inline void WINAPI CTaskBand_OnSetProgressState_Hook(void* pThis, HWND hwnd, TBPFLAG flags) {
    if (CTaskBand_OnSetProgressState_Original) CTaskBand_OnSetProgressState_Original(pThis, hwnd, flags);
    if (!g_unloading.load() && (flags == TBPF_INDETERMINATE || flags == TBPF_NORMAL)) {
        if (HWND tool = g_ipc.ToolUiHwnd(); tool && IsWindow(tool)) {
            PostMessageW(tool, g_ipc.msgOsdPing, 0, 0);
        }
    }
}

using TaskbarConfiguration_GetFrameSize_t = double(WINAPI*)(int enumTaskbarSize);
inline TaskbarConfiguration_GetFrameSize_t TaskbarConfiguration_GetFrameSize_Original = nullptr;

inline double WINAPI TaskbarConfiguration_GetFrameSize_Hook(int enumTaskbarSize) {
    auto snap = GetSnap();
    if (!g_unloading.load() && snap.dockEnabled) {
        double h = ComputeDockFrameHeightDip(snap);
        if (g_wakePulsePhase.load() == 1) h += 1.0;
        return h;
    }
    return TaskbarConfiguration_GetFrameSize_Original ? TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize) : 48.0;
}

using GetDoubleMethod_t = double(WINAPI*)(void* pThis);
inline GetDoubleMethod_t TaskbarConfiguration_GetIconHeightInViewPixels_Original = nullptr;

inline double WINAPI TaskbarConfiguration_GetIconHeightInViewPixels_Hook(void* pThis) {
    auto snap = GetSnap();
    if (!g_unloading.load() && snap.dockEnabled && g_stockIconOverrideDepth.load() == 0) {
        return static_cast<double>(snap.iconSize);
    }
    return TaskbarConfiguration_GetIconHeightInViewPixels_Original ? TaskbarConfiguration_GetIconHeightInViewPixels_Original(pThis) : 24.0;
}

using SystemTray_GetFrameSize_t = double(WINAPI*)(void* pThis, int enumTaskbarSize);
inline SystemTray_GetFrameSize_t SystemTrayController_GetFrameSize_Original = nullptr;
inline SystemTray_GetFrameSize_t SystemTraySecondaryController_GetFrameSize_Original = nullptr;

template <SystemTray_GetFrameSize_t* OrigFn>
inline double WINAPI SystemTray_GetFrameSize_Hook(void* pThis, int enumTaskbarSize) {
    auto snap = GetSnap();
    if (!g_unloading.load() && snap.dockEnabled) {
        double h = ComputeDockFrameHeightDip(snap);
        if (g_wakePulsePhase.load() == 1) h += 1.0;
        return h;
    }
    return (*OrigFn) ? (*OrigFn)(pThis, enumTaskbarSize) : 48.0;
}

inline void* TaskbarFrame_MaxHeight_Original = nullptr;
inline VoidMethod_t TaskbarController_UpdateFrameHeight_Original = nullptr;
inline void* TaskbarController_OnGroupingModeChanged_Address = nullptr;

inline LONG GetTaskbarFrameMemberOffset() {
    static LONG offset = []() -> LONG {
#if defined(_M_X64) || defined(__x86_64__)
        const auto* p = static_cast<const BYTE*>(TaskbarController_OnGroupingModeChanged_Address);
        if (p && p[0] == 0x48 && p[1] == 0x83 && p[2] == 0xEC &&
            (p[4] == 0x48 || p[4] == 0x4C) && p[5] == 0x8B && (p[6] & 0xC0) == 0x80) {
            LONG o = *reinterpret_cast<const LONG*>(p + 7);
            if (o > 0 && o <= 0xFFFF) return o;
        }
#endif
        return 0;
    }();
    return offset;
}

inline winrt::FrameworkElement ElementFromThis(void* pThis) {
    winrt::FrameworkElement el{nullptr};
    if (!pThis) return el;
    try {
        auto iid = winrt::guid_of<winrt::FrameworkElement>();
        auto** slots = reinterpret_cast<void**>(pThis);
        auto* subObj = reinterpret_cast<::IUnknown*>(slots + 3);
        void* vtbl = *reinterpret_cast<void**>(subObj);
        if (reinterpret_cast<uintptr_t>(vtbl) > 0x10000) {
            if (SUCCEEDED(subObj->QueryInterface(*reinterpret_cast<const IID*>(&iid), winrt::put_abi(el))) && el) {
                return el;
            }
        }
        auto* priObj = reinterpret_cast<::IUnknown*>(pThis);
        void* pvtbl = *reinterpret_cast<void**>(priObj);
        if (reinterpret_cast<uintptr_t>(pvtbl) > 0x10000) {
            priObj->QueryInterface(*reinterpret_cast<const IID*>(&iid), winrt::put_abi(el));
        }
    } catch (...) {
    }
    return el;
}

inline winrt::FrameworkElement TryExtractTaskbarFrameFromIUnknown(void* abiFramePtr) {
    return ElementFromThis(abiFramePtr);
}

inline void RegisterDiscoveredTaskbarFrame(const winrt::FrameworkElement& frame) {
    if (!frame) return;
    HWND tb = nullptr;
    try {
        // Associate with the DockWindowState belonging to current UI thread/foreground taskbar window.
        EnumThreadWindows(GetCurrentThreadId(), [](HWND w, LPARAM lp) -> BOOL {
            wchar_t cls[48]{};
            if (GetClassNameW(w, cls, ARRAYSIZE(cls)) > 0 &&
                (wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0)) {
                *reinterpret_cast<HWND*>(lp) = w;
                return FALSE;
            }
            return TRUE;
        }, reinterpret_cast<LPARAM>(&tb));
    } catch (...) {
    }
    if (!tb) return;

    auto dock = FindDockByHwnd(tb);
    if (dock) {
        dock->taskbarFrame = winrt::make_weak(frame);
        ApplyDockXamlStylingOnUiThread(dock);
    }
}

inline void WINAPI TaskbarController_UpdateFrameHeight_Hook(void* pThis) {
    winrt::FrameworkElement frame{nullptr};
    LONG off = GetTaskbarFrameMemberOffset();
    if (off > 0 && pThis) {
        void* rawFrame = *reinterpret_cast<void**>(static_cast<BYTE*>(pThis) + off);
        frame = TryExtractTaskbarFrameFromIUnknown(rawFrame);
    }
    if (frame && !g_unloading.load() && GetSnap().dockEnabled) {
        try {
            frame.MaxHeight(std::numeric_limits<double>::infinity());
        } catch (...) {
        }
    }
    if (TaskbarController_UpdateFrameHeight_Original) TaskbarController_UpdateFrameHeight_Original(pThis);
    if (frame && !g_unloading.load()) {
        RegisterDiscoveredTaskbarFrame(frame);
    }
}

using TaskbarFrame_MeasureOverride_t = int(WINAPI*)(void* pThis, winrt::Size avail, winrt::Size* outSize);
inline TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original = nullptr;

inline int WINAPI TaskbarFrame_MeasureOverride_Hook(void* pThis, winrt::Size avail, winrt::Size* outSize) {
    int hr = TaskbarFrame_MeasureOverride_Original ? TaskbarFrame_MeasureOverride_Original(pThis, avail, outSize) : 0;
    if (!g_unloading.load() && GetSnap().dockEnabled) {
        std::shared_ptr<DockWindowState> matched;
        {
            std::lock_guard<std::mutex> lk(g_dockMtx);
            DWORD tid = GetCurrentThreadId();
            for (auto& d : g_docks) {
                if (GetWindowThreadProcessId(d->hwnd, nullptr) == tid) {
                    matched = d;
                    break;
                }
            }
        }
        if (matched) {
            if (!matched->taskbarFrame.get()) {
                if (auto frame = ElementFromThis(pThis)) {
                    RegisterDiscoveredTaskbarFrame(frame);
                }
            } else {
                ApplyDockWindowRegion(matched, GetSnap());
                if (!matched->hasAppliedStyle) {
                    ApplyDockXamlStylingOnUiThread(matched);
                }
            }
        }
    }
    return hr;
}

using SetDoubleMethod_t = void(WINAPI*)(void* pThis, double val);
inline SetDoubleMethod_t TaskbarFrame_Height_Original = nullptr;
inline void WINAPI TaskbarFrame_Height_Hook(void* pThis, double val) {
    auto snap = GetSnap();
    if (!g_unloading.load() && snap.dockEnabled) {
        val = ComputeDockFrameHeightDip(snap);
    }
    if (TaskbarFrame_Height_Original) TaskbarFrame_Height_Original(pThis, val);
}

// Disappearing Multi-Window Icon Fix (TaskListButton clip geometry uses IconHeight)
inline VoidMethod_t TaskListButton_UpdateMultiWindowClip_Original = nullptr;
inline VoidMethod_t TaskListButton_CreateMultiWindowClip_Original = nullptr;
inline VoidMethod_t TaskListButton_UpdateBadge_Original = nullptr;

template <VoidMethod_t* OrigFn>
inline void WINAPI StockIconHeightGuard_Hook(void* pThis) {
    g_stockIconOverrideDepth++;
    if (*OrigFn) (*OrigFn)(pThis);
    g_stockIconOverrideDepth--;
}

inline VoidMethod_t TaskListButton_UpdateButtonPadding_Original = nullptr;
inline VoidMethod_t TaskListButton_UpdateVisualStates_Original = nullptr;

template <VoidMethod_t* OrigFn>
inline void WINAPI ButtonUpdate_Hook(void* pThis) {
    if (*OrigFn) (*OrigFn)(pThis);
    if (g_unloading.load() || !GetSnap().dockEnabled) return;
    std::shared_ptr<DockWindowState> matched;
    {
        std::lock_guard<std::mutex> lk(g_dockMtx);
        DWORD tid = GetCurrentThreadId();
        for (auto& d : g_docks) {
            if (GetWindowThreadProcessId(d->hwnd, nullptr) == tid) {
                matched = d;
                break;
            }
        }
    }
    if (!matched) return;
    if (!matched->taskbarFrame.get()) {
        try {
            winrt::DependencyObject cur = ElementFromThis(pThis);
            for (int depth = 0; cur && depth < 10; depth++) {
                if (auto fe = cur.try_as<winrt::FrameworkElement>()) {
                    if (winrt::get_class_name(fe) == L"Taskbar.TaskbarFrame") {
                        RegisterDiscoveredTaskbarFrame(fe);
                        break;
                    }
                }
                cur = winrt::VisualTreeHelper::GetParent(cur);
            }
        } catch (...) {
        }
    } else if (OrigFn == &TaskListButton_UpdateButtonPadding_Original || !matched->hasAppliedStyle) {
        ApplyDockXamlStylingOnUiThread(matched);
    }
}

// Pointer Hooks for Parabolic 60fps Hover Magnification
using TaskbarFrame_Pointer_t = int(WINAPI*)(void* pThis, void* args);
inline TaskbarFrame_Pointer_t TaskbarFrame_OnPointerMoved_Original = nullptr;
inline TaskbarFrame_Pointer_t TaskbarFrame_OnPointerExited_Original = nullptr;

inline int WINAPI TaskbarFrame_OnPointerMoved_Hook(void* pThis, void* args) {
    int hr = TaskbarFrame_OnPointerMoved_Original ? TaskbarFrame_OnPointerMoved_Original(pThis, args) : 0;
    if (!g_unloading.load() && GetSnap().dockEnabled && args) {
        try {
            winrt::PointerRoutedEventArgs ptrArgs{nullptr};
            winrt::copy_from_abi(ptrArgs, args);
            winrt::FrameworkElement frame = ElementFromThis(pThis);
            if (ptrArgs && frame) {
                auto pt = ptrArgs.GetCurrentPoint(frame).Position();
                std::lock_guard<std::mutex> lk(g_dockMtx);
                for (auto& d : g_docks) {
                    if (GetWindowThreadProcessId(d->hwnd, nullptr) == GetCurrentThreadId()) {
                        d->taskbarFrame = winrt::make_weak(frame);
                        d->cursorInside = true;
                        d->pointerX = pt.X;
                        d->pointerY = pt.Y;
                        PostMessageW(d->hwnd, g_msgDockHoverUpdate, 1, 0);
                        break;
                    }
                }
            }
        } catch (...) {
        }
    }
    return hr;
}

inline int WINAPI TaskbarFrame_OnPointerExited_Hook(void* pThis, void* args) {
    int hr = TaskbarFrame_OnPointerExited_Original ? TaskbarFrame_OnPointerExited_Original(pThis, args) : 0;
    if (!g_unloading.load() && GetSnap().dockEnabled) {
        std::lock_guard<std::mutex> lk(g_dockMtx);
        for (auto& d : g_docks) {
            if (GetWindowThreadProcessId(d->hwnd, nullptr) == GetCurrentThreadId()) {
                d->cursorInside = false;
                PostMessageW(d->hwnd, g_msgDockHoverUpdate, 0, 0);
                break;
            }
        }
    }
    return hr;
}

// ---- Explorer Taskbar Window Subclass & IPC Message Pump ----

inline LRESULT CALLBACK TaskbarSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                            DWORD_PTR) {
    if (uMsg == WM_COPYDATA && lParam) {
        const auto* cds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
        if (cds->dwData == kTrayNotifySignature && cds->lpData) {
            HandleShellNotifyCopyData(cds);
        } else if (cds->dwData == IpcHub::kCopyTrayForwardClick && cds->lpData &&
                   cds->cbData == sizeof(TrayClickWire)) {
            ForwardTrayClickFromToolUi(*reinterpret_cast<const TrayClickWire*>(cds->lpData));
            return TRUE;
        }
    }

    if (uMsg == g_msgTaskbarApply && g_msgTaskbarApply != 0) {
        auto dock = FindDockByHwnd(hWnd);
        if (dock) {
            ApplyDockXamlStylingOnUiThread(dock);
            EvaluateDockSmartAutoHide(dock);
        }
        return 0;
    }

    if (uMsg == g_msgDockHoverUpdate && g_msgDockHoverUpdate != 0) {
        auto dock = FindDockByHwnd(hWnd);
        if (dock) {
            StepDockAnimationsOnUiThread(dock);
        }
        return 0;
    }

    if (uMsg == g_msgDockSmartHideCheck && g_msgDockSmartHideCheck != 0) {
        auto dock = FindDockByHwnd(hWnd);
        if (dock) EvaluateDockSmartAutoHide(dock);
        return 0;
    }

    if (uMsg == g_msgDockBouncePid && g_msgDockBouncePid != 0) {
        auto dock = FindDockByHwnd(hWnd);
        if (dock) TriggerDockBounceOnUiThread(dock, -1);
        return 0;
    }

    if (uMsg == g_msgRestoreTaskbarOnUninit && g_msgRestoreTaskbarOnUninit != 0) {
        auto dock = FindDockByHwnd(hWnd);
        if (dock) {
            if (dock->animTimerActive) {
                KillTimer(hWnd, kDockAnimTimer);
                dock->animTimerActive = false;
            }
            if (dock->smartHidden) {
                ShowWindow(hWnd, SW_SHOWNA);
                dock->smartHidden = false;
            }
            if (auto frame = dock->taskbarFrame.get()) {
                try {
                    std::vector<winrt::FrameworkElement> btns;
                    CollectTaskListButtonsRecursive(frame, btns);
                    for (auto& fe : btns) {
                        if (auto vis = winrt::ElementCompositionPreview::GetElementVisual(fe)) {
                            vis.Scale(winrt::float3{1.0f, 1.0f, 1.0f});
                            vis.Offset(winrt::float3{0.0f, 0.0f, 0.0f});
                        }
                    }
                } catch (...) {
                }
            }
            RestoreDockWindowVisuals(dock);
        }
        return 0;
    }

    if (uMsg == g_msgGenieLookupV3 && g_msgGenieLookupV3 != 0) {
        auto dock = FindDockByHwnd(hWnd);
        if (dock) UpdateDockGenieProperties(dock);
        RECT tbRc{};
        GetWindowRect(hWnd, &tbRc);
        int cx = (tbRc.left + tbRc.right) / 2;
        int cy = (tbRc.top + tbRc.bottom) / 2;
        return static_cast<LRESULT>((static_cast<ULONG_PTR>(static_cast<uint16_t>(cy)) << 16) | static_cast<uint16_t>(cx));
    }

    switch (uMsg) {
        case WM_TIMER:
            if (wParam == kDockAnimTimer) {
                auto dock = FindDockByHwnd(hWnd);
                if (dock) StepDockAnimationsOnUiThread(dock);
                return 0;
            }
            if (wParam == kDockWakeTimer) {
                KillTimer(hWnd, kDockWakeTimer);
                if (g_wakePulsePhase.load() == 1) {
                    g_wakePulsePhase.store(2);
                    SendMessageW(hWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0);
                    g_wakePulsePhase.store(0);
                    SendMessageW(hWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0);
                }
                return 0;
            }
            break;
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED: {
            auto dock = FindDockByHwnd(hWnd);
            if (dock) {
                dock->hMon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
                dock->dpi = GetDpiForWindow(hWnd);
                if (dock->dpi == 0) dock->dpi = 96;
                ApplyDockWindowRegion(dock, GetSnap());
                UpdateDockGenieProperties(dock);
                PostMessageW(hWnd, g_msgTaskbarApply, 0, 0);
            }
            break;
        }
        case WM_SIZE:
        case WM_WINDOWPOSCHANGED: {
            auto dock = FindDockByHwnd(hWnd);
            if (dock) {
                ApplyDockWindowRegion(dock, GetSnap());
                UpdateDockGenieProperties(dock);
            }
            break;
        }
        case WM_RBUTTONUP: {
            if (GetSnap().showRecycleBin) {
                POINT pt{};
                GetCursorPos(&pt);
                RECT rc{};
                GetWindowRect(hWnd, &rc);
                // Right-most 48px dock zone serves as Recycle Bin shortcut when clicked with Shift or near end.
                if (pt.x >= rc.right - 64 && pt.x <= rc.right) {
                    HMENU menu = CreatePopupMenu();
                    if (menu) {
                        bool empty = IsRecycleBinEmpty();
                        AppendMenuW(menu, MF_STRING, 1, L"Open Recycle Bin");
                        AppendMenuW(menu, MF_STRING | (empty ? MF_GRAYED : 0), 2, L"Empty Trash…");
                        SetForegroundWindow(hWnd);
                        int cmd = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, hWnd, nullptr);
                        DestroyMenu(menu);
                        if (cmd == 1) {
                            ShellExecuteW(nullptr, L"open", L"shell:RecycleBinFolder", nullptr, nullptr, SW_SHOWNORMAL);
                            return 0;
                        } else if (cmd == 2) {
                            SHEmptyRecycleBinW(nullptr, nullptr, 0);
                            return 0;
                        }
                    }
                }
            }
            break;
        }
    }

    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

inline void SubclassAllExplorerTaskbars() {
    EnumWindows([](HWND w, LPARAM) -> BOOL {
        DWORD pid = 0;
        GetWindowThreadProcessId(w, &pid);
        if (pid != GetCurrentProcessId()) return TRUE;

        wchar_t cls[48]{};
        if (GetClassNameW(w, cls, ARRAYSIZE(cls)) <= 0) return TRUE;
        bool isPri = (wcscmp(cls, L"Shell_TrayWnd") == 0);
        bool isSec = (wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0);
        if (!isPri && !isSec) return TRUE;

        if (!FindDockByHwnd(w)) {
            if (WindhawkUtils::SetWindowSubclassFromAnyThread(w, TaskbarSubclassProc, 0)) {
                auto d = std::make_shared<DockWindowState>();
                d->hwnd = w;
                d->isPrimary = isPri;
                d->hMon = MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST);
                d->dpi = GetDpiForWindow(w);
                if (d->dpi == 0) d->dpi = 96;
                {
                    std::lock_guard<std::mutex> lk(g_dockMtx);
                    g_docks.push_back(d);
                }
                UpdateDockGenieProperties(d);
                PostMessageW(w, g_msgTaskbarApply, 0, 0);
            }
        }
        return TRUE;
    }, 0);
}

inline void ApplyAutoHideState(bool wantAutoHide) {
    HWND pri = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!pri) return;
    if (!g_savedAppBarState) {
        APPBARDATA abd{sizeof(abd)};
        abd.hWnd = pri;
        g_origAppBarState = static_cast<UINT>(SHAppBarMessage(ABM_GETSTATE, &abd));
        g_savedAppBarState = true;
    }
    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = pri;
    abd.lParam = wantAutoHide ? (g_origAppBarState | ABS_AUTOHIDE) : (g_origAppBarState & ~ABS_AUTOHIDE);
    if ((static_cast<UINT>(abd.lParam) & ABS_AUTOHIDE) != (g_origAppBarState & ABS_AUTOHIDE)) {
        g_changedAppBarState = true;
        SHAppBarMessage(ABM_SETSTATE, &abd);
    }
}

inline void TriggerWakeRefreshPulse() {
    if (g_unloading.load() || !GetSnap().dockEnabled) return;
    g_wakePulsePhase.store(1);
    std::lock_guard<std::mutex> lk(g_dockMtx);
    for (auto& d : g_docks) {
        if (IsWindow(d->hwnd)) {
            SendMessageTimeoutW(d->hwnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0, SMTO_ABORTIFHUNG, 100, nullptr);
            SetTimer(d->hwnd, kDockWakeTimer, 180, nullptr);
        }
    }
}

inline ULONG CALLBACK PowerResumeCallback(PVOID, ULONG type, PVOID) {
    if ((type == PBT_APMRESUMEAUTOMATIC || type == PBT_APMRESUMESUSPEND) && !g_unloading.load()) {
        if (g_explorerIpcWnd && IsWindow(g_explorerIpcWnd)) {
            PostMessageW(g_explorerIpcWnd, WM_APP + 310, 0, 0);
        }
    }
    return 0;
}

inline void CALLBACK ExplorerWinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObj, LONG, DWORD, DWORD) {
    if (g_unloading.load() || idObj != OBJID_WINDOW || !hwnd) return;
    if (event == EVENT_OBJECT_CREATE) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == GetCurrentProcessId()) {
            wchar_t cls[48]{};
            if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0 &&
                (wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0)) {
                if (g_explorerIpcWnd) PostMessageW(g_explorerIpcWnd, WM_APP + 311, 0, 0);
            }
        } else if (GetSnap().bounceLaunch && IsWindowVisible(hwnd)) {
            DWORD ex = static_cast<DWORD>(GetWindowLongPtrW(hwnd, GWL_EXSTYLE));
            if (!(ex & WS_EX_TOOLWINDOW)) {
                auto dock = FindDockForMonitor(MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST));
                if (dock && IsWindow(dock->hwnd)) PostMessageW(dock->hwnd, g_msgDockBouncePid, pid, 0);
            }
        }
    } else if (event == EVENT_SYSTEM_FOREGROUND || event == EVENT_OBJECT_LOCATIONCHANGE) {
        if (GetSnap().smartHideMax) {
            std::lock_guard<std::mutex> lk(g_dockMtx);
            for (auto& d : g_docks) {
                if (IsWindow(d->hwnd)) PostMessageW(d->hwnd, g_msgDockSmartHideCheck, 0, 0);
            }
        }
    }
}

inline LRESULT CALLBACK ExplorerIpcWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == g_ipc.msgReload && g_ipc.msgReload != 0) {
        RefreshExplorerSnapshotFromWhAndIpc();
        auto snap = GetSnap();
        ApplyAutoHideState(snap.dockEnabled && snap.autoHide);
        {
            std::lock_guard<std::mutex> lk(g_dockMtx);
            for (auto& d : g_docks) {
                if (IsWindow(d->hwnd)) {
                    SendMessageTimeoutW(d->hwnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0, SMTO_ABORTIFHUNG, 100, nullptr);
                    PostMessageW(d->hwnd, g_msgTaskbarApply, 0, 0);
                }
            }
        }
        ShipTraySnapshotToToolUi(true);
        return 0;
    }

    if (msg == WM_COPYDATA && lParam) {
        const auto* cds = reinterpret_cast<const COPYDATASTRUCT*>(lParam);
        if (cds->dwData == IpcHub::kCopyTrayForwardClick && cds->lpData && cds->cbData == sizeof(TrayClickWire)) {
            ForwardTrayClickFromToolUi(*reinterpret_cast<const TrayClickWire*>(cds->lpData));
            return TRUE;
        }
    }

    switch (msg) {
        case WM_APP + 310:
            TriggerWakeRefreshPulse();
            return 0;
        case WM_APP + 311:
            SubclassAllExplorerTaskbars();
            return 0;
        case WM_TIMER:
            if (wParam == kDockTrayFlushTimer) {
                ShipTraySnapshotToToolUi(false);
                return 0;
            }
            break;
        case WM_DESTROY:
            KillTimer(hwnd, kDockTrayFlushTimer);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

inline constexpr wchar_t kExplorerIpcClass[] = L"MacMaster_ExplorerIpc_v1";

inline DWORD WINAPI ExplorerIpcThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = ExplorerIpcWndProc;
    wc.hInstance = g_hMod;
    wc.lpszClassName = kExplorerIpcClass;
    if (RegisterClassExW(&wc) || GetLastError() == ERROR_CLASS_ALREADY_EXISTS) {
        g_explorerIpcWnd = CreateWindowExW(0, kExplorerIpcClass, L"MacMasterExplorerIpc", WS_OVERLAPPED,
                                           0, 0, 0, 0, nullptr, nullptr, g_hMod, nullptr);
        if (g_ipc.state && g_explorerIpcWnd) {
            g_ipc.state->explorerPid = GetCurrentProcessId();
            g_ipc.state->explorerIpcHwnd = reinterpret_cast<uint64_t>(g_explorerIpcWnd);
        }
    }

    if (g_explorerIpcWnd) {
        SetTimer(g_explorerIpcWnd, kDockTrayFlushTimer, 2000, nullptr);
        if (g_sys.pRegisterSuspendResumeNotification) {
            DEVICE_NOTIFY_SUBSCRIBE_PARAMETERS params{PowerResumeCallback, nullptr};
            g_powerNotify = g_sys.pRegisterSuspendResumeNotification(&params, DEVICE_NOTIFY_CALLBACK);
        }
        g_explorerWinHook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
                                            ExplorerWinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    }

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_explorerWinHook) { UnhookWinEvent(g_explorerWinHook); g_explorerWinHook = nullptr; }
    if (g_powerNotify && g_sys.pUnregisterSuspendResumeNotification) {
        g_sys.pUnregisterSuspendResumeNotification(g_powerNotify);
        g_powerNotify = nullptr;
    }
    if (g_explorerIpcWnd) { DestroyWindow(g_explorerIpcWnd); g_explorerIpcWnd = nullptr; }
    if (g_ipc.state) {
        g_ipc.state->explorerIpcHwnd = 0;
        g_ipc.state->explorerPid = 0;
    }
    UnregisterClassW(kExplorerIpcClass, g_hMod);
    CoUninitialize();
    return 0;
}

inline void HookTaskbarDll(HMODULE mod) {
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: virtual void __cdecl TrayUI::GetMinSize(struct HMONITOR__ *,struct tagSIZE *))"},
         &TrayUI_GetMinSize_Original, TrayUI_GetMinSize_Hook, true},
        {{LR"(public: void __cdecl TrayUI::_StuckTrayChange(void))"},
         &TrayUI__StuckTrayChange_Original, nullptr, true},
        {{LR"(public: void __cdecl TrayUI::_HandleSettingChange(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
         &TrayUI__HandleSettingChange_Original, TrayUI__HandleSettingChange_Hook, true},
        {{LR"(private: void __cdecl CSecondaryTray::_AutoHide(bool))"},
         &CSecondaryTray__AutoHide_Original, CSecondaryTray__AutoHide_Hook, true},
        {{LR"(public: virtual bool __cdecl IconContainer::IsStorageRecreationRequired(class CCoSimpleArray<unsigned int,4294967294,class CSimpleArrayStandardCompareHelper<unsigned int> > const &,enum IconContainerFlags))"},
         &IconContainer_IsStorageRecReq_Original, IconContainer_IsStorageRecReq_Hook, true},
        {{LR"(protected: void __cdecl CTaskBand::_OnSetProgressState(struct HWND__ * const,enum TBPFLAG))"},
         &CTaskBand_OnSetProgressState_Original, CTaskBand_OnSetProgressState_Hook, true},
    };
    WindhawkUtils::HookSymbols(mod, hooks, ARRAYSIZE(hooks));
}

inline void HookTaskbarViewDll(HMODULE mod) {
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
         &TaskbarConfiguration_GetFrameSize_Original, TaskbarConfiguration_GetFrameSize_Hook, true},
        {{LR"(public: double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(void))"},
         &TaskbarConfiguration_GetIconHeightInViewPixels_Original, TaskbarConfiguration_GetIconHeightInViewPixels_Hook, true},
        {{LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::MaxHeight(double)const )"},
         &TaskbarFrame_MaxHeight_Original, nullptr, true},
        {{LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::Height(double)const )",
          LR"(public: void __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::Height(double)const )"},
         &TaskbarFrame_Height_Original, TaskbarFrame_Height_Hook, true},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::OnGroupingModeChanged(void))"},
         &TaskbarController_OnGroupingModeChanged_Address, nullptr, true},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::UpdateFrameHeight(void))"},
         &TaskbarController_UpdateFrameHeight_Original, TaskbarController_UpdateFrameHeight_Hook, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &TaskbarFrame_MeasureOverride_Original, TaskbarFrame_MeasureOverride_Hook, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
         &TaskbarFrame_OnPointerMoved_Original, TaskbarFrame_OnPointerMoved_Hook, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerExited(void *))"},
         &TaskbarFrame_OnPointerExited_Original, TaskbarFrame_OnPointerExited_Hook, true},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateMultiWindowClip(void))"},
         &TaskListButton_UpdateMultiWindowClip_Original, StockIconHeightGuard_Hook<&TaskListButton_UpdateMultiWindowClip_Original>, true},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::CreateMultiWindowClip(void))"},
         &TaskListButton_CreateMultiWindowClip_Original, StockIconHeightGuard_Hook<&TaskListButton_CreateMultiWindowClip_Original>, true},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateBadge(void))"},
         &TaskListButton_UpdateBadge_Original, StockIconHeightGuard_Hook<&TaskListButton_UpdateBadge_Original>, true},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateButtonPadding(void))"},
         &TaskListButton_UpdateButtonPadding_Original, ButtonUpdate_Hook<&TaskListButton_UpdateButtonPadding_Original>, true},
        {{LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
         &TaskListButton_UpdateVisualStates_Original, ButtonUpdate_Hook<&TaskListButton_UpdateVisualStates_Original>, true},
        {{LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
         &SystemTrayController_GetFrameSize_Original, SystemTray_GetFrameSize_Hook<&SystemTrayController_GetFrameSize_Original>, true},
        {{LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
         &SystemTraySecondaryController_GetFrameSize_Original, SystemTray_GetFrameSize_Hook<&SystemTraySecondaryController_GetFrameSize_Original>, true},
    };
    WindhawkUtils::HookSymbols(mod, hooks, ARRAYSIZE(hooks));
}

inline void HookSystemTrayDll(HMODULE mod) {
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
         &SystemTrayController_GetFrameSize_Original, SystemTray_GetFrameSize_Hook<&SystemTrayController_GetFrameSize_Original>, true},
        {{LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
         &SystemTraySecondaryController_GetFrameSize_Original, SystemTray_GetFrameSize_Hook<&SystemTraySecondaryController_GetFrameSize_Original>, true},
    };
    WindhawkUtils::HookSymbols(mod, hooks, ARRAYSIZE(hooks));
}

inline std::atomic<bool> g_taskbarDllHooked{false};
inline std::atomic<bool> g_taskbarViewDllHooked{false};
inline std::atomic<bool> g_systemTrayDllHooked{false};

using LoadLibraryExW_t = HMODULE(WINAPI*)(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);
inline LoadLibraryExW_t Explorer_LoadLibraryExW_Original = nullptr;

inline void TryHookLoadedTaskbarModules() {
    if (!g_taskbarDllHooked.load()) {
        if (HMODULE tb = GetModuleHandleW(L"Taskbar.dll")) {
            if (!g_taskbarDllHooked.exchange(true)) HookTaskbarDll(tb);
        }
    }
    if (!g_taskbarViewDllHooked.load()) {
        if (HMODULE tbView = GetModuleHandleW(L"Taskbar.View.dll")) {
            if (!g_taskbarViewDllHooked.exchange(true)) HookTaskbarViewDll(tbView);
        }
    }
    if (!g_systemTrayDllHooked.load()) {
        if (HMODULE sysTray = GetModuleHandleW(L"SystemTray.dll")) {
            if (!g_systemTrayDllHooked.exchange(true)) HookSystemTrayDll(sysTray);
        }
    }
}

inline HMODULE WINAPI Explorer_LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE hMod = Explorer_LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (hMod && !g_unloading.load() && lpLibFileName &&
        !(dwFlags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE))) {
        const wchar_t* base = wcsrchr(lpLibFileName, L'\\');
        base = base ? (base + 1) : lpLibFileName;
        if (!g_taskbarViewDllHooked.load() && _wcsicmp(base, L"Taskbar.View.dll") == 0) {
            if (!g_taskbarViewDllHooked.exchange(true)) {
                HookTaskbarViewDll(hMod);
                Wh_ApplyHookOperations();
            }
        } else if (!g_systemTrayDllHooked.load() && _wcsicmp(base, L"SystemTray.dll") == 0) {
            if (!g_systemTrayDllHooked.exchange(true)) {
                HookSystemTrayDll(hMod);
                Wh_ApplyHookOperations();
            }
        } else if (!g_taskbarDllHooked.load() && _wcsicmp(base, L"Taskbar.dll") == 0) {
            if (!g_taskbarDllHooked.exchange(true)) {
                HookTaskbarDll(hMod);
                Wh_ApplyHookOperations();
            }
        }
    }
    return hMod;
}

inline void ApplyTaskbarHeight() {
    std::vector<HWND> taskbars;
    {
        std::lock_guard<std::mutex> lk(g_dockMtx);
        for (auto& d : g_docks) {
            if (IsWindow(d->hwnd)) taskbars.push_back(d->hwnd);
        }
    }
    for (HWND tb : taskbars) {
        HWND msTask = nullptr;
        if (HWND rebar = FindWindowExW(tb, nullptr, L"ReBarWindow32", nullptr)) {
            msTask = FindWindowExW(rebar, nullptr, L"MSTaskSwWClass", nullptr);
        }
        if (!msTask) {
            msTask = FindWindowExW(tb, nullptr, L"MSTaskSwWClass", nullptr);
        }
        if (msTask) {
            SendMessageTimeoutW(msTask, 0x452, 3, 0, SMTO_ABORTIFHUNG, 100, nullptr);
        }
        SendMessageTimeoutW(tb, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0, SMTO_ABORTIFHUNG, 150, nullptr);
        PostMessageW(tb, g_msgTaskbarApply, 0, 0);
    }
}

inline bool Init() {
    g_msgTaskbarApply = RegisterWindowMessageW(L"MacMaster_Dock_Apply_v1");
    g_msgDockHoverUpdate = RegisterWindowMessageW(L"MacMaster_Dock_Hover_v1");
    g_msgDockSmartHideCheck = RegisterWindowMessageW(L"MacMaster_Dock_SmartHide_v1");
    g_msgDockBouncePid = RegisterWindowMessageW(L"MacMaster_Dock_Bounce_v1");
    g_msgRestoreTaskbarOnUninit = RegisterWindowMessageW(L"MacMaster_Dock_Restore_v1");
    g_msgGenieLookupV3 = RegisterWindowMessageW(L"WinMac.Dock.GenieLookup.v3");

    RefreshExplorerSnapshotFromWhAndIpc();

    if (HMODULE u32 = GetModuleHandleW(L"user32.dll")) {
        if (auto* orig = reinterpret_cast<ShowWindow_t>((void*)GetProcAddress(u32, "ShowWindow"))) {
            WindhawkUtils::SetFunctionHook(orig, ShowWindow_Hook, &ShowWindow_Original);
        }
    }
    if (HMODULE kb = GetModuleHandleW(L"kernelbase.dll")) {
        if (auto* origLoad = reinterpret_cast<LoadLibraryExW_t>((void*)GetProcAddress(kb, "LoadLibraryExW"))) {
            WindhawkUtils::SetFunctionHook(origLoad, Explorer_LoadLibraryExW_Hook, &Explorer_LoadLibraryExW_Original);
        }
    } else if (HMODULE k32 = GetModuleHandleW(L"kernel32.dll")) {
        if (auto* origLoad = reinterpret_cast<LoadLibraryExW_t>((void*)GetProcAddress(k32, "LoadLibraryExW"))) {
            WindhawkUtils::SetFunctionHook(origLoad, Explorer_LoadLibraryExW_Hook, &Explorer_LoadLibraryExW_Original);
        }
    }

    TryHookLoadedTaskbarModules();

    return true;
}

inline void AfterInit() {
    g_explorerIpcThread = CreateThread(nullptr, 0, ExplorerIpcThreadProc, nullptr, 0, &g_explorerIpcTid);
    g_launcherStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_launcherThread = CreateThread(nullptr, 0, ToolModWatchdogProc, nullptr, 0, nullptr);

    SubclassAllExplorerTaskbars();
    auto snap = GetSnap();
    ApplyAutoHideState(snap.dockEnabled && snap.autoHide);
    ApplyTaskbarHeight();
    ReplayTaskbarCreatedForTrayCapture();
}

inline void BeforeUninit() {
    if (g_launcherStopEvent) SetEvent(g_launcherStopEvent);
    if (g_launcherThread) {
        WaitForSingleObject(g_launcherThread, 3000);
        CloseHandle(g_launcherThread);
        g_launcherThread = nullptr;
    }
    if (g_launcherStopEvent) {
        CloseHandle(g_launcherStopEvent);
        g_launcherStopEvent = nullptr;
    }

    if (g_changedAppBarState && g_savedAppBarState) {
        if (HWND pri = FindWindowW(L"Shell_TrayWnd", nullptr)) {
            APPBARDATA abd{sizeof(abd)};
            abd.hWnd = pri;
            abd.lParam = g_origAppBarState;
            SHAppBarMessage(ABM_SETSTATE, &abd);
        }
        g_changedAppBarState = false;
    }

    std::vector<std::shared_ptr<DockWindowState>> copy;
    {
        std::lock_guard<std::mutex> lk(g_dockMtx);
        copy = g_docks;
    }
    for (auto& d : copy) {
        if (IsWindow(d->hwnd)) {
            SendMessageTimeoutW(d->hwnd, g_msgRestoreTaskbarOnUninit, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, nullptr);
            SendMessageTimeoutW(d->hwnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0, SMTO_ABORTIFHUNG, 100, nullptr);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(d->hwnd, TaskbarSubclassProc);
            RemovePropW(d->hwnd, L"WinMac.Dock.GenieEdge.v2");
            RemovePropW(d->hwnd, L"WinMac.Dock.GenieCenter.v2");
            RedrawWindow(d->hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
        }
    }
    {
        std::lock_guard<std::mutex> lk(g_dockMtx);
        g_docks.clear();
    }

    g_taskbarDllHooked.store(false);
    g_taskbarViewDllHooked.store(false);
    g_systemTrayDllHooked.store(false);

    if (g_explorerIpcWnd && IsWindow(g_explorerIpcWnd)) {
        PostMessageW(g_explorerIpcWnd, WM_CLOSE, 0, 0);
    }
    if (g_explorerIpcThread) {
        WaitForSingleObject(g_explorerIpcThread, 3000);
        CloseHandle(g_explorerIpcThread);
        g_explorerIpcThread = nullptr;
    }
}

inline void Uninit() {
    // Runs AFTER Windhawk removes function hooks cleanly: unhide any tracked native OSD island.
    RestoreAllSuppressedOsdWindows();
}

}  // namespace MacMaster::ExplorerHost

// ============================================================================
// 10. PHASE 2 SHELL HOSTS (Notifications in ShellExperienceHost, Launchpad Start Hook)
// ============================================================================
// BEGIN PHASE2_SHELL_HOSTS
namespace MacMaster::ShellHosts {

namespace winrt {
using namespace ::winrt;
using namespace ::winrt::Windows::UI;
using namespace ::winrt::Windows::UI::Xaml;
using namespace ::winrt::Windows::UI::Xaml::Controls;
using namespace ::winrt::Windows::UI::Xaml::Media;
}  // namespace winrt

inline thread_local bool t_inToastPositionView = false;
inline std::mutex g_notifMtx;
inline std::vector<HWND> g_trackedToastHwnds;
inline std::vector<winrt::weak_ref<winrt::FrameworkElement>> g_styledNotifElements;
inline UINT g_msgRestoreNotifsOnUninit = 0;

inline bool IsActionCenterCoreWindow(HWND hwnd) {
    if (!hwnd) return false;
    wchar_t cls[64]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) <= 0 || wcscmp(cls, L"Windows.UI.Core.CoreWindow") != 0) {
        return false;
    }
    wchar_t title[128]{};
    GetWindowTextW(hwnd, title, ARRAYSIZE(title));
    if (_wcsicmp(title, L"New notification") == 0 || wcsstr(title, L"Notification") != nullptr) {
        return true;
    }
    using GetThreadDescription_t = HRESULT(WINAPI*)(HANDLE, PWSTR*);
    static auto pGetThreadDescription = reinterpret_cast<GetThreadDescription_t>(
        (void*)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetThreadDescription"));
    if (pGetThreadDescription) {
        DWORD tid = GetWindowThreadProcessId(hwnd, nullptr);
        if (HANDLE th = tid ? OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid) : nullptr) {
            PWSTR desc = nullptr;
            bool match = (SUCCEEDED(pGetThreadDescription(th, &desc)) && desc && _wcsicmp(desc, L"ActionCenter") == 0);
            if (desc) LocalFree(desc);
            CloseHandle(th);
            if (match) return true;
        }
    }
    return false;
}

inline void WalkAndStyleToastCards(const winrt::DependencyObject& root,
                                   bool applyStyle,
                                   uint32_t glassArgb,
                                   uint32_t borderArgb,
                                   bool isDark,
                                   bool isOled) {
    if (!root) return;
    auto argbToColor = [](uint32_t argb) -> winrt::Color {
        return winrt::Color{
            static_cast<uint8_t>((argb >> 24) & 0xFF),
            static_cast<uint8_t>((argb >> 16) & 0xFF),
            static_cast<uint8_t>((argb >> 8) & 0xFF),
            static_cast<uint8_t>(argb & 0xFF),
        };
    };

    int count = winrt::VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; i++) {
        auto child = winrt::VisualTreeHelper::GetChild(root, i);
        if (!child) continue;
        if (auto fe = child.try_as<winrt::FrameworkElement>()) {
            auto name = fe.Name();
            if (name == L"ToastCenterGrid" || name == L"MainGrid" ||
                name == L"RevealGrid" || name == L"RevealGrid2" ||
                name == L"ToastBackgroundBorder" || name == L"ToastBackgroundBorder2") {
                if (auto grd = fe.try_as<winrt::Grid>()) {
                    if (applyStyle) {
                        winrt::AcrylicBrush acrylic{};
                        acrylic.BackgroundSource(winrt::AcrylicBackgroundSource::HostBackdrop);
                        acrylic.TintColor(argbToColor(glassArgb | 0xFF000000u));
                        acrylic.FallbackColor(argbToColor(glassArgb));
                        acrylic.TintOpacity(isOled ? 0.90 : (isDark ? 0.66 : 0.72));
                        grd.Background(acrylic);
                        grd.CornerRadius(winrt::CornerRadius{14.0, 14.0, 14.0, 14.0});
                        grd.BorderBrush(winrt::SolidColorBrush{argbToColor(borderArgb)});
                        grd.BorderThickness(winrt::Thickness{1.0, 1.0, 1.0, 1.0});
                        g_styledNotifElements.push_back(winrt::make_weak(fe));
                    } else {
                        grd.ClearValue(winrt::Panel::BackgroundProperty());
                        grd.ClearValue(winrt::Grid::CornerRadiusProperty());
                        grd.ClearValue(winrt::Grid::BorderBrushProperty());
                        grd.ClearValue(winrt::Grid::BorderThicknessProperty());
                    }
                } else if (auto brd = fe.try_as<winrt::Border>()) {
                    if (applyStyle) {
                        winrt::AcrylicBrush acrylic{};
                        acrylic.BackgroundSource(winrt::AcrylicBackgroundSource::HostBackdrop);
                        acrylic.TintColor(argbToColor(glassArgb | 0xFF000000u));
                        acrylic.FallbackColor(argbToColor(glassArgb));
                        acrylic.TintOpacity(isOled ? 0.90 : (isDark ? 0.66 : 0.72));
                        brd.Background(acrylic);
                        brd.CornerRadius(winrt::CornerRadius{14.0, 14.0, 14.0, 14.0});
                        brd.BorderBrush(winrt::SolidColorBrush{argbToColor(borderArgb)});
                        brd.BorderThickness(winrt::Thickness{1.0, 1.0, 1.0, 1.0});
                        g_styledNotifElements.push_back(winrt::make_weak(fe));
                    } else {
                        brd.ClearValue(winrt::Border::BackgroundProperty());
                        brd.ClearValue(winrt::Border::CornerRadiusProperty());
                        brd.ClearValue(winrt::Border::BorderBrushProperty());
                        brd.ClearValue(winrt::Border::BorderThicknessProperty());
                    }
                } else if (auto pnl = fe.try_as<winrt::Panel>()) {
                    if (applyStyle) {
                        winrt::AcrylicBrush acrylic{};
                        acrylic.BackgroundSource(winrt::AcrylicBackgroundSource::HostBackdrop);
                        acrylic.TintColor(argbToColor(glassArgb | 0xFF000000u));
                        acrylic.FallbackColor(argbToColor(glassArgb));
                        acrylic.TintOpacity(isOled ? 0.90 : (isDark ? 0.66 : 0.72));
                        pnl.Background(acrylic);
                        g_styledNotifElements.push_back(winrt::make_weak(fe));
                    } else {
                        pnl.ClearValue(winrt::Panel::BackgroundProperty());
                    }
                }
            }
        }
        WalkAndStyleToastCards(child, applyStyle, glassArgb, borderArgb, isDark, isOled);
    }
}

inline void ApplyOrRestoreToastThemeOnCurrentThread(bool forceRestore = false) {
    try {
        auto win = winrt::Window::Current();
        if (!win) return;
        auto content = win.Content();
        if (!content) return;

        bool enableRestyle = !forceRestore && !g_unloading.load() && g_ipc.state &&
                             g_ipc.state->notificationsEnabled && g_ipc.state->notificationsRestyle;
        if (!enableRestyle) {
            for (auto& wk : g_styledNotifElements) {
                if (auto fe = wk.get()) {
                    if (auto grd = fe.try_as<winrt::Grid>()) {
                        grd.ClearValue(winrt::Panel::BackgroundProperty());
                        grd.ClearValue(winrt::Grid::CornerRadiusProperty());
                        grd.ClearValue(winrt::Grid::BorderBrushProperty());
                        grd.ClearValue(winrt::Grid::BorderThicknessProperty());
                    } else if (auto brd = fe.try_as<winrt::Border>()) {
                        brd.ClearValue(winrt::Border::BackgroundProperty());
                        brd.ClearValue(winrt::Border::CornerRadiusProperty());
                        brd.ClearValue(winrt::Border::BorderBrushProperty());
                        brd.ClearValue(winrt::Border::BorderThicknessProperty());
                    } else if (auto pnl = fe.try_as<winrt::Panel>()) {
                        pnl.ClearValue(winrt::Panel::BackgroundProperty());
                    }
                }
            }
            g_styledNotifElements.clear();
            return;
        }

        g_styledNotifElements.clear();
        WalkAndStyleToastCards(content, true, g_ipc.state->glassArgb, g_ipc.state->borderArgb,
                               g_ipc.state->isDark != 0, g_ipc.state->isOled != 0);
    } catch (...) {
    }
}

inline LRESULT CALLBACK ToastWindowSubclassProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam,
                                                DWORD_PTR) {
    if (uMsg == g_ipc.msgNotifSync && g_ipc.msgNotifSync != 0) {
        ApplyOrRestoreToastThemeOnCurrentThread(false);
        return 0;
    }
    if (uMsg == g_msgRestoreNotifsOnUninit && g_msgRestoreNotifsOnUninit != 0) {
        ApplyOrRestoreToastThemeOnCurrentThread(true);
        return 0;
    }
    return DefSubclassProc(hWnd, uMsg, wParam, lParam);
}

inline void TrackToastHwnd(HWND hWnd) {
    bool tracked = false;
    {
        std::lock_guard<std::mutex> lk(g_notifMtx);
        for (HWND h : g_trackedToastHwnds) {
            if (h == hWnd) { tracked = true; break; }
        }
        if (!tracked) g_trackedToastHwnds.push_back(hWnd);
    }
    if (!tracked) {
        WindhawkUtils::SetWindowSubclassFromAnyThread(hWnd, ToastWindowSubclassProc, 0);
    }
}

using PositionView_t = HRESULT(WINAPI*)(void* pThis);
inline PositionView_t CToastCenterExperienceManager_PositionView_Original = nullptr;

inline HRESULT WINAPI CToastCenterExperienceManager_PositionView_Hook(void* pThis) {
    t_inToastPositionView = true;
    HRESULT hr = CToastCenterExperienceManager_PositionView_Original
                     ? CToastCenterExperienceManager_PositionView_Original(pThis)
                     : S_OK;
    if (!g_unloading.load()) {
        ApplyOrRestoreToastThemeOnCurrentThread(false);
    }
    t_inToastPositionView = false;
    return hr;
}

using SetWindowPos_t = decltype(&SetWindowPos);
inline SetWindowPos_t SetWindowPos_Original = nullptr;

inline BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if (!g_unloading.load() && hWnd && g_ipc.state && g_ipc.state->notificationsEnabled &&
        !(uFlags & SWP_NOMOVE) && (t_inToastPositionView || IsActionCenterCoreWindow(hWnd))) {
        TrackToastHwnd(hWnd);
        if (cx <= 0 || cy <= 0) {
            RECT wr{};
            if (GetWindowRect(hWnd, &wr)) {
                if (cx <= 0) cx = wr.right - wr.left;
                if (cy <= 0) cy = wr.bottom - wr.top;
            }
        }
        POINT origin{0, 0};
        HMONITOR mon = MonitorFromPoint(origin, MONITOR_DEFAULTTOPRIMARY);
        MONITORINFO mi{sizeof(mi)};
        if (GetMonitorInfoW(mon, &mi)) {
            UINT dpi = GetDpiForWindow(hWnd);
            if (dpi == 0) dpi = 96;
            int barH = MulDiv(g_ipc.state->menuBarHeightDip, dpi, 96);
            int topGap = MulDiv(g_ipc.state->notificationsTopGap, dpi, 96);
            int rightMargin = MulDiv(g_ipc.state->notificationsRightMargin, dpi, 96);
            if (cx > 0) {
                X = mi.rcMonitor.right - cx - rightMargin;
            }
            Y = mi.rcMonitor.top + barH + topGap;
        }
        // Restyle toast cards whenever repositioned on UI thread
        if (GetWindowThreadProcessId(hWnd, nullptr) == GetCurrentThreadId()) {
            ApplyOrRestoreToastThemeOnCurrentThread(false);
        }
    }
    return SetWindowPos_Original ? SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags) : FALSE;
}

using MonitorFromPoint_t = decltype(&MonitorFromPoint);
inline MonitorFromPoint_t MonitorFromPoint_Original = nullptr;

inline HMONITOR WINAPI MonitorFromPoint_Hook(POINT pt, DWORD dwFlags) {
    if (!g_unloading.load() && t_inToastPositionView && g_ipc.state && g_ipc.state->notificationsEnabled) {
        return MonitorFromPoint_Original ? MonitorFromPoint_Original({0, 0}, MONITOR_DEFAULTTOPRIMARY) : nullptr;
    }
    return MonitorFromPoint_Original ? MonitorFromPoint_Original(pt, dwFlags) : nullptr;
}

// Intercept VisualStateManager::GoToState on Windows.UI.Xaml.dll so toasts animate smoothly cleanly.
using VsmGoToState_t = HRESULT(WINAPI*)(void* pThis, void* control, HSTRING stateName, boolean useTransitions, boolean* succeeded);
inline VsmGoToState_t VsmGoToState_Original = nullptr;

inline HRESULT WINAPI VsmGoToState_Hook(void* pThis, void* control, HSTRING stateName, boolean useTransitions, boolean* succeeded) {
    if (!g_unloading.load() && g_ipc.state && g_ipc.state->notificationsEnabled && stateName) {
        PCWSTR raw = WindowsGetStringRawBuffer(stateName, nullptr);
        if (raw && wcscmp(raw, L"ShownBottom") == 0) {
            HSTRING topState = nullptr;
            if (SUCCEEDED(WindowsCreateString(L"Shown", 5, &topState)) && topState) {
                HRESULT hr = VsmGoToState_Original ? VsmGoToState_Original(pThis, control, topState, useTransitions, succeeded) : S_OK;
                WindowsDeleteString(topState);
                return hr;
            }
        }
    }
    return VsmGoToState_Original ? VsmGoToState_Original(pThis, control, stateName, useTransitions, succeeded) : S_OK;
}

inline std::atomic<bool> g_shellTwinUiHooked{false};
inline std::atomic<bool> g_shellVsmHooked{false};

using ShellLoadLibraryExW_t = HMODULE(WINAPI*)(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags);
inline ShellLoadLibraryExW_t Shell_LoadLibraryExW_Original = nullptr;

inline void HookVisualStateManager() {
    if (g_shellVsmHooked.load()) return;
    HMODULE xaml = GetModuleHandleW(L"Windows.UI.Xaml.dll");
    if (!xaml) return;
    using DllGetActivationFactory_t = HRESULT(WINAPI*)(HSTRING, ::IActivationFactory**);
    auto pGetFactory = reinterpret_cast<DllGetActivationFactory_t>(
        (void*)GetProcAddress(xaml, "DllGetActivationFactory"));
    if (!pGetFactory) return;

    winrt::hstring vsmName = winrt::name_of<winrt::VisualStateManager>();
    if (vsmName.empty()) vsmName = L"Windows.UI.Xaml.VisualStateManager";
    HSTRING hsClass = nullptr;
    if (FAILED(WindowsCreateString(vsmName.c_str(), static_cast<UINT32>(wcslen(vsmName.c_str())), &hsClass)) || !hsClass) return;

    ::IActivationFactory* factory = nullptr;
    if (SUCCEEDED(pGetFactory(hsClass, &factory)) && factory) {
        auto iid = winrt::guid_of<winrt::IVisualStateManagerStatics>();
        ::IUnknown* statics = nullptr;
        if (SUCCEEDED(factory->QueryInterface(*reinterpret_cast<const IID*>(&iid), reinterpret_cast<void**>(&statics))) && statics) {
            void** vtable = *reinterpret_cast<void***>(statics);
            constexpr size_t kGoToStateSlot = 10;
            if (vtable && vtable[kGoToStateSlot]) {
                if (!g_shellVsmHooked.exchange(true)) {
                    WindhawkUtils::SetFunctionHook(reinterpret_cast<VsmGoToState_t>(vtable[kGoToStateSlot]),
                                                   VsmGoToState_Hook, &VsmGoToState_Original);
                }
            }
            statics->Release();
        }
        factory->Release();
    }
    WindowsDeleteString(hsClass);
}

inline void HookShellExperienceTwinUi(HMODULE twinui) {
    if (!twinui || g_shellTwinUiHooked.exchange(true)) return;
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(private: long __cdecl CToastCenterExperienceManager::PositionView(void))"},
         &CToastCenterExperienceManager_PositionView_Original,
         CToastCenterExperienceManager_PositionView_Hook, true},
    };
    WindhawkUtils::HookSymbols(twinui, hooks, ARRAYSIZE(hooks));
}

inline void HookStartMenuTwinUi(HMODULE twinui);

template <bool IsStartMenuHost>
inline HMODULE WINAPI Shell_LoadLibraryExW_Hook(LPCWSTR lpLibFileName, HANDLE hFile, DWORD dwFlags) {
    HMODULE hMod = Shell_LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (hMod && !g_unloading.load() && lpLibFileName &&
        !(dwFlags & (LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE | LOAD_LIBRARY_AS_IMAGE_RESOURCE))) {
        const wchar_t* base = wcsrchr(lpLibFileName, L'\\');
        base = base ? (base + 1) : lpLibFileName;
        if (!g_shellTwinUiHooked.load() && _wcsicmp(base, L"twinui.pcshell.dll") == 0) {
            if constexpr (IsStartMenuHost) {
                HookStartMenuTwinUi(hMod);
            } else {
                HookShellExperienceTwinUi(hMod);
            }
            Wh_ApplyHookOperations();
        } else if constexpr (!IsStartMenuHost) {
            if (!g_shellVsmHooked.load() && _wcsicmp(base, L"Windows.UI.Xaml.dll") == 0) {
                HookVisualStateManager();
                Wh_ApplyHookOperations();
            }
        }
    }
    return hMod;
}

inline bool InitShellExperience() {
    g_msgRestoreNotifsOnUninit = RegisterWindowMessageW(L"MacMaster_Notifs_Restore_v1");

    if (HMODULE u32 = GetModuleHandleW(L"user32.dll")) {
        if (auto* pSwp = reinterpret_cast<SetWindowPos_t>((void*)GetProcAddress(u32, "SetWindowPos"))) {
            WindhawkUtils::SetFunctionHook(pSwp, SetWindowPos_Hook, &SetWindowPos_Original);
        }
        if (auto* pMfp = reinterpret_cast<MonitorFromPoint_t>((void*)GetProcAddress(u32, "MonitorFromPoint"))) {
            WindhawkUtils::SetFunctionHook(pMfp, MonitorFromPoint_Hook, &MonitorFromPoint_Original);
        }
    }
    if (HMODULE kb = GetModuleHandleW(L"kernelbase.dll")) {
        if (auto* pLoad = reinterpret_cast<ShellLoadLibraryExW_t>((void*)GetProcAddress(kb, "LoadLibraryExW"))) {
            WindhawkUtils::SetFunctionHook(pLoad, Shell_LoadLibraryExW_Hook<false>, &Shell_LoadLibraryExW_Original);
        }
    } else if (HMODULE k32 = GetModuleHandleW(L"kernel32.dll")) {
        if (auto* pLoad = reinterpret_cast<ShellLoadLibraryExW_t>((void*)GetProcAddress(k32, "LoadLibraryExW"))) {
            WindhawkUtils::SetFunctionHook(pLoad, Shell_LoadLibraryExW_Hook<false>, &Shell_LoadLibraryExW_Original);
        }
    }
    if (HMODULE twinui = GetModuleHandleW(L"twinui.pcshell.dll")) {
        HookShellExperienceTwinUi(twinui);
    }
    HookVisualStateManager();
    return true;
}

inline void BeforeUninitShellExperience() {
    std::vector<HWND> list;
    {
        std::lock_guard<std::mutex> lk(g_notifMtx);
        list = g_trackedToastHwnds;
    }
    for (HWND h : list) {
        if (IsWindow(h)) {
            SendMessageTimeoutW(h, g_msgRestoreNotifsOnUninit, 0, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, nullptr);
            WindhawkUtils::RemoveWindowSubclassFromAnyThread(h, ToastWindowSubclassProc);
        }
    }
}

inline void UninitShellExperience() {
    std::lock_guard<std::mutex> lk(g_notifMtx);
    g_trackedToastHwnds.clear();
    g_shellTwinUiHooked.store(false);
    g_shellVsmHooked.store(false);
}

// ---- StartMenuExperienceHost.exe Launchpad Start-Key Intercept ----

using ShowStartView_t = HRESULT(WINAPI*)(void* pThis, int method, int flags);
inline ShowStartView_t XamlLauncher_ShowStartView_Original = nullptr;

inline HRESULT WINAPI XamlLauncher_ShowStartView_Hook(void* pThis, int method, int flags) {
    if (!g_unloading.load() && g_ipc.state && g_ipc.state->spotlightOverrideStart != 0) {
        if (HWND tool = g_ipc.ToolUiHwnd(); tool && IsWindow(tool)) {
            PostMessageW(tool, g_ipc.msgToggleLaunchpad, 0, 0);
            return S_OK;
        }
    }
    return XamlLauncher_ShowStartView_Original ? XamlLauncher_ShowStartView_Original(pThis, method, flags) : S_OK;
}

inline void HookStartMenuTwinUi(HMODULE twinui) {
    if (!twinui || g_shellTwinUiHooked.exchange(true)) return;
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: virtual long __cdecl XamlLauncher::ShowStartView(enum IMMERSIVELAUNCHERSHOWMETHOD,enum IMMERSIVELAUNCHERSHOWFLAGS))"},
         &XamlLauncher_ShowStartView_Original, XamlLauncher_ShowStartView_Hook, true},
    };
    WindhawkUtils::HookSymbols(twinui, hooks, ARRAYSIZE(hooks));
}

inline bool InitStartMenuHost() {
    if (HMODULE kb = GetModuleHandleW(L"kernelbase.dll")) {
        if (auto* pLoad = reinterpret_cast<ShellLoadLibraryExW_t>((void*)GetProcAddress(kb, "LoadLibraryExW"))) {
            WindhawkUtils::SetFunctionHook(pLoad, Shell_LoadLibraryExW_Hook<true>, &Shell_LoadLibraryExW_Original);
        }
    } else if (HMODULE k32 = GetModuleHandleW(L"kernel32.dll")) {
        if (auto* pLoad = reinterpret_cast<ShellLoadLibraryExW_t>((void*)GetProcAddress(k32, "LoadLibraryExW"))) {
            WindhawkUtils::SetFunctionHook(pLoad, Shell_LoadLibraryExW_Hook<true>, &Shell_LoadLibraryExW_Original);
        }
    }
    if (HMODULE twinui = GetModuleHandleW(L"twinui.pcshell.dll")) {
        HookStartMenuTwinUi(twinui);
    }
    return true;
}

inline void BeforeUninitStartMenuHost() {}

inline void UninitStartMenuHost() {
    g_shellTwinUiHooked.store(false);
}

}  // namespace MacMaster::ShellHosts
// END PHASE2_SHELL_HOSTS

// ============================================================================
// 11. WINDHAWK LIFECYCLE & TOOL-MOD PROCESS BOOTSTRAP
// ============================================================================

namespace MacMaster::Lifecycle {

inline HANDLE g_toolSingleMutex = nullptr;
inline void* g_exeEntryAddress = nullptr;

using ExeEntry_t = int(WINAPI*)();
inline ExeEntry_t ExeEntry_Original = nullptr;

inline int WINAPI ExeEntry_Hook() {
    // Keep windhawk.exe -tool-mod alive cleanly without launching Windhawk GUI.
    ExitThread(0);
    return 0;
}

inline bool InstallToolModEntryPointHook() {
    HMODULE exeMod = GetModuleHandleW(nullptr);
    if (!exeMod) return false;
    auto* base = reinterpret_cast<BYTE*>(exeMod);
    auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE || !nt->OptionalHeader.AddressOfEntryPoint) return false;
    g_exeEntryAddress = base + nt->OptionalHeader.AddressOfEntryPoint;
    return WindhawkUtils::SetFunctionHook(reinterpret_cast<ExeEntry_t>(g_exeEntryAddress), ExeEntry_Hook, &ExeEntry_Original) != FALSE;
}

inline HostRole DetectHostRole() {
    wchar_t path[MAX_PATH]{};
    if (GetModuleFileNameW(nullptr, path, ARRAYSIZE(path)) == 0) return HostRole::Unknown;
    PCWSTR name = wcsrchr(path, L'\\');
    name = name ? (name + 1) : path;

    if (_wcsicmp(name, L"explorer.exe") == 0) return HostRole::Explorer;
    if (_wcsicmp(name, L"ShellExperienceHost.exe") == 0) return HostRole::ShellExperience;
    if (_wcsicmp(name, L"StartMenuExperienceHost.exe") == 0) return HostRole::StartHost;

    if (_wcsicmp(name, L"windhawk.exe") == 0) {
        DWORD sessionId = 0;
        if (!ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) || sessionId == 0) {
            return HostRole::Unknown;
        }
        PCWSTR cmd = GetCommandLineW();
        if (cmd && wcsstr(cmd, L"-service") != nullptr) {
            return HostRole::Unknown;
        }
        if (cmd && wcsstr(cmd, L"-tool-mod") != nullptr && wcsstr(cmd, WH_MOD_ID) != nullptr) {
            return HostRole::ToolUI;
        }
        return HostRole::ToolLauncher;
    }
    return HostRole::Unknown;
}

inline void LaunchToolModFromWindhawkDesktop() {
    HANDLE mut = OpenMutexW(SYNCHRONIZE, FALSE, L"windhawk-tool-mod_" WH_MOD_ID);
    if (mut) {
        CloseHandle(mut);
        return;
    }

    wchar_t exePath[MAX_PATH]{};
    if (GetModuleFileNameW(nullptr, exePath, ARRAYSIZE(exePath)) == 0) return;

    std::wstring cmd = std::wstring(L"\"") + exePath + L"\" -tool-mod \"" + WH_MOD_ID + L"\"";
    std::vector<wchar_t> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back(L'\0');

    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi{};

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES,
        BOOL, DWORD, LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION, PHANDLE);
    CreateProcessInternalW_t pCreateInternal = nullptr;
    if (HMODULE kb = GetModuleHandleW(L"kernelbase.dll")) {
        pCreateInternal = reinterpret_cast<CreateProcessInternalW_t>(
            (void*)GetProcAddress(kb, "CreateProcessInternalW"));
    }

    BOOL ok = FALSE;
    if (pCreateInternal) {
        ok = pCreateInternal(nullptr, exePath, cmdBuf.data(), nullptr, nullptr, FALSE,
                             CREATE_NO_WINDOW | CREATE_DEFAULT_ERROR_MODE, nullptr, nullptr, &si, &pi, nullptr);
    } else {
        ok = CreateProcessW(exePath, cmdBuf.data(), nullptr, nullptr, FALSE,
                            CREATE_NO_WINDOW | CREATE_DEFAULT_ERROR_MODE, nullptr, nullptr, &si, &pi);
    }
    if (ok) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

}  // namespace MacMaster::Lifecycle

BOOL Wh_ModInit() {
    using namespace MacMaster;

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<PCWSTR>(&Wh_ModInit), &g_hMod);
    g_unloading.store(false);
    g_role = Lifecycle::DetectHostRole();
    if (g_role == HostRole::Unknown) {
        return FALSE;
    }
    if (g_role == HostRole::ToolLauncher) {
        return TRUE;
    }

    g_sys.InitCore();
    if (!g_ipc.Open()) {
        Wh_Log(L"Failed to open SharedState mapping");
        return FALSE;
    }

    switch (g_role) {
        case HostRole::ToolUI: {
            Lifecycle::g_toolSingleMutex = CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
            if (!Lifecycle::g_toolSingleMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
                if (Lifecycle::g_toolSingleMutex) {
                    CloseHandle(Lifecycle::g_toolSingleMutex);
                    Lifecycle::g_toolSingleMutex = nullptr;
                }
                g_ipc.Close();
                return FALSE;
            }
            if (!Lifecycle::InstallToolModEntryPointHook()) {
                CloseHandle(Lifecycle::g_toolSingleMutex);
                Lifecycle::g_toolSingleMutex = nullptr;
                g_ipc.Close();
                return FALSE;
            }
            // Start ToolUI message loop immediately inside Wh_ModInit because ExitThread(0) on ExeEntry skips Wh_ModAfterInit.
            g_toolUiThread = CreateThread(nullptr, 0, ToolUiThreadProc, nullptr, 0, &g_toolUiThreadId);
            if (!g_toolUiThread) {
                CloseHandle(Lifecycle::g_toolSingleMutex);
                Lifecycle::g_toolSingleMutex = nullptr;
                g_ipc.Close();
                return FALSE;
            }
            return TRUE;
        }
        case HostRole::Explorer:
            return ExplorerHost::Init() ? TRUE : FALSE;
        case HostRole::ShellExperience:
            return ShellHosts::InitShellExperience() ? TRUE : FALSE;
        case HostRole::StartHost:
            return ShellHosts::InitStartMenuHost() ? TRUE : FALSE;
        default:
            return FALSE;
    }
}

void Wh_ModAfterInit() {
    using namespace MacMaster;
    if (g_role == HostRole::ToolLauncher) {
        Lifecycle::LaunchToolModFromWindhawkDesktop();
    } else if (g_role == HostRole::Explorer) {
        ExplorerHost::AfterInit();
    }
}

void Wh_ModBeforeUninit() {
    using namespace MacMaster;
    g_unloading.store(true);

    if (g_role == HostRole::ToolUI) {
        if (g_toolUiMainWnd && IsWindow(g_toolUiMainWnd)) {
            PostMessageW(g_toolUiMainWnd, WM_CLOSE, 0, 0);
        }
        if (g_toolUiThreadId) {
            PostThreadMessageW(g_toolUiThreadId, WM_QUIT, 0, 0);
        }
        if (g_toolUiThread) {
            WaitForSingleObject(g_toolUiThread, 5000);
            CloseHandle(g_toolUiThread);
            g_toolUiThread = nullptr;
        }
    } else if (g_role == HostRole::Explorer) {
        ExplorerHost::BeforeUninit();
    } else if (g_role == HostRole::ShellExperience) {
        ShellHosts::BeforeUninitShellExperience();
    } else if (g_role == HostRole::StartHost) {
        ShellHosts::BeforeUninitStartMenuHost();
    }
}

void Wh_ModUninit() {
    using namespace MacMaster;
    if (g_role == HostRole::Explorer) {
        ExplorerHost::Uninit();
        g_ipc.Close();
    } else if (g_role == HostRole::ShellExperience) {
        ShellHosts::UninitShellExperience();
        g_ipc.Close();
    } else if (g_role == HostRole::StartHost) {
        ShellHosts::UninitStartMenuHost();
        g_ipc.Close();
    } else if (g_role == HostRole::ToolUI) {
        if (Lifecycle::g_toolSingleMutex) {
            CloseHandle(Lifecycle::g_toolSingleMutex);
            Lifecycle::g_toolSingleMutex = nullptr;
        }
        g_ipc.Close();
        ExitProcess(0);
    }
}

void Wh_ModSettingsChanged() {
    using namespace MacMaster;
    // Always marshal live setting updates to UI/Shell threads via PostMessage (zero cross-thread state races).
    if (g_role == HostRole::ToolUI) {
        if (g_toolUiMainWnd && IsWindow(g_toolUiMainWnd)) {
            PostMessageW(g_toolUiMainWnd, g_ipc.msgReload, 0, 0);
        }
    } else if (g_role == HostRole::Explorer) {
        if (ExplorerHost::g_explorerIpcWnd && IsWindow(ExplorerHost::g_explorerIpcWnd)) {
            PostMessageW(ExplorerHost::g_explorerIpcWnd, g_ipc.msgReload, 0, 0);
        }
    } else if (g_role == HostRole::ShellExperience) {
        EnumWindows([](HWND w, LPARAM lp) -> BOOL {
            DWORD pid = 0;
            GetWindowThreadProcessId(w, &pid);
            if (pid == GetCurrentProcessId()) {
                PostMessageW(w, static_cast<UINT>(lp), 0, 0);
            }
            return TRUE;
        }, static_cast<LPARAM>(g_ipc.msgNotifSync));
    }
}

