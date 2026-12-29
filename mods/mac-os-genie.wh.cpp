// ==WindhawkMod==
// @id              mac-os-genie
// @name            MAC-MASTER: macOS Genie Window Animations
// @description     Process-isolated macOS Genie minimize/restore and smooth launch/close window animations using Direct2D lamp-curve warping into MAC-MASTER Dock icon positions.
// @version         1.0.0
// @author          MAC-MASTER
// @github          https://github.com/saimrohe11/MAC-MASTER
// @include         *
// @exclude         dwm.exe
// @exclude         SearchHost.exe
// @exclude         StartMenuExperienceHost.exe
// @exclude         ShellExperienceHost.exe
// @exclude         TextInputHost.exe
// @exclude         LockApp.exe
// @exclude         LogonUI.exe
// @exclude         ApplicationFrameHost.exe
// @exclude         conhost.exe
// @exclude         OpenConsole.exe
// @exclude         WindowsTerminal.exe
// @exclude         wt.exe
// @exclude         cmd.exe
// @exclude         powershell.exe
// @exclude         pwsh.exe
// @exclude         windhawk.exe
// @exclude         csrss.exe
// @exclude         winlogon.exe
// @exclude         services.exe
// @exclude         lsass.exe
// @exclude         smss.exe
// @exclude         svchost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -luuid -luser32 -lgdi32 -ldwmapi -lshell32 -lshlwapi
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# MAC-MASTER: macOS Genie Window Animations

Isolated companion module for **MAC-MASTER** that animates window minimize and restore transitions with a hardware-accelerated Direct2D **Genie lamp curve** targeting each app's icon in the MAC-MASTER Dock (`WinMac.Dock.GenieLookup.v3`, with automatic Windows Taskbar fallback).

## Safety & Isolation Architecture
- Separated from `mac-os-unified.wh.cpp` (`explorer.exe` / `ToolUI` / `ShellExperienceHost`) so general desktop applications never pull WLAN, Bluetooth, Audio, or XAML UI dependencies.
- Excludes DWM, system hosts, consoles, and Windows Terminal, plus fullscreen games/videos dynamically.
- Loads `d2d1.dll` lazily only inside transient animation worker threads (zero extra RAM idle overhead in background apps).
- Guaranteed uncloak (`DWMWA_CLOAK = 0`) in `Wh_ModBeforeUninit()` so disabling or unloading never leaves hidden windows behind.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- effectStyle: genie
  $name: Minimize / Restore Animation Style
  $options:
  - genie: macOS Genie Lamp Curve
  - scale: macOS Scale Effect
- durationMs: 360
  $name: Animation Duration (ms)
- qualitySlices: 52
  $name: Genie Mesh Slices
- animateRestore: true
  $name: Animate Window Restore from Dock
- animateClose: true
  $name: Subtle Scale-Fade on Window Close
- skipFullscreen: true
  $name: Skip Fullscreen Games & Borderless Video Windows
- multiMonitorClamp: true
  $name: Clamp Genie Overlay to Virtual Desktop Monitors
- excludedProcesses: "obs64.exe;vlc.exe;mpv.exe;mstsc.exe;vmplayer.exe"
  $name: Additional Excluded Process Names (semicolon-separated)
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

#include <d2d1_1.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <uiautomation.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_set>
#include <vector>

// ============================================================================
// 1. SHARED DESIGN SYSTEM TOKENS (Synced from design/tokens.hpp)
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
// 2. COMPATIBILITY GUARDS & LAZY SYSTEM LOADERS
// ============================================================================

#ifndef DWMWA_CLOAK
#define DWMWA_CLOAK 13
#endif
#ifndef DWMWA_CLOAKED
#define DWMWA_CLOAKED 14
#endif
#ifndef DWMWA_TRANSITIONS_FORCEDISABLED
#define DWMWA_TRANSITIONS_FORCEDISABLED 3
#endif
#ifndef DWMWA_EXTENDED_FRAME_BOUNDS
#define DWMWA_EXTENDED_FRAME_BOUNDS 9
#endif
#ifndef PW_RENDERFULLCONTENT
#define PW_RENDERFULLCONTENT 0x00000002
#endif
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif

