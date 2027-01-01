#include <ImGida/ButtonGroup.hpp>
#include <ImGida/Theme.hpp>
#include "detail/ChoiceStrip.hpp"
#include "detail/Primitives.hpp"

namespace ImGida {
    void ButtonGroup(std::string_view id, std::initializer_list<Content> controls) {
        ComponentScope componentScope(Component::ButtonGroup);
        Detail::Skin skin(id);
        Detail::JoinedRow row;
        ImGui::BeginGroup();
        for (auto it = controls.begin(); it != controls.end(); ++it) {
            if (it != controls.begin())
                ImGui::SameLine(0, 0);
            if (controls.size() > 1)
                row.corners = it == controls.begin()     ? ImDrawFlags_RoundCornersLeft
                              : it + 1 == controls.end() ? ImDrawFlags_RoundCornersRight
                                                         : ImDrawFlags_RoundCornersNone;
            if (*it)
                (*it)();
        }
        ImGui::EndGroup();
    }

    int ButtonGroup(std::string_view id, Options actions, const ButtonGroupOptions& options) {
        ComponentScope componentScope(Component::ButtonGroup, options.style);
        return Detail::Strip(
            id, actions, -1, options.orientation, Detail::StripKind::Action, options.variant, {},
            {.size = options.size.value_or(componentScope.GetTheme().controlSize),
             .separator = options.separator}
        );
    }

    int ButtonGroup(std::string_view id, Options actions, Orientation o, ButtonVariant variant) {
        return ButtonGroup(id, actions, {.variant = variant, .orientation = o});
    }

    int ButtonGroup(std::string_view id, Options actions, const Content& more) {
        ComponentScope componentScope(Component::ButtonGroup);
        return Detail::Strip(
            id, actions, -1, Orientation::Horizontal, Detail::StripKind::Action, ButtonVariant::Outline, {},
            {.size = componentScope.GetTheme().controlSize, .more = &more}
        );
    }
} // namespace ImGida
