#pragma once

#include <ImGida/Style.hpp>

namespace ImGida::Behavior {
    /// Layout and input for an unpainted control. Use a stable ID within the current window and ID stack.
    struct ButtonOptions {
        /// Logical width, capped at the available width. A nonpositive value fills the row.
        float width = 0;

        /// Logical height. A nonpositive value uses the theme's control size and the current font.
        float height = 0;

        /// Suppress input and report the control as disabled.
        bool disabled = false;

        /// Suppress input while work is in progress. Renderers can distinguish busy from disabled.
        bool busy = false;

        /// Selection to report for Button and Action. Switch, Checkbox and Selectable use their own values.
        bool selected = false;
    };

    /// Capture the bounds, visibility, pointer and focus state of the last submitted Dear ImGui item.
    /// Pass its activation result before submitting another item. A disabled item suppresses activation.
    [[nodiscard]] Interaction LastItem(bool activated = false);

    /// Register an unpainted button that accepts pointer and keyboard input.
    /// The result distinguishes a held press from a single activation. Holding does not repeat.
    [[nodiscard]] Interaction Button(std::string_view id, const ButtonOptions& options = {});

    /// Toggle the caller's on value on activation. The returned selected flag reflects the updated value.
    [[nodiscard]] Interaction Switch(std::string_view id, bool& on, const ButtonOptions& options = {});

    /// Toggle the caller's checked value on activation and report the resulting selection.
    [[nodiscard]] Interaction Checkbox(std::string_view id, bool& checked, const ButtonOptions& options = {});

    /// Assign index to the caller's selected value on activation. Give each choice its own ID.
    /// The result reports whether this choice is selected, even if it was already selected.
    [[nodiscard]] Interaction Selectable(
        std::string_view id,
        int index,
        int& selected,
        const ButtonOptions& options = {}
    );

    /// Reserve a noninteractive region using the same logical size rules as ButtonOptions.
    /// The returned rectangle is in screen coordinates and can be passed directly to Draw.
    [[nodiscard]] Rect Region(Vec2 size);

    /// Register a button and invoke the renderer synchronously if the item is visible.
    /// The label is passed to the renderer. An empty renderer leaves the button unpainted.
    ///
    /// @return True only on activation, regardless of whether a renderer was supplied.
    bool Action(
        std::string_view id,
        std::string_view label,
        const Renderer& render,
        const ButtonOptions& options = {}
    );
} // namespace ImGida::Behavior
