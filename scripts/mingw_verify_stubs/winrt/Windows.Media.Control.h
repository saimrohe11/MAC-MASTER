#pragma once
#include <winrt/base.h>

namespace winrt::Windows::Devices::Radios {
enum class RadioKind { Other = 0, WiFi = 1, MobileBroadband = 2, Bluetooth = 3, FM = 4 };
enum class RadioState { Unknown = 0, On = 1, Off = 2, Disabled = 3 };
enum class RadioAccessStatus { Unspecified = 0, Allowed = 1, DeniedByUser = 2, DeniedBySystem = 3 };
struct Radio : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
    RadioKind Kind() const { return RadioKind::Other; }
    RadioState State() const { return RadioState::Off; }
    Windows::Foundation::IAsyncOperation<RadioAccessStatus> SetStateAsync(RadioState) const { return {}; }
    static Windows::Foundation::IAsyncOperation<RadioAccessStatus> RequestAccessAsync() { return {}; }
    static Windows::Foundation::IAsyncOperation<Windows::Foundation::Collections::IVectorView<Radio>> GetRadiosAsync() { return {}; }
};
}

namespace winrt::Windows::Storage::Streams {
struct IRandomAccessStreamWithContentType : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
    uint64_t Size() const { return 0; }
};
struct IRandomAccessStreamReference : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
    Windows::Foundation::IAsyncOperation<IRandomAccessStreamWithContentType> OpenReadAsync() const { return {}; }
};
struct DataReader {
    DataReader(const IRandomAccessStreamWithContentType&) {}
    Windows::Foundation::IAsyncOperation<uint32_t> LoadAsync(uint32_t) const { return {}; }
    template <typename T> void ReadBytes(std::vector<T>&) const {}
};
}

namespace winrt::Windows::Media::Control {
enum class GlobalSystemMediaTransportControlsSessionPlaybackStatus {
    Closed = 0, Opened = 1, Changing = 2, Stopped = 3, Playing = 4, Paused = 5
};
struct GlobalSystemMediaTransportControlsSessionMediaProperties : Windows::Foundation::IInspectable {
    hstring Title() const { return L""; }
    hstring Artist() const { return L""; }
    hstring AlbumTitle() const { return L""; }
    Storage::Streams::IRandomAccessStreamReference Thumbnail() const { return nullptr; }
};
struct GlobalSystemMediaTransportControlsSessionPlaybackInfo : Windows::Foundation::IInspectable {
    GlobalSystemMediaTransportControlsSessionPlaybackStatus PlaybackStatus() const {
        return GlobalSystemMediaTransportControlsSessionPlaybackStatus::Closed;
    }
};
struct GlobalSystemMediaTransportControlsSessionTimelineProperties : Windows::Foundation::IInspectable {
    Windows::Foundation::TimeSpan StartTime() const { return {}; }
    Windows::Foundation::TimeSpan EndTime() const { return {}; }
    Windows::Foundation::TimeSpan Position() const { return {}; }
    clock::time_point LastUpdatedTime() const { return {}; }
};
struct GlobalSystemMediaTransportControlsSession : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
    hstring SourceAppUserModelId() const { return L""; }
    Windows::Foundation::IAsyncOperation<GlobalSystemMediaTransportControlsSessionMediaProperties> TryGetMediaPropertiesAsync() const { return {}; }
    GlobalSystemMediaTransportControlsSessionPlaybackInfo GetPlaybackInfo() const { return {}; }
    GlobalSystemMediaTransportControlsSessionTimelineProperties GetTimelineProperties() const { return {}; }
    Windows::Foundation::IAsyncOperation<bool> TryTogglePlayPauseAsync() const { return {}; }
    Windows::Foundation::IAsyncOperation<bool> TrySkipNextAsync() const { return {}; }
    Windows::Foundation::IAsyncOperation<bool> TrySkipPreviousAsync() const { return {}; }
    bool operator==(const GlobalSystemMediaTransportControlsSession&) const { return false; }
};
struct GlobalSystemMediaTransportControlsSessionManager : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
    static Windows::Foundation::IAsyncOperation<GlobalSystemMediaTransportControlsSessionManager> RequestAsync() { return {}; }
    GlobalSystemMediaTransportControlsSession GetCurrentSession() const { return nullptr; }
    Windows::Foundation::Collections::IVectorView<GlobalSystemMediaTransportControlsSession> GetSessions() const { return {}; }
    template <typename H> event_token SessionsChanged(H&&) const { return {}; }
    template <typename H> event_token CurrentSessionChanged(H&&) const { return {}; }
    void SessionsChanged(event_token) const {}
    void CurrentSessionChanged(event_token) const {}
};
}
