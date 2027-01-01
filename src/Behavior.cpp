#include <ImGida/Behavior.hpp>
#include "detail/Control.hpp"
#include <algorithm>

namespace ImGida::Behavior {
    Interaction LastItem(bool activated) {
        const bool disabled = (ImGui::GetItemFlags() & ImGuiItemFlags_Disabled) != 0;
        return {.bounds = {ImGui::GetItemRectMin(), ImGui::GetItemRectMax()},
                .hovered = !disabled && ImGui::IsItemHovered(ImGuiHoveredFlags_NoNavOverride),
                .pressed = !disabled && ImGui::IsItemActive(),
                .focused = !disabled && ImGui::IsItemFocused(),
                .activated = !disabled && activated,
                .disabled = disabled,
                .visible = ImGui::IsItemVisible()};
    }

    namespace {
        ImVec2 ResolveSize(Vec2 size) {
            const float available = std::max(1.f, ImGui::GetContentRegionAvail().x);
            const float scale = CurrentScale();
            return {size.x > 0 ? std::min(size.x * scale, available) : available,
                    size.y > 0 ? size.y * scale
                               : Detail::ControlHeight(CurrentTheme().ControlDimensions(), scale)};
        }
    } // namespace

    Interaction Button(std::string_view id, const ButtonOptions& options) {
        Detail::LayoutItem item;
        const char* start = id.empty() ? "" : id.data();
        ImGui::PushID(start, start + id.size());
        ImGui::BeginDisabled(options.disabled || options.busy);
        ImGui::PushItemFlag(ImGuiItemFlags_ButtonRepeat, false);
        const auto expected = ImGui::GetID("##action");
        const bool hit = ImGui::InvisibleButton(
            "##action", ResolveSize({options.width, options.height}), ImGuiButtonFlags_EnableNav
        );
        auto state = ImGui::GetItemID() == expected ? LastItem(hit) : Interaction{};
        ImGui::PopItemFlag();
        ImGui::EndDisabled();
        ImGui::PopID();
        state.selected = options.selected;
        state.busy = options.busy;
        if (options.busy)
            state.disabled = options.disabled;
        return state;
    }

    Interaction Switch(std::string_view id, bool& on, const ButtonOptions& options) {
        auto state = Button(id, options);
        if (state.activated)
            on = !on;
        state.selected = on;
        return state;
    }

    Interaction Checkbox(std::string_view id, bool& checked, const ButtonOptions& options) {
        return Switch(id, checked, options);
    }

    Interaction Selectable(std::string_view id, int index, int& selected, const ButtonOptions& options) {
        auto state = Button(id, options);
        if (state.activated)
            selected = index;
        state.selected = index == selected;
        return state;
    }

    Rect Region(Vec2 size) {
        Detail::LayoutItem item;
        ImGui::Dummy(ResolveSize(size));
        return {ImGui::GetItemRectMin(), ImGui::GetItemRectMax()};
    }

    bool Action(
        std::string_view id,
        std::string_view label,
        const Renderer& render,
        const ButtonOptions& options
    ) {
        const auto state = Button(id, options);
        if (state.visible && render)
            render({state, Draw{}, label, CurrentScale(), Component::Button});
        return state.activated;
    }
} // namespace ImGida::Behavior
