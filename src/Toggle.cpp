#include <ImGida/Toggle.hpp>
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
        const auto style = variant == ToggleVariant::Outline ? ButtonVariant::Outline : ButtonVariant::Ghost;
        const auto item = Detail::DrawSegment(
            id, label, options.disabled, pressed, Detail::StripKind::Toggle, style,
            ImDrawFlags_RoundCornersAll, options.size, icon
        );
        if (item.activated)
            pressed = !pressed;
        return item.activated;
    }
} // namespace ImGida