namespace MacMaster::Genie {

using namespace MacMaster::Tokens;

enum class EffectStyle {
    Genie = 0,
    Scale = 1,
};

struct GenieConfig {
    EffectStyle style = EffectStyle::Genie;
    int durationMs = 360;
    int slices = 52;
    bool animateRestore = true;
    bool animateClose = true;
    bool skipFullscreen = true;
    bool multiMonitorClamp = true;
    std::vector<std::wstring> extraExcluded;
};

inline SRWLOCK g_cfgLock = SRWLOCK_INIT;
inline GenieConfig g_cfg;
inline HMODULE g_hMod = nullptr;
inline std::atomic<bool> g_unloading{false};

inline std::mutex g_stateMtx;
inline std::unordered_set<HWND> g_activeAnimHwnds;
inline std::unordered_set<HWND> g_cloakedHwnds;
inline std::vector<HANDLE> g_workerThreads;

inline constexpr wchar_t kGenieWndClass[] = L"MacMaster_GenieCanvas_v1";
inline UINT g_msgGenieLookupV3 = 0;

// Lazy D2D1 loader so non-minimizing processes incur zero Direct2D DLL overhead.
using D2D1CreateFactory_t = HRESULT(WINAPI*)(D2D1_FACTORY_TYPE, REFIID, const D2D1_FACTORY_OPTIONS*, void**);
inline HMODULE g_d2dMod = nullptr;
inline D2D1CreateFactory_t g_pD2D1CreateFactory = nullptr;

inline bool EnsureD2dLoaded() {
    if (g_pD2D1CreateFactory) return true;
    g_d2dMod = LoadLibraryExW(L"d2d1.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_d2dMod) return false;
    g_pD2D1CreateFactory = reinterpret_cast<D2D1CreateFactory_t>(
        (void*)GetProcAddress(g_d2dMod, "D2D1CreateFactory"));
    return g_pD2D1CreateFactory != nullptr;
}

inline std::wstring ToLower(std::wstring s) {
    std::transform(s.begin(), s.end(), s.begin(), [](wchar_t c) { return static_cast<wchar_t>(::towlower(c)); });
    return s;
}

inline std::wstring GetCurrentExeLower() {
    wchar_t path[MAX_PATH]{};
    if (GetModuleFileNameW(nullptr, path, ARRAYSIZE(path)) == 0) return {};
    PCWSTR base = wcsrchr(path, L'\\');
    return ToLower(base ? (base + 1) : path);
}

inline void LoadConfig() {
    GenieConfig next;
    {
        auto sStyle = WindhawkUtils::StringSetting::make(L"effectStyle");
        if (wcscmp(sStyle.get(), L"scale") == 0) next.style = EffectStyle::Scale;
    }
    next.durationMs = std::clamp(Wh_GetIntSetting(L"durationMs", 360), 160, 800);
    next.slices = std::clamp(Wh_GetIntSetting(L"qualitySlices", 52), 20, 96);
    next.animateRestore = (Wh_GetIntSetting(L"animateRestore", 1) != 0);
    next.animateClose = (Wh_GetIntSetting(L"animateClose", 1) != 0);
    next.skipFullscreen = (Wh_GetIntSetting(L"skipFullscreen", 1) != 0);
    next.multiMonitorClamp = (Wh_GetIntSetting(L"multiMonitorClamp", 1) != 0);

    {
        auto excl = WindhawkUtils::StringSetting::make(L"excludedProcesses");
        std::wstring raw = excl.get();
        size_t pos = 0;
        while (pos < raw.size()) {
            size_t sep = raw.find_first_of(L";,", pos);
            std::wstring item = (sep == std::wstring::npos) ? raw.substr(pos) : raw.substr(pos, sep - pos);
            while (!item.empty() && iswspace(item.front())) item.erase(item.begin());
            while (!item.empty() && iswspace(item.back())) item.pop_back();
            if (!item.empty()) next.extraExcluded.push_back(ToLower(item));
            if (sep == std::wstring::npos) break;
            pos = sep + 1;
        }
    }

    AcquireSRWLockExclusive(&g_cfgLock);
    g_cfg = std::move(next);
    ReleaseSRWLockExclusive(&g_cfgLock);
}

inline GenieConfig GetConfigSnapshot() {
    AcquireSRWLockShared(&g_cfgLock);
    GenieConfig copy = g_cfg;
    ReleaseSRWLockShared(&g_cfgLock);
    return copy;
}

inline bool IsCurrentProcessExtraExcluded() {
    std::wstring exe = GetCurrentExeLower();
    if (exe.empty()) return false;
    auto cfg = GetConfigSnapshot();
    for (const auto& item : cfg.extraExcluded) {
        if (exe == item) return true;
    }
    return false;
}

inline void SetWindowCloaked(HWND hwnd, bool cloak) {
    if (!hwnd || !IsWindow(hwnd)) return;
    BOOL val = cloak ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &val, sizeof(val));
    std::lock_guard<std::mutex> lk(g_stateMtx);
    if (cloak) {
        g_cloakedHwnds.insert(hwnd);
    } else {
        g_cloakedHwnds.erase(hwnd);
    }
}

inline void SetTransitionsDisabled(HWND hwnd, bool disable) {
    if (!hwnd || !IsWindow(hwnd)) return;
    BOOL val = disable ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, DWMWA_TRANSITIONS_FORCEDISABLED, &val, sizeof(val));
}

inline constexpr wchar_t kBypassProp[] = L"MacMasterGenieBypass";

inline void UncloakAllOnUnload() {
    std::vector<HWND> toUncloak;
    {
        std::lock_guard<std::mutex> lk(g_stateMtx);
        toUncloak.assign(g_cloakedHwnds.begin(), g_cloakedHwnds.end());
        g_cloakedHwnds.clear();
    }
    for (HWND h : toUncloak) {
        if (IsWindow(h)) {
            BOOL off = FALSE;
            DwmSetWindowAttribute(h, DWMWA_CLOAK, &off, sizeof(off));
            DwmSetWindowAttribute(h, DWMWA_TRANSITIONS_FORCEDISABLED, &off, sizeof(off));
            RemovePropW(h, kBypassProp);
        }
    }
}

