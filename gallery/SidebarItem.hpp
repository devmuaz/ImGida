#include <ImGida/Navigation.hpp>

// The parent surface reaches under the divider. Use the actual pane width after resizing.
inline void SidebarBackground(
    const ImGida::Draw& surface,
    ImGida::Color color,
    float overlap,
    float edge = 0,
    float radius = 0
) {
    const auto pos = ImGui::GetWindowPos();
    const auto size = ImGui::GetWindowSize();
    const float scale = ImGida::CurrentScale();
    const float inset = edge * scale;
    const ImGida::Rect pane{{pos.x + inset, pos.y + inset},
                            {pos.x + size.x + overlap * scale, pos.y + size.y - inset}};
    // Clip the straight edge so corner antialiasing cannot tint the divider.
    surface.Clip(pane, [&] {
        auto fill = pane;
        fill.max.x += radius * scale;
        surface.RoundedRect(fill, color, (radius - edge) * scale);
    });
}

inline bool SidebarItem(std::string_view id, std::string_view label, bool selected, ImGida::Icon icon) {
    using namespace ImGida;
    const bool dark = CurrentTheme().canvas.x < .5f;
    const auto accent = Color::Hex(dark ? "#91AFFF" : "#2E55CC");
    const auto text = Color::Hex(dark ? "#EBEDF5" : "#1B2234");
    const auto muted = Color::Hex(dark ? "#A4ACBE" : "#606B81");
    const auto active = Color::Hex(dark ? "#253355" : "#E2EAFF");
    const auto hover = Color::Hex(dark ? "#222630" : "#EBEFF7");
    return NavigationItem(
        id, label, selected,
        {.icon = icon,
         .iconColor = selected ? accent : muted,
         .style = {.radius = 7,
                   .gap = 9,
                   .background = selected ? active : hover.Alpha(0),
                   .foreground = selected ? accent : text,
                   .hovered = {.background = selected ? active.Mix(accent, .06f) : hover},
                   .pressed = {.background = selected ? active.Mix(accent, .12f) : hover.Mix(accent, .06f)}}}
    );
}
