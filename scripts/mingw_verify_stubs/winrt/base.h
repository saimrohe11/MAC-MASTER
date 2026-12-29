#pragma once
// Minimal C++/WinRT verification shim for Linux MinGW-w64 cross-compile syntax/type checks.
// Windhawk uses the full official Windows C++/WinRT headers when compiling on Windows.

#include <windows.h>
#include <roapi.h>
#include <chrono>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace winrt {

enum class apartment_type { multi_threaded = 0, single_threaded = 1 };
inline void init_apartment(apartment_type = apartment_type::multi_threaded) {}
inline void uninit_apartment() {}
inline void clear_factory_cache() {}

struct hresult {
    int32_t value = 0;
    operator int32_t() const { return value; }
};
struct hresult_error {
    hresult code() const { return {}; }
    std::wstring message() const { return {}; }
};
struct hresult_canceled : hresult_error {};
inline hresult to_hresult() noexcept { return {}; }

struct guid {
    uint32_t Data1;
    uint16_t Data2;
    uint16_t Data3;
    uint8_t Data4[8];
};

template <typename T>
inline guid guid_of() { return {}; }

struct hstring {
    std::wstring s;
    hstring() = default;
    hstring(const wchar_t* p) : s(p ? p : L"") {}
    hstring(const std::wstring& w) : s(w) {}
    hstring(std::wstring_view w) : s(w) {}
    const wchar_t* c_str() const { return s.c_str(); }
    bool empty() const { return s.empty(); }
    operator std::wstring_view() const { return s; }
    operator std::wstring() const { return s; }
    bool operator==(const wchar_t* o) const { return s == (o ? o : L""); }
    bool operator!=(const wchar_t* o) const { return !(*this == o); }
    bool operator==(const hstring& o) const { return s == o.s; }
    bool operator!=(const hstring& o) const { return s != o.s; }
};

template <typename T>
inline hstring name_of() { return L""; }

struct event_token {
    int64_t value = 0;
    explicit operator bool() const { return value != 0; }
};

struct take_ownership_from_abi_t {};
inline constexpr take_ownership_from_abi_t take_ownership_from_abi{};

template <typename T>
inline void* get_abi(const T&) { return nullptr; }
template <typename T>
inline void** put_abi(T&) { static void* dummy = nullptr; return &dummy; }
template <typename T>
inline void copy_from_abi(T&, void*) {}

struct clock {
    using time_point = std::chrono::system_clock::time_point;
    static time_point now() { return std::chrono::system_clock::now(); }
};

struct auto_revoke_t {};
inline constexpr auto_revoke_t auto_revoke{};

template <typename T>
struct weak_ref {
    weak_ref() = default;
    weak_ref(std::nullptr_t) {}
    T get() const { return T{nullptr}; }
};

template <typename T>
inline weak_ref<T> make_weak(const T&) { return {}; }

namespace Windows::Foundation {
enum class AsyncStatus { Started = 0, Completed = 1, Canceled = 2, Error = 3 };
struct Size { float Width = 0, Height = 0; };
struct Point { float X = 0, Y = 0; };
struct Rect {
    float X = 0, Y = 0, Width = 0, Height = 0;
    bool operator==(const Rect& o) const {
        return X == o.X && Y == o.Y && Width == o.Width && Height == o.Height;
    }
};
using TimeSpan = std::chrono::nanoseconds;

struct IInspectable {
    IInspectable() = default;
    IInspectable(std::nullptr_t) {}
    explicit operator bool() const { return false; }
    template <typename T> T try_as() const { return T{nullptr}; }
    bool operator==(const IInspectable&) const { return true; }
    bool operator!=(const IInspectable&) const { return false; }
};
struct IActivationFactory : IInspectable {
    using IInspectable::IInspectable;
};

template <typename T>
struct IAsyncOperation : IInspectable {
    AsyncStatus Status() const { return AsyncStatus::Completed; }
    void Cancel() const {}
    AsyncStatus wait_for(std::chrono::milliseconds) const { return AsyncStatus::Completed; }
    T GetResults() const { return T{}; }
};
template <typename T>
struct IReference : IInspectable {
    T Value() const { return T{}; }
};
}  // namespace Windows::Foundation

template <typename T>
inline hstring get_class_name(const T&) { return L""; }

namespace Windows::Foundation::Numerics {
struct float2 { float x = 0, y = 0; };
struct float3 { float x = 0, y = 0, z = 0; };
}

namespace Windows::Foundation::Collections {
template <typename T>
struct IVector : Windows::Foundation::IInspectable {
    uint32_t Size() const { return 0; }
    T GetAt(uint32_t) const { return T{}; }
    void Append(const T&) const {}
    void InsertAt(uint32_t, const T&) const {}
    void RemoveAt(uint32_t) const {}
    bool IndexOf(const T&, uint32_t& idx) const { idx = 0; return false; }
    void Clear() const {}
    struct Iter {
        const IVector* v;
        uint32_t i;
        T operator*() const { return T{}; }
        Iter& operator++() { ++i; return *this; }
        bool operator!=(const Iter& o) const { return i != o.i; }
    };
    Iter begin() const { return {this, 0}; }
    Iter end() const { return {this, 0}; }
};
template <typename T>
using IVectorView = IVector<T>;
}  // namespace Windows::Foundation::Collections

}  // namespace winrt