// ============================================================================
// 3. WINDOW ELIGIBILITY & TARGET DOCK ICON LOOKUP
// ============================================================================

inline bool IsWindowFullscreenOnMonitor(HWND hwnd, const RECT& wr) {
    HMONITOR mon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(mon, &mi)) return false;
    return wr.left <= mi.rcMonitor.left + 1 && wr.top <= mi.rcMonitor.top + 1 &&
           wr.right >= mi.rcMonitor.right - 1 && wr.bottom >= mi.rcMonitor.bottom - 1 &&
           !(GetWindowLongPtrW(hwnd, GWL_STYLE) & WS_CAPTION);
}

inline bool ShouldAnimateWindow(HWND hwnd, const GenieConfig& cfg, RECT* outRect = nullptr, bool allowAlreadyCloaked = false) {
    if (!hwnd || !IsWindow(hwnd) || g_unloading.load()) return false;
    if (GetPropW(hwnd, kBypassProp) != nullptr) return false;
    if (IsCurrentProcessExtraExcluded()) return false;

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((style & WS_CHILD) || !(style & WS_VISIBLE)) return false;
    if (exStyle & (WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE)) return false;
    if (GetAncestor(hwnd, GA_ROOT) != hwnd) return false;

    // Never animate MAC-MASTER's own overlays or system shell surfaces.
    wchar_t cls[96]{};
    if (GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) > 0) {
        if (wcsncmp(cls, L"MacMaster_", 10) == 0 ||
            wcscmp(cls, L"Shell_TrayWnd") == 0 ||
            wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0 ||
            wcscmp(cls, L"Progman") == 0 ||
            wcscmp(cls, L"WorkerW") == 0 ||
            wcscmp(cls, L"XamlExplorerHostIslandWindow") == 0) {
            return false;
        }
    }

    int cloaked = 0;
    DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked));
    if (cloaked && !allowAlreadyCloaked) return false;

    RECT wr{};
    if (FAILED(DwmGetWindowAttribute(hwnd, DWMWA_EXTENDED_FRAME_BOUNDS, &wr, sizeof(wr))) ||
        (wr.right - wr.left) <= 0) {
        if (!GetWindowRect(hwnd, &wr)) return false;
    }

    int w = wr.right - wr.left;
    int h = wr.bottom - wr.top;
    if (w < 120 || h < 80) return false;
    if (cfg.skipFullscreen && IsWindowFullscreenOnMonitor(hwnd, wr)) return false;

    if (outRect) *outRect = wr;
    return true;
}

inline HWND FindTaskbarForMonitor(HMONITOR mon) {
    struct Ctx {
        HMONITOR target;
        HWND match = nullptr;
        HWND primary = nullptr;
    } ctx{mon, nullptr, nullptr};

    EnumWindows([](HWND w, LPARAM lp) -> BOOL {
        auto* c = reinterpret_cast<Ctx*>(lp);
        wchar_t cls[48]{};
        if (GetClassNameW(w, cls, ARRAYSIZE(cls)) > 0) {
            if (wcscmp(cls, L"Shell_TrayWnd") == 0) {
                c->primary = w;
                if (MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST) == c->target) {
                    c->match = w;
                    return FALSE;
                }
            } else if (wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0) {
                if (MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST) == c->target) {
                    c->match = w;
                    return FALSE;
                }
            }
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&ctx));

    return ctx.match ? ctx.match : ctx.primary;
}

