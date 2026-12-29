#pragma once

// ============================================================================
// MAC-MASTER Shared Design System & Liquid Glass Tokens
// Canonical source-of-truth header synced into single-file .wh.cpp deliverables.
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
