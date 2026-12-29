#pragma once
#include <winrt/base.h>

namespace winrt::Windows::UI {
struct Color { uint8_t A = 255, R = 0, G = 0, B = 0; };
}

namespace winrt::Windows::UI::Composition {
struct Visual : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
    void Offset(Windows::Foundation::Numerics::float3) const {}
    void Scale(Windows::Foundation::Numerics::float3) const {}
    void CenterPoint(Windows::Foundation::Numerics::float3) const {}
    Windows::Foundation::Numerics::float2 Size() const { return {}; }
};
struct ContainerVisual : Visual { using Visual::Visual; };
}

namespace winrt::Windows::UI::Input {
struct ManipulationDelta {
    Windows::Foundation::Point Translation{};
    float Scale = 1.0f;
};
}

namespace winrt::Windows::UI::Xaml {
enum class Visibility { Visible = 0, Collapsed = 1 };
enum class HorizontalAlignment { Left = 0, Center = 1, Right = 2, Stretch = 3 };
enum class VerticalAlignment { Top = 0, Center = 1, Bottom = 2, Stretch = 3 };
enum class FlowDirection { LeftToRight = 0, RightToLeft = 1 };
enum class ElementTheme { Default = 0, Light = 1, Dark = 2 };
enum class GridUnitType { Auto = 0, Pixel = 1, Star = 2 };
struct Thickness {
    double Left = 0, Top = 0, Right = 0, Bottom = 0;
    bool operator==(const Thickness&) const = default;
};
struct CornerRadius {
    double TopLeft = 0, TopRight = 0, BottomRight = 0, BottomLeft = 0;
    CornerRadius() = default;
    CornerRadius(double u) : TopLeft(u), TopRight(u), BottomRight(u), BottomLeft(u) {}
    CornerRadius(double tl, double tr, double br, double bl)
        : TopLeft(tl), TopRight(tr), BottomRight(br), BottomLeft(bl) {}
    bool operator==(const CornerRadius&) const = default;
};
struct GridLength {
    double Value = 1.0;
    GridUnitType GridUnitType = GridUnitType::Auto;
    bool operator==(const GridLength&) const = default;
};
struct DependencyProperty : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
    static DependencyProperty UnsetValue() { return nullptr; }
};
struct DependencyObject : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
    Windows::Foundation::IInspectable ReadLocalValue(const DependencyProperty&) const { return nullptr; }
    void SetValue(const DependencyProperty&, const Windows::Foundation::IInspectable&) const {}
    void ClearValue(const DependencyProperty&) const {}
    template <typename F> int64_t RegisterPropertyChangedCallback(const DependencyProperty&, F&&) const { return 1; }
    void UnregisterPropertyChangedCallback(const DependencyProperty&, int64_t) const {}
};
struct RoutedEvent {};
struct RoutedEventArgs : Windows::Foundation::IInspectable { using IInspectable::IInspectable; };
struct SizeChangedEventArgs : RoutedEventArgs { using RoutedEventArgs::RoutedEventArgs; };
struct UIElement;
namespace Media { struct Brush; struct Geometry; struct Transform; }
struct XamlRoot : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
    Windows::Foundation::IInspectable Content() const { return nullptr; }
};
struct UIElement : DependencyObject {
    using DependencyObject::DependencyObject;
    double Opacity() const { return 1.0; }
    void Opacity(double) const {}
    static DependencyProperty OpacityProperty() { return nullptr; }
    bool IsHitTestVisible() const { return true; }
    void IsHitTestVisible(bool) const {}
    static DependencyProperty IsHitTestVisibleProperty() { return nullptr; }
    Xaml::XamlRoot XamlRoot() const { return nullptr; }
    Xaml::Visibility Visibility() const { return Xaml::Visibility::Visible; }
    void Visibility(Xaml::Visibility) const {}
    static DependencyProperty VisibilityProperty() { return nullptr; }
    static DependencyProperty ClipProperty() { return nullptr; }
    void Clip(const Media::Geometry&) const {}
    Media::Transform RenderTransform() const;
    void RenderTransform(const Media::Transform&) const {}
    template <typename H> event_token PointerEntered(H&&) const { return {}; }
    template <typename H> event_token PointerMoved(H&&) const { return {}; }
    template <typename H> event_token PointerExited(H&&) const { return {}; }
    void PointerEntered(event_token) const {}
    void PointerMoved(event_token) const {}
    void PointerExited(event_token) const {}
    void AddHandler(const RoutedEvent&, const Windows::Foundation::IInspectable&, bool = false) const {}
    void RemoveHandler(const RoutedEvent&, const Windows::Foundation::IInspectable&) const {}
    static RoutedEvent PointerPressedEvent() { return {}; }
    static RoutedEvent PointerReleasedEvent() { return {}; }
    static RoutedEvent TappedEvent() { return {}; }
    struct GeneralTransform {
        Windows::Foundation::Point TransformPoint(Windows::Foundation::Point p) const { return p; }
    };
    GeneralTransform TransformToVisual(const UIElement&) const { return {}; }
};
struct FrameworkElement : UIElement {
    using UIElement::UIElement;
    hstring Name() const { return L""; }
    void Name(const hstring&) const {}
    double Width() const { return 0; }
    void Width(double) const {}
    double Height() const { return 0; }
    void Height(double) const {}
    double MinWidth() const { return 0; }
    void MinWidth(double) const {}
    double MaxHeight() const { return 0; }
    void MaxHeight(double) const {}
    double ActualWidth() const { return 0; }
    double ActualHeight() const { return 0; }
    Thickness Margin() const { return {}; }
    void Margin(const Thickness&) const {}
    static DependencyProperty MarginProperty() { return nullptr; }
    static DependencyProperty WidthProperty() { return nullptr; }
    static DependencyProperty HeightProperty() { return nullptr; }
    static DependencyProperty MaxHeightProperty() { return nullptr; }
    static DependencyProperty MinWidthProperty() { return nullptr; }
    static DependencyProperty HorizontalAlignmentProperty() { return nullptr; }
    static DependencyProperty VerticalAlignmentProperty() { return nullptr; }
    static DependencyProperty FlowDirectionProperty() { return nullptr; }
    Xaml::HorizontalAlignment HorizontalAlignment() const { return Xaml::HorizontalAlignment::Left; }
    void HorizontalAlignment(Xaml::HorizontalAlignment) const {}
    Xaml::VerticalAlignment VerticalAlignment() const { return Xaml::VerticalAlignment::Top; }
    void VerticalAlignment(Xaml::VerticalAlignment) const {}
    Xaml::FlowDirection FlowDirection() const { return Xaml::FlowDirection::LeftToRight; }
    void FlowDirection(Xaml::FlowDirection) const {}
    ElementTheme RequestedTheme() const { return ElementTheme::Default; }
    void RequestedTheme(ElementTheme) const {}
    struct Revoker { void revoke() {} };
    template <typename H> Revoker SizeChanged(auto_revoke_t, H&&) const { return {}; }
    template <typename H> Revoker LayoutUpdated(auto_revoke_t, H&&) const { return {}; }
    using SizeChanged_revoker = Revoker;
    using LayoutUpdated_revoker = Revoker;
};
struct Window : Windows::Foundation::IInspectable {
    using IInspectable::IInspectable;
    static Window Current() { return nullptr; }
    UIElement Content() const { return nullptr; }
};
namespace Media::Animation {
struct Timeline : DependencyObject { using DependencyObject::DependencyObject; };
struct DoubleAnimation : Timeline {
    using Timeline::Timeline;
    Windows::Foundation::IReference<double> From() const { return {}; }
    void From(double) const {}
    Windows::Foundation::IReference<double> To() const { return {}; }
    void To(double) const {}
    Windows::Foundation::IReference<double> By() const { return {}; }
    void By(double) const {}
};
struct DoubleKeyFrame : DependencyObject {
    double Value() const { return 0; }
    void Value(double) const {}
};
struct DoubleAnimationUsingKeyFrames : Timeline {
    using Timeline::Timeline;
    Windows::Foundation::Collections::IVector<DoubleKeyFrame> KeyFrames() const { return {}; }
};
struct Storyboard : Timeline {
    using Timeline::Timeline;
    Storyboard() = default;
    Windows::Foundation::Collections::IVector<Timeline> Children() const { return {}; }
    static hstring GetTargetProperty(const Timeline&) { return L""; }
    static void SetTargetProperty(const Timeline&, const hstring&) {}
};
}
struct VisualTransition : DependencyObject {
    hstring From() const { return L""; }
    hstring To() const { return L""; }
    Media::Animation::Storyboard Storyboard() const { return nullptr; }
};
struct VisualStateGroup : DependencyObject {
    hstring Name() const { return L""; }
    Windows::Foundation::Collections::IVector<VisualTransition> Transitions() const { return {}; }
};
struct VisualStateManager : DependencyObject {
    static Windows::Foundation::Collections::IVector<VisualStateGroup> GetVisualStateGroups(const FrameworkElement&) { return {}; }
};
struct IVisualStateManagerStatics : Windows::Foundation::IInspectable { using IInspectable::IInspectable; };
}  // namespace winrt::Windows::UI::Xaml