inline RECT QueryDockTargetRectForWindow(HWND targetHwnd) {
    HMONITOR mon = MonitorFromWindow(targetHwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(mon, &mi);

    RECT fallback{
        (mi.rcMonitor.left + mi.rcMonitor.right) / 2 - 24,
        mi.rcMonitor.bottom - 54,
        (mi.rcMonitor.left + mi.rcMonitor.right) / 2 + 24,
        mi.rcMonitor.bottom - 6,
    };

    HWND tb = FindTaskbarForMonitor(mon);
    if (!tb || !IsWindow(tb)) return fallback;

    if (g_msgGenieLookupV3 != 0) {
        DWORD_PTR res = 0;
        if (SendMessageTimeoutW(tb, g_msgGenieLookupV3, reinterpret_cast<WPARAM>(targetHwnd), 0,
                                SMTO_ABORTIFHUNG | SMTO_BLOCK, 45, &res) && res != 0) {
            int cx = static_cast<int>(static_cast<int16_t>(LOWORD(res)));
            int cy = static_cast<int>(static_cast<int16_t>(HIWORD(res)));
            if (cx != 0 || cy != 0) {
                return RECT{cx - 24, cy - 24, cx + 24, cy + 24};
            }
        }
    }

    if (HANDLE prop = GetPropW(tb, L"WinMac.Dock.GenieCenter.v2")) {
        ULONG_PTR packed = reinterpret_cast<ULONG_PTR>(prop);
        int cx = static_cast<int>(static_cast<int16_t>(LOWORD(packed)));
        int cy = static_cast<int>(static_cast<int16_t>(HIWORD(packed)));
        if (cx != 0 || cy != 0) {
            return RECT{cx - 24, cy - 24, cx + 24, cy + 24};
        }
    }

    RECT tbRc{};
    if (GetWindowRect(tb, &tbRc)) {
        int cx = (tbRc.left + tbRc.right) / 2;
        int cy = (tbRc.top + tbRc.bottom) / 2;
        return RECT{cx - 24, cy - 24, cx + 24, cy + 24};
    }
    return fallback;
}

inline RECT ComputeClampedCanvasBounds(const RECT& winRc, const RECT& dockRc, bool clampMonitors) {
    RECT u{};
    UnionRect(&u, &winRc, &dockRc);
    u.left -= 24;
    u.top -= 24;
    u.right += 24;
    u.bottom += 24;

    if (!clampMonitors) return u;

    RECT desktopUnion{};
    EnumDisplayMonitors(nullptr, nullptr, [](HMONITOR, HDC, LPRECT lprc, LPARAM lp) -> BOOL {
        auto* acc = reinterpret_cast<RECT*>(lp);
        if (acc->right <= acc->left) *acc = *lprc;
        else UnionRect(acc, acc, lprc);
        return TRUE;
    }, reinterpret_cast<LPARAM>(&desktopUnion));

    RECT clamped{};
    if (IntersectRect(&clamped, &u, &desktopUnion)) return clamped;
    return u;
}

// ============================================================================
// 4. DIRECT2D GENIE LAMP-CURVE RENDERER & WORKER THREAD
// ============================================================================

inline bool CaptureWindowBitmap32(HWND hwnd, const RECT& extRc, int extW, int extH, std::vector<uint32_t>& outPixels) {
    if (!hwnd || extW <= 0 || extH <= 0) return false;
    RECT rawRc{};
    if (!GetWindowRect(hwnd, &rawRc)) rawRc = extRc;
    int rawW = std::max(extW, static_cast<int>(rawRc.right - rawRc.left));
    int rawH = std::max(extH, static_cast<int>(rawRc.bottom - rawRc.top));

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = rawW;
    bmi.bmiHeader.biHeight = -rawH;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC scr = GetDC(nullptr);
    HBITMAP dib = CreateDIBSection(scr, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, scr);
    if (!dib || !bits) return false;

    HDC mem = CreateCompatibleDC(nullptr);
    HGDIOBJ old = SelectObject(mem, dib);
    memset(bits, 0, static_cast<size_t>(rawW) * rawH * 4);

    if (!PrintWindow(hwnd, mem, PW_RENDERFULLCONTENT)) {
        PrintWindow(hwnd, mem, 0);
    }
    GdiFlush();

    int offX = std::max<int>(0, extRc.left - rawRc.left);
    int offY = std::max<int>(0, extRc.top - rawRc.top);
    if (offX >= rawW) offX = 0;
    if (offY >= rawH) offY = 0;

    outPixels.assign(static_cast<size_t>(extW) * extH, 0);
    const auto* px = static_cast<const uint32_t*>(bits);
    bool hasAlpha = false;
    int copyW = std::min(extW, rawW - offX);
    int copyH = std::min(extH, rawH - offY);
    for (int y = 0; y < copyH; y++) {
        const uint32_t* srcRow = px + static_cast<size_t>(offY + y) * rawW + offX;
        uint32_t* dstRow = outPixels.data() + static_cast<size_t>(y) * extW;
        for (int x = 0; x < copyW; x++) {
            uint32_t v = srcRow[x];
            if ((v >> 24) != 0) hasAlpha = true;
            dstRow[x] = v;
        }
    }
    if (!hasAlpha) {
        for (uint32_t& v : outPixels) v |= 0xFF000000u;
    }

    SelectObject(mem, old);
    DeleteDC(mem);
    DeleteObject(dib);
    return !outPixels.empty();
}

struct GenieJob {
    enum Mode { Minimize, Restore, Close } mode = Minimize;
    HWND targetHwnd = nullptr;
    RECT winRect{};
    RECT dockRect{};
    RECT canvasRect{};
    int srcW = 0;
    int srcH = 0;
    std::vector<uint32_t> srcPixels;
    GenieConfig cfg;
};

// Evaluates macOS Genie S-curve horizontal pinch + vertical slide for progress p in [0..1].
inline void EvaluateGenieStripEdges(float normY, float p,
                                    float winLeft, float winRight, float winTop, float winBot,
                                    float dockLeft, float dockRight, float dockTop, float dockBot,
                                    float& outLeft, float& outRight, float& outY0, float& outY1) {
    // Phase 1 (p 0..0.42): funnel bottom pulls toward dock width via S-curve while top holds near origin.
    // Phase 2 (p 0.30..1.0): entire vertical curtain slides smoothly down into the dock icon.
    float funnelT = std::clamp(p / 0.45f, 0.0f, 1.0f);
    float slideT = std::clamp((p - 0.25f) / 0.75f, 0.0f, 1.0f);

    float funnelEase = EaseAppleDecel(funnelT);
    float slideEase = EaseAppleSnappy(slideT);

    float topY = winTop + (dockBot - winTop) * slideEase;
    float botY = winBot + (dockTop + (dockBot - dockTop) * 0.85f - winBot) * std::min(1.0f, EaseAppleDecel(p));
    if (botY <= topY + 2.0f) botY = topY + 2.0f;

    outY0 = topY;
    outY1 = botY;

    // Cosine bell curve along normY in [0..1] creates authentic macOS genie funnel
    float yCurve = 0.5f - 0.5f * std::cos(std::clamp(normY, 0.0f, 1.0f) * 3.14159265f);
    float edgeT = std::clamp(funnelEase * yCurve + slideEase * (1.0f - yCurve), 0.0f, 1.0f);
    outLeft = winLeft + (dockLeft - winLeft) * edgeT;
    outRight = winRight + (dockRight - winRight) * edgeT;
    if (outRight < outLeft + 1.0f) outRight = outLeft + 1.0f;
}

inline DWORD WINAPI GenieAnimationWorkerProc(LPVOID param) {
    std::unique_ptr<GenieJob> job(static_cast<GenieJob*>(param));
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    auto cleanupTracking = [&]() {
        std::lock_guard<std::mutex> lk(g_stateMtx);
        g_activeAnimHwnds.erase(job->targetHwnd);
    };

    if (!EnsureD2dLoaded() || g_unloading.load()) {
        SetWindowCloaked(job->targetHwnd, false);
        cleanupTracking();
        CoUninitialize();
        return 0;
    }

    int canvasW = std::max(16, static_cast<int>(job->canvasRect.right - job->canvasRect.left));
    int canvasH = std::max(16, static_cast<int>(job->canvasRect.bottom - job->canvasRect.top));

    HWND overlay = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_NOACTIVATE,
        kGenieWndClass, L"MAC-MASTER Genie", WS_POPUP,
        job->canvasRect.left, job->canvasRect.top, canvasW, canvasH,
        nullptr, nullptr, g_hMod, nullptr);
    if (!overlay) {
        SetWindowCloaked(job->targetHwnd, false);
        cleanupTracking();
        CoUninitialize();
        return 0;
    }

    ID2D1Factory* d2d = nullptr;
    ID2D1DCRenderTarget* rt = nullptr;
    ID2D1Bitmap* bmp = nullptr;
    D2D1_FACTORY_OPTIONS opts{};
    if (FAILED(g_pD2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), &opts, reinterpret_cast<void**>(&d2d))) || !d2d) {
        DestroyWindow(overlay);
        SetWindowCloaked(job->targetHwnd, false);
        cleanupTracking();
        CoUninitialize();
        return 0;
    }

    D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
        96.0f, 96.0f);
    if (FAILED(d2d->CreateDCRenderTarget(&props, &rt)) || !rt) {
        d2d->Release();
        DestroyWindow(overlay);
        SetWindowCloaked(job->targetHwnd, false);
        cleanupTracking();
        CoUninitialize();
        return 0;
    }

    D2D1_BITMAP_PROPERTIES bp = D2D1::BitmapProperties(
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
    if (FAILED(rt->CreateBitmap(D2D1::SizeU(job->srcW, job->srcH), job->srcPixels.data(), job->srcW * 4, bp, &bmp)) || !bmp) {
        rt->Release();
        d2d->Release();
        DestroyWindow(overlay);
        SetWindowCloaked(job->targetHwnd, false);
        cleanupTracking();
        CoUninitialize();
        return 0;
    }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = canvasW;
    bmi.bmiHeader.biHeight = -canvasH;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* frameBits = nullptr;
    HDC scrDc = GetDC(nullptr);
    HBITMAP frameDib = CreateDIBSection(scrDc, &bmi, DIB_RGB_COLORS, &frameBits, nullptr, 0);
    HDC frameDc = CreateCompatibleDC(scrDc);
    ReleaseDC(nullptr, scrDc);
    HGDIOBJ oldObj = frameDib ? SelectObject(frameDc, frameDib) : nullptr;

    ShowWindow(overlay, SW_SHOWNA);

    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (!timer) timer = CreateWaitableTimerW(nullptr, FALSE, nullptr);

    float wl = static_cast<float>(job->winRect.left - job->canvasRect.left);
    float wr = static_cast<float>(job->winRect.right - job->canvasRect.left);
    float wt = static_cast<float>(job->winRect.top - job->canvasRect.top);
    float wb = static_cast<float>(job->winRect.bottom - job->canvasRect.top);

    float dl = static_cast<float>(job->dockRect.left - job->canvasRect.left);
    float dr = static_cast<float>(job->dockRect.right - job->canvasRect.left);
    float dt = static_cast<float>(job->dockRect.top - job->canvasRect.top);
    float db = static_cast<float>(job->dockRect.bottom - job->canvasRect.top);

    LARGE_INTEGER qpcFreq{}, qpcStart{}, qpcNow{};
    QueryPerformanceFrequency(&qpcFreq);
    QueryPerformanceCounter(&qpcStart);

    double durMs = (job->mode == GenieJob::Close) ? std::min(220, job->cfg.durationMs) : job->cfg.durationMs;
    const RECT fullCanvasRc{0, 0, canvasW, canvasH};

    while (!g_unloading.load() && frameDib && frameDc) {
        QueryPerformanceCounter(&qpcNow);
        double elapsedMs = static_cast<double>(qpcNow.QuadPart - qpcStart.QuadPart) * 1000.0 /
                           static_cast<double>(qpcFreq.QuadPart);
        float t = std::clamp(static_cast<float>(elapsedMs / durMs), 0.0f, 1.0f);
        float p = (job->mode == GenieJob::Restore) ? (1.0f - t) : t;

        if (SUCCEEDED(rt->BindDC(frameDc, &fullCanvasRc))) {
            rt->BeginDraw();
            rt->Clear(D2D1::ColorF(0, 0, 0, 0));

            if (job->mode == GenieJob::Close) {
                float e = EaseAppleDecel(t);
                float sc = 1.0f - 0.14f * e;
                float cx = (wl + wr) * 0.5f;
                float cy = (wt + wb) * 0.5f;
                float hw = (wr - wl) * 0.5f * sc;
                float hh = (wb - wt) * 0.5f * sc;
                rt->DrawBitmap(bmp, D2D1::RectF(cx - hw, cy - hh, cx + hw, cy + hh), 1.0f - e,
                               D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            } else if (job->cfg.style == EffectStyle::Scale) {
                float e = EaseAppleDecel(p);
                float curL = wl + (dl - wl) * e;
                float curR = wr + (dr - wr) * e;
                float curT = wt + (dt - wt) * e;
                float curB = wb + (db - wb) * e;
                rt->DrawBitmap(bmp, D2D1::RectF(curL, curT, curR, curB), 1.0f - 0.35f * e,
                               D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            } else {
                int slices = job->cfg.slices;
                for (int sIdx = 0; sIdx < slices; sIdx++) {
                    float ny0 = static_cast<float>(sIdx) / slices;
                    float ny1 = static_cast<float>(sIdx + 1) / slices;
                    float l0, r0, yTop0, yBot0;
                    EvaluateGenieStripEdges(ny0, p, wl, wr, wt, wb, dl, dr, dt, db, l0, r0, yTop0, yBot0);
                    float totalH = yBot0 - yTop0;
                    float dstY0 = yTop0 + ny0 * totalH;
                    float dstY1 = yTop0 + ny1 * totalH + 0.75f;  // subpixel overlap eliminates seam lines
                    D2D1_RECT_F srcR = D2D1::RectF(0.0f, ny0 * job->srcH, static_cast<float>(job->srcW), ny1 * job->srcH);
                    D2D1_RECT_F dstR = D2D1::RectF(l0, dstY0, r0, dstY1);
                    rt->DrawBitmap(bmp, dstR, 1.0f - 0.12f * p, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, srcR);
                }
            }
            rt->EndDraw();
        }

        POINT dstPt{job->canvasRect.left, job->canvasRect.top};
        SIZE sz{canvasW, canvasH};
        POINT srcPt{0, 0};
        BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(overlay, nullptr, &dstPt, &sz, frameDc, &srcPt, 0, &bf, ULW_ALPHA);

        if (t >= 1.0f) break;

        if (timer) {
            LARGE_INTEGER due{};
            due.QuadPart = -80000LL;  // ~8ms high-resolution step -> smooth 120Hz capable frame pacing
            SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE);
            WaitForSingleObject(timer, 20);
        } else {
            Sleep(8);
        }
    }

    if (timer) CloseHandle(timer);
    if (oldObj) SelectObject(frameDc, oldObj);
    if (frameDib) DeleteObject(frameDib);
    if (frameDc) DeleteDC(frameDc);

    bmp->Release();
    rt->Release();
    d2d->Release();
    DestroyWindow(overlay);

    // Always restore DWM cloak and transition animations cleanly on target window!
    SetWindowCloaked(job->targetHwnd, false);
    SetTransitionsDisabled(job->targetHwnd, false);
    cleanupTracking();
    CoUninitialize();
    return 0;
}

inline bool LaunchGenieAnimation(HWND hwnd, GenieJob::Mode mode, bool alreadyCloaked = false) {
    if (!hwnd || g_unloading.load()) return false;
    auto cfg = GetConfigSnapshot();
    if (mode == GenieJob::Restore && !cfg.animateRestore) return false;
    if (mode == GenieJob::Close && !cfg.animateClose) return false;

    RECT wr{};
    if (!ShouldAnimateWindow(hwnd, cfg, &wr, alreadyCloaked)) return false;

    {
        std::lock_guard<std::mutex> lk(g_stateMtx);
        if (!g_activeAnimHwnds.insert(hwnd).second) return false;
    }

    auto job = std::make_unique<GenieJob>();
    job->mode = mode;
    job->targetHwnd = hwnd;
    job->winRect = wr;
    job->dockRect = QueryDockTargetRectForWindow(hwnd);
    job->canvasRect = ComputeClampedCanvasBounds(job->winRect, job->dockRect, cfg.multiMonitorClamp);
    job->srcW = static_cast<int>(wr.right - wr.left);
    job->srcH = static_cast<int>(wr.bottom - wr.top);
    job->cfg = cfg;

    if (!CaptureWindowBitmap32(hwnd, job->winRect, job->srcW, job->srcH, job->srcPixels)) {
        std::lock_guard<std::mutex> lk(g_stateMtx);
        g_activeAnimHwnds.erase(hwnd);
        return false;
    }

    SetTransitionsDisabled(hwnd, true);
    SetWindowCloaked(hwnd, true);

    HANDLE th = CreateThread(nullptr, 0, GenieAnimationWorkerProc, job.get(), 0, nullptr);
    if (th) {
        job.release();
        std::lock_guard<std::mutex> lk(g_stateMtx);
        // Prune completed thread handles cleanly
        for (size_t i = 0; i < g_workerThreads.size();) {
            if (WaitForSingleObject(g_workerThreads[i], 0) == WAIT_OBJECT_0) {
                CloseHandle(g_workerThreads[i]);
                g_workerThreads.erase(g_workerThreads.begin() + static_cast<ptrdiff_t>(i));
            } else {
                i++;
            }
        }
        g_workerThreads.push_back(th);
        return true;
    } else {
        SetWindowCloaked(hwnd, false);
        SetTransitionsDisabled(hwnd, false);
        std::lock_guard<std::mutex> lk(g_stateMtx);
        g_activeAnimHwnds.erase(hwnd);
        return false;
    }
}

// ============================================================================
// 5. MINIMAL WINDOW LIFECYCLE HOOKS
// ============================================================================

using DefWindowProcW_t = decltype(&DefWindowProcW);
using ShowWindow_t = decltype(&ShowWindow);
using ShowWindowAsync_t = decltype(&ShowWindowAsync);
using SetWindowPlacement_t = decltype(&SetWindowPlacement);
using SetWindowPos_t = decltype(&SetWindowPos);
using CloseWindow_t = decltype(&CloseWindow);

inline DefWindowProcW_t DefWindowProcW_Original = nullptr;
inline ShowWindow_t ShowWindow_Original = nullptr;
inline ShowWindowAsync_t ShowWindowAsync_Original = nullptr;
inline SetWindowPlacement_t SetWindowPlacement_Original = nullptr;
inline SetWindowPos_t SetWindowPos_Original = nullptr;
inline CloseWindow_t CloseWindow_Original = nullptr;

inline thread_local bool t_inHook = false;

inline LRESULT CALLBACK DefWindowProcW_Hook(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
    if (!g_unloading.load() && !t_inHook && hWnd && GetPropW(hWnd, kBypassProp) == nullptr) {
        if (Msg == WM_SYSCOMMAND) {
            UINT cmd = static_cast<UINT>(wParam & 0xFFF0);
            if (cmd == SC_MINIMIZE) {
                t_inHook = true;
                LaunchGenieAnimation(hWnd, GenieJob::Minimize);
                t_inHook = false;
            } else if (cmd == SC_RESTORE && IsIconic(hWnd)) {
                bool anim = GetConfigSnapshot().animateRestore;
                if (anim) {
                    SetTransitionsDisabled(hWnd, true);
                    SetWindowCloaked(hWnd, true);
                }
                LRESULT r = DefWindowProcW_Original ? DefWindowProcW_Original(hWnd, Msg, wParam, lParam) : 0;
                if (anim) {
                    t_inHook = true;
                    bool started = LaunchGenieAnimation(hWnd, GenieJob::Restore, true);
                    t_inHook = false;
                    if (!started) {
                        SetWindowCloaked(hWnd, false);
                        SetTransitionsDisabled(hWnd, false);
                    }
                }
                return r;
            }
        }
    }
    return DefWindowProcW_Original ? DefWindowProcW_Original(hWnd, Msg, wParam, lParam) : 0;
}

inline BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if (!g_unloading.load() && !t_inHook && hWnd && GetPropW(hWnd, kBypassProp) == nullptr) {
        bool wasIconic = IsIconic(hWnd) != FALSE;
        if (nCmdShow == SW_MINIMIZE || nCmdShow == SW_FORCEMINIMIZE || nCmdShow == SW_SHOWMINIMIZED) {
            if (!wasIconic) {
                t_inHook = true;
                LaunchGenieAnimation(hWnd, GenieJob::Minimize);
                t_inHook = false;
            }
        } else if ((nCmdShow == SW_RESTORE || nCmdShow == SW_SHOWNORMAL || nCmdShow == SW_SHOWDEFAULT) && wasIconic) {
            bool anim = GetConfigSnapshot().animateRestore;
            if (anim) {
                SetTransitionsDisabled(hWnd, true);
                SetWindowCloaked(hWnd, true);
            }
            BOOL ok = ShowWindow_Original ? ShowWindow_Original(hWnd, nCmdShow) : FALSE;
            if (anim) {
                t_inHook = true;
                bool started = LaunchGenieAnimation(hWnd, GenieJob::Restore, true);
                t_inHook = false;
                if (!started) {
                    SetWindowCloaked(hWnd, false);
                    SetTransitionsDisabled(hWnd, false);
                }
            }
            return ok;
        }
    }
    return ShowWindow_Original ? ShowWindow_Original(hWnd, nCmdShow) : FALSE;
}

