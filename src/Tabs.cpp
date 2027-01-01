#include <ImGida/Tabs.hpp>
#include <ImGida/Theme.hpp>
#include "detail/ChoiceStrip.hpp"

namespace ImGida {
    bool Tabs(std::string_view id, Options options, int& selected, Orientation o, TabVariant variant) {
        return Tabs(id, options, selected, {.orientation = o, .variant = variant});
    }

    bool Tabs(std::string_view id, Options options, int& selected, const TabsOptions& config) {
        ComponentScope componentScope(Component::Tabs, config.style);
        const auto variant = config.variant;
        const auto o = config.orientation;
        const auto kind = variant == TabVariant::Line ? Detail::StripKind::LineTab : Detail::StripKind::Tab;
        const int picked = Detail::Strip(
            id, options, selected, o, kind, ButtonVariant::Ghost, {},
            {.size = componentScope.GetTheme().controlSize,
             .fillWidth = config.fillWidth,
             .render = &config.item}
        );
        return Detail::UpdateSelection(selected, picked);
    }
} // namespace ImGida