namespace winrt::Windows::UI::Xaml::Media {
struct Brush : DependencyObject { using DependencyObject::DependencyObject; };
struct SolidColorBrush : Brush {
    SolidColorBrush() = default;
    SolidColorBrush(Windows::UI::Color) {}
    Windows::UI::Color Color() const { return {}; }
    void Color(Windows::UI::Color) const {}
};
enum class AcrylicBackgroundSource { HostBackdrop = 0, Backdrop = 1 };
struct AcrylicBrush : Brush {
    AcrylicBrush() = default;
    void BackgroundSource(AcrylicBackgroundSource) const {}
    void TintColor(Windows::UI::Color) const {}
    void TintOpacity(double) const {}
    void TintLuminosityOpacity(double) const {}
    void FallbackColor(Windows::UI::Color) const {}
};
struct GradientStop : DependencyObject {
    GradientStop() = default;
    void Color(Windows::UI::Color) const {}
    void Offset(double) const {}
};
struct LinearGradientBrush : Brush {
    LinearGradientBrush() = default;
    void StartPoint(Windows::Foundation::Point) const {}
    void EndPoint(Windows::Foundation::Point) const {}
    Windows::Foundation::Collections::IVector<GradientStop> GradientStops() const { return {}; }
};
struct Transform : DependencyObject { using DependencyObject::DependencyObject; };
struct RotateTransform : Transform { using Transform::Transform; };
struct ScaleTransform : Transform { ScaleTransform() = default; void ScaleX(double) const {} void ScaleY(double) const {} };
struct TranslateTransform : Transform { TranslateTransform() = default; void X(double) const {} void Y(double) const {} };
struct CompositeTransform : Transform { using Transform::Transform; };
struct Geometry : DependencyObject {
    using DependencyObject::DependencyObject;
    Windows::Foundation::Rect Rect() const { return {}; }
};
struct RectangleGeometry : Geometry {
    RectangleGeometry() = default;
    void Rect(Windows::Foundation::Rect) const {}
};
struct VisualTreeHelper {
    static int GetChildrenCount(const DependencyObject&) { return 0; }
    static DependencyObject GetChild(const DependencyObject&, int) { return nullptr; }
    static DependencyObject GetParent(const DependencyObject&) { return nullptr; }
};
}
inline winrt::Windows::UI::Xaml::Media::Transform winrt::Windows::UI::Xaml::UIElement::RenderTransform() const { return nullptr; }