inline BOOL WINAPI ShowWindowAsync_Hook(HWND hWnd, int nCmdShow) {
    if (!g_unloading.load() && !t_inHook && hWnd && GetPropW(hWnd, kBypassProp) == nullptr &&
        (nCmdShow == SW_MINIMIZE || nCmdShow == SW_SHOWMINIMIZED) && !IsIconic(hWnd)) {
        t_inHook = true;
        LaunchGenieAnimation(hWnd, GenieJob::Minimize);
        t_inHook = false;
    }
    return ShowWindowAsync_Original ? ShowWindowAsync_Original(hWnd, nCmdShow) : FALSE;
}

inline BOOL WINAPI SetWindowPlacement_Hook(HWND hWnd, const WINDOWPLACEMENT* lpwndpl) {
    if (!g_unloading.load() && !t_inHook && hWnd && lpwndpl && GetPropW(hWnd, kBypassProp) == nullptr) {
        bool wasIconic = IsIconic(hWnd) != FALSE;
        if (!wasIconic && (lpwndpl->showCmd == SW_SHOWMINIMIZED || lpwndpl->showCmd == SW_MINIMIZE)) {
            t_inHook = true;
            LaunchGenieAnimation(hWnd, GenieJob::Minimize);
            t_inHook = false;
        }
    }
    return SetWindowPlacement_Original ? SetWindowPlacement_Original(hWnd, lpwndpl) : FALSE;
}

