#pragma once

#include <ImGida/Style.hpp>

namespace ImGida::Behavior {
    struct ButtonOptions {
        float width = 0, height = 0;
        bool disabled = false;
        bool busy = false;
        bool selected = false;
    };

    /// Read the most recently submitted item. The press is held, activation is a single event.
    [[nodiscard]] Interaction LastItem(bool activated = false);

    /// Register an unpainted control. Sizes are logical, zero width fills, zero height uses the active metric.
    [[nodiscard]] Interaction Button(std::string_view id, const ButtonOptions& options = {});
    [[nodiscard]] Interaction Switch(std::string_view id, bool& on, const ButtonOptions& options = {});
    [[nodiscard]] Interaction Checkbox(std::string_view id, bool& checked, const ButtonOptions& options = {});
    [[nodiscard]] Interaction Selectable(
        std::string_view id,
        int index,
        int& selected,
        const ButtonOptions& options = {}
    );

    /// Reserve an unpainted, noninteractive region and return its screen-space rectangle.
    [[nodiscard]] Rect Region(Vec2 size);

    /// Submit and paint a custom clickable region once. ImGida handles input and focus.
    bool Action(
        std::string_view id,
        std::string_view label,
        const Renderer& render,
        const ButtonOptions& options = {}
    );
} // namespace ImGida::Behavior
