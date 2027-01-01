#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Toggle.hpp>
#include <ImGida/Composition.hpp>
#include <cstdint>
#include <optional>

namespace ImGida {

    /// Layout and interaction shared by all buttons in a toggle group.
    struct ToggleGroupOptions {
        /// Surface treatment for released buttons.
        ToggleVariant variant = ToggleVariant::Default;

        /// Override Theme::controlSize for the entire group.
        std::optional<Size> size{};

        /// Gap in logical pixels along the group axis. Zero joins adjacent edges.
        float spacing = 8;

        /// Dim all buttons and suppress pointer and keyboard input while preserving their values.
        bool disabled = false;

        /// Item width and height in logical pixels. Zero on either axis uses its natural size.
        ImVec2 itemSize{};

        /// Corner radius in logical pixels. A negative value uses the theme and size preset.
        float radius = -1;

        /// Replace the icon and label of each visible item. Draw with the current draw list inside
        /// GetItemRectMin() and GetItemRectMax(). The group handles clipping and input. Do not submit widgets
        /// here.
        ///
        /// - `index` is the zero-based position in choices.
        /// - `pressed` is the item's state for this draw call.
        std::function<void(int index, bool pressed)> drawItem{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Select at most one toggle. Activating it again clears the selection. Arrow keys, Home and End move
    /// focus among enabled items. Click, Space or Enter activates the focused choice.
    ///
    /// @param id Stable ID for the toggle group, unique in the current ImGui ID scope.
    /// @param choices Borrowed options in display order, with unique IDs.
    /// @param[in,out] selected Zero-based index into choices, or -1 for no selection.
    /// @param orientation Layout direction and axis for arrow-key navigation.
    /// @param options Shared style, disabled state and optional item renderer.
    /// @return True only in the frame the value changes.
    [[nodiscard]] bool ToggleGroup(
        std::string_view id,
        Options choices,
        int& selected,
        Orientation orientation = Orientation::Horizontal,
        const ToggleGroupOptions& options = {}
    );

    /// Toggle choices independently. A length mismatch draws nothing and returns false. Arrow keys, Home and
    /// End move focus without changing values.
    ///
    /// @param id Stable ID for the toggle group, unique in the current ImGui ID scope.
    /// @param choices Borrowed options in display order, with unique IDs.
    /// @param[in,out] pressed One caller-owned byte per choice in display order, zero for released or one for
    ///     pressed.
    /// @param orientation Layout direction and axis for arrow-key navigation.
    /// @param options Shared style, disabled state and optional item renderer.
    /// @return True in the frame an item changes.
    [[nodiscard]] bool ToggleGroup(
        std::string_view id,
        Options choices,
        std::span<std::uint8_t> pressed,
        Orientation orientation = Orientation::Horizontal,
        const ToggleGroupOptions& options = {}
    );

} // namespace ImGida