inline BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if (!g_unloading.load() && !t_inHook && hWnd && GetPropW(hWnd, kBypassProp) == nullptr) {
        if ((uFlags & SWP_SHOWWINDOW) && IsIconic(hWnd) && GetConfigSnapshot().animateRestore) {
            SetTransitionsDisabled(hWnd, true);
            SetWindowCloaked(hWnd, true);
            BOOL ok = SetWindowPos_Original ? SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags) : FALSE;
            t_inHook = true;
            bool started = (!IsIconic(hWnd)) && LaunchGenieAnimation(hWnd, GenieJob::Restore, true);
            t_inHook = false;
            if (!started) {
                SetWindowCloaked(hWnd, false);
                SetTransitionsDisabled(hWnd, false);
            }
            return ok;
        }
    }
    return SetWindowPos_Original ? SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags) : FALSE;
}

inline BOOL WINAPI CloseWindow_Hook(HWND hWnd) {
    if (!g_unloading.load() && !t_inHook && hWnd && !IsIconic(hWnd) && GetPropW(hWnd, kBypassProp) == nullptr) {
        t_inHook = true;
        LaunchGenieAnimation(hWnd, GenieJob::Minimize);
        t_inHook = false;
    }
    return CloseWindow_Original ? CloseWindow_Original(hWnd) : FALSE;
}

}  // namespace MacMaster::Genie