namespace winrt::Windows::UI::Xaml::Hosting {
struct ElementCompositionPreview {
    static Composition::Visual GetElementVisual(const UIElement&) { return nullptr; }
};
}

namespace winrt::Windows::UI::Xaml::Controls {
struct Panel : FrameworkElement {
    using FrameworkElement::FrameworkElement;
    Windows::Foundation::Collections::IVector<UIElement> Children() const { return {}; }
    Media::Brush Background() const { return nullptr; }
    void Background(const Media::Brush&) const {}
    static DependencyProperty BackgroundProperty() { return nullptr; }
};
struct ColumnDefinition : DependencyObject {
    GridLength Width() const { return {}; }
    void Width(GridLength) const {}
};
struct RowDefinition : DependencyObject {
    GridLength Height() const { return {}; }
    void Height(GridLength) const {}
};
struct Grid : Panel {
    using Panel::Panel;
    Thickness Padding() const { return {}; }
    Media::Brush BorderBrush() const { return nullptr; }
    void BorderBrush(const Media::Brush&) const {}
    static DependencyProperty BorderBrushProperty() { return nullptr; }
    Thickness BorderThickness() const { return {}; }
    void BorderThickness(const Thickness&) const {}
    static DependencyProperty BorderThicknessProperty() { return nullptr; }
    Xaml::CornerRadius CornerRadius() const { return {}; }
    void CornerRadius(const Xaml::CornerRadius&) const {}
    static DependencyProperty CornerRadiusProperty() { return nullptr; }
    Windows::Foundation::Collections::IVector<ColumnDefinition> ColumnDefinitions() const { return {}; }
    Windows::Foundation::Collections::IVector<RowDefinition> RowDefinitions() const { return {}; }
    static int GetRow(const FrameworkElement&) { return 0; }
    static void SetRow(const FrameworkElement&, int) {}
    static int GetRowSpan(const FrameworkElement&) { return 1; }
    static void SetRowSpan(const FrameworkElement&, int) {}
    static int GetColumn(const FrameworkElement&) { return 0; }
    static void SetColumn(const FrameworkElement&, int) {}
    static int GetColumnSpan(const FrameworkElement&) { return 1; }
    static void SetColumnSpan(const FrameworkElement&, int) {}
};
struct Border : FrameworkElement {
    Border() = default;
    Border(std::nullptr_t) : FrameworkElement(nullptr) {}
    Media::Brush Background() const { return nullptr; }
    void Background(const Media::Brush&) const {}
    static DependencyProperty BackgroundProperty() { return nullptr; }
    Media::Brush BorderBrush() const { return nullptr; }
    void BorderBrush(const Media::Brush&) const {}
    static DependencyProperty BorderBrushProperty() { return nullptr; }
    Thickness BorderThickness() const { return {}; }
    void BorderThickness(const Thickness&) const {}
    static DependencyProperty BorderThicknessProperty() { return nullptr; }
    Xaml::CornerRadius CornerRadius() const { return {}; }
    void CornerRadius(const Xaml::CornerRadius&) const {}
    static DependencyProperty CornerRadiusProperty() { return nullptr; }
    UIElement Child() const { return nullptr; }
    void Child(const UIElement&) const {}
};
struct ToolTip : FrameworkElement { using FrameworkElement::FrameworkElement; };
struct ToolTipService {
    static Windows::Foundation::IInspectable GetToolTip(const DependencyObject&) { return nullptr; }
};
}  // namespace winrt::Windows::UI::Xaml::Controls

namespace winrt::Windows::UI::Xaml::Controls::Primitives {
struct LayoutInformation {
    static Windows::Foundation::Rect GetLayoutSlot(const FrameworkElement&) { return {}; }
};
}

namespace winrt::Windows::UI::Xaml::Input {
struct PointerPoint {
    Windows::Foundation::Point Position() const { return {}; }
};
struct PointerRoutedEventArgs : RoutedEventArgs {
    PointerPoint GetCurrentPoint(const UIElement&) const { return {}; }
};
struct ManipulationDeltaRoutedEventArgs : RoutedEventArgs {
    ManipulationDeltaRoutedEventArgs() = default;
};
}
