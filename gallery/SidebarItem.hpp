#include <ImGida/Navigation.hpp>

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