BOOL Wh_ModInit() {
    using namespace MacMaster::Genie;

    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<PCWSTR>(&Wh_ModInit), &g_hMod);
    g_unloading.store(false);
    LoadConfig();
    if (IsCurrentProcessExtraExcluded()) return FALSE;

    g_msgGenieLookupV3 = RegisterWindowMessageW(L"WinMac.Dock.GenieLookup.v3");

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = g_hMod;
    wc.lpszClassName = kGenieWndClass;
    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        return FALSE;
    }

    if (HMODULE u32 = GetModuleHandleW(L"user32.dll")) {
        auto hookU32 = [&](const char* name, auto hookFn, auto* origPtr) {
            if (void* target = (void*)GetProcAddress(u32, name)) {
                Wh_SetFunctionHook(target, (void*)hookFn, reinterpret_cast<void**>(origPtr));
            }
        };
        hookU32("DefWindowProcW", DefWindowProcW_Hook, &DefWindowProcW_Original);
        hookU32("ShowWindow", ShowWindow_Hook, &ShowWindow_Original);
        hookU32("ShowWindowAsync", ShowWindowAsync_Hook, &ShowWindowAsync_Original);
        hookU32("SetWindowPlacement", SetWindowPlacement_Hook, &SetWindowPlacement_Original);
        hookU32("SetWindowPos", SetWindowPos_Hook, &SetWindowPos_Original);
        hookU32("CloseWindow", CloseWindow_Hook, &CloseWindow_Original);
    }

    return TRUE;
}

void Wh_ModBeforeUninit() {
    using namespace MacMaster::Genie;
    g_unloading.store(true);

    std::vector<HANDLE> threads;
    {
        std::lock_guard<std::mutex> lk(g_stateMtx);
        threads = std::move(g_workerThreads);
        g_workerThreads.clear();
    }
    for (HANDLE th : threads) {
        WaitForSingleObject(th, 1500);
        CloseHandle(th);
    }
    UncloakAllOnUnload();
}

void Wh_ModUninit() {
    using namespace MacMaster::Genie;
    UncloakAllOnUnload();
    UnregisterClassW(kGenieWndClass, g_hMod);
    if (g_d2dMod) {
        FreeLibrary(g_d2dMod);
        g_d2dMod = nullptr;
        g_pD2D1CreateFactory = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    MacMaster::Genie::LoadConfig();
}
