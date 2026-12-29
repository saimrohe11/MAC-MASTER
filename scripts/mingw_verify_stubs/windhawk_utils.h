#pragma once
// Linux MinGW-w64 cross-compile verification shim matching Windhawk's windhawk_utils.h API.
// Not included in .wh.cpp deliverables; Windhawk uses its native windhawk_utils.h on Windows.

#include <windhawk_api.h>
#include <commctrl.h>
#include <initializer_list>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace WindhawkUtils {

class StringSetting {
public:
    StringSetting() = default;
    explicit StringSetting(PCWSTR value) : m_value(value) {}
    StringSetting(const StringSetting&) = delete;
    StringSetting& operator=(const StringSetting&) = delete;
    StringSetting(StringSetting&& other) noexcept
        : m_value(std::exchange(other.m_value, nullptr)) {}
    StringSetting& operator=(StringSetting&& other) noexcept {
        if (this != &other) {
            if (m_value) Wh_FreeStringSetting(m_value);
            m_value = std::exchange(other.m_value, nullptr);
        }
        return *this;
    }
    ~StringSetting() {
        if (m_value) Wh_FreeStringSetting(m_value);
    }

    template <typename... Args>
    static StringSetting make(PCWSTR valueName, Args&&... args) {
        return StringSetting(Wh_GetStringSetting(valueName, std::forward<Args>(args)...));
    }

    PCWSTR get() const { return m_value ? m_value : L""; }
    operator PCWSTR() const { return get(); }

private:
    PCWSTR m_value = nullptr;
};

template <typename T>
struct identity {
    using type = T;
};

template <typename Prototype>
inline BOOL SetFunctionHook(Prototype* targetFunction,
                            typename identity<Prototype*>::type hookFunction,
                            Prototype** originalFunction) {
    return Wh_SetFunctionHook((void*)targetFunction, (void*)hookFunction,
                              (void**)originalFunction);
}

template <typename Prototype>
inline BOOL Wh_SetFunctionHookT(Prototype* targetFunction,
                                typename identity<Prototype*>::type hookFunction,
                                Prototype** originalFunction) {
    return SetFunctionHook(targetFunction, hookFunction, originalFunction);
}

struct SYMBOL_HOOK {
    std::vector<std::wstring_view> symbols;
    void** pOriginalFunction = nullptr;
    void* hookFunction = nullptr;
    bool optional = false;

    SYMBOL_HOOK() = default;

    template <typename Prototype>
    SYMBOL_HOOK(std::initializer_list<std::wstring_view> syms,
                Prototype** originalFunction,
                typename identity<Prototype*>::type hookFn = nullptr,
                bool opt = false)
        : symbols(syms),
          pOriginalFunction((void**)originalFunction),
          hookFunction((void*)hookFn),
          optional(opt) {}
};

inline BOOL HookSymbols(HMODULE module,
                        const SYMBOL_HOOK* symbolHooks,
                        size_t symbolHooksCount,
                        const WH_HOOK_SYMBOLS_OPTIONS* options = nullptr) {
    (void)module;
    (void)symbolHooks;
    (void)symbolHooksCount;
    (void)options;
    return TRUE;
}

using WH_SUBCLASSPROC = LRESULT(CALLBACK*)(HWND hWnd,
                                         UINT uMsg,
                                         WPARAM wParam,
                                         LPARAM lParam,
                                         DWORD_PTR dwRefData);

inline BOOL SetWindowSubclassFromAnyThread(HWND hWnd,
                                           WH_SUBCLASSPROC pfnSubclass,
                                           DWORD_PTR dwRefData) {
    (void)dwRefData;
    return SetWindowSubclass(hWnd, reinterpret_cast<SUBCLASSPROC>(pfnSubclass), 0, dwRefData);
}

inline BOOL RemoveWindowSubclassFromAnyThread(HWND hWnd,
                                              WH_SUBCLASSPROC pfnSubclass) {
    return RemoveWindowSubclass(hWnd, reinterpret_cast<SUBCLASSPROC>(pfnSubclass), 0);
}

}  // namespace WindhawkUtils
