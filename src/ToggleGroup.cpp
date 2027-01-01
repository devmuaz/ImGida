#include <ImGida/ToggleGroup.hpp>
#include <ImGida/Theme.hpp>
#include "detail/ChoiceStrip.hpp"

namespace ImGida {
    namespace {
        int ToggleStrip(
            std::string_view id,
            Options choices,
            int selected,
            std::span<std::uint8_t> pressed,
            Orientation orientation,
            const ToggleGroupOptions& options
        ) {
            const auto variant =
                options.variant == ToggleVariant::Outline ? ButtonVariant::Outline : ButtonVariant::Ghost;
            return Detail::Strip(
                id, choices, selected, orientation, Detail::StripKind::Toggle, variant, pressed,
                {.size = options.size.value_or(CurrentTheme().controlSize), .toggles = &options}
            );
        }
    } // namespace

    bool ToggleGroup(
        std::string_view id,
        Options options,
        int& selected,
        Orientation o,
        const ToggleGroupOptions& config
    ) {
        ComponentScope componentScope(Component::ToggleGroup, config.style);
        const int result = ToggleStrip(id, options, selected, {}, o, config);
        if (result < 0)
            return false;
        selected = result == selected ? -1 : result;
        return true;
    }

    bool ToggleGroup(
        std::string_view id,
        Options options,
        std::span<std::uint8_t> pressed,
        Orientation o,
        const ToggleGroupOptions& config
    ) {
        ComponentScope componentScope(Component::ToggleGroup, config.style);
        if (pressed.size() != options.size())
            return false;
        const int result = ToggleStrip(id, options, -1, pressed, o, config);
        if (result < 0)
            return false;
        pressed[result] = !pressed[result];
        return true;
    }
} // namespace ImGida
