#include <ImGida/Toggle.hpp>
#include <ImGida/Theme.hpp>
#include "detail/ChoiceStrip.hpp"

namespace ImGida {
    bool Toggle(
        std::string_view id,
        std::string_view label,
        bool& pressed,
        ToggleVariant variant,
        const ToggleOptions& options,
        Icon icon
    ) {
        ComponentScope componentScope(Component::Toggle, options.style);
        const auto style = variant == ToggleVariant::Outline ? ButtonVariant::Outline : ButtonVariant::Ghost;
        const auto item = Detail::DrawSegment(
            id, label, options.disabled, pressed, Detail::StripKind::Toggle, style,
            ImDrawFlags_RoundCornersAll, options.size.value_or(componentScope.GetTheme().controlSize), icon,
            Orientation::Horizontal, nullptr, 0, 0, &options.render
        );
        if (item.activated)
            pressed = !pressed;
        return item.activated;
    }
} // namespace ImGida
