#pragma once

#include "Primitives.hpp"

namespace ImGida::Detail {
    bool Match(const Option& option, std::string_view query);
    int Next(Options choices, int from, int direction, std::string_view query = {});
    bool FilterHasFocus();
    bool ChoiceRow(
        const Option& option,
        bool highlighted,
        bool checked,
        bool command,
        float scale,
        const Theme& theme,
        float inset = 8,
        bool stacked = false,
        const Renderer& render = {},
        Component component = Component::Select
    );
    inline constexpr float ChoiceDotRadius = 3;

    inline float ChoiceDotWidth(const Theme& theme) {
        return 2 * ChoiceDotRadius + theme.metrics.gap;
    }

    float PickerInsets(const Theme& theme);
    bool PickerTrigger(
        Skin& skin,
        std::string_view label,
        bool muted,
        float width,
        bool disabled,
        bool invalid,
        bool pressedFill,
        const Renderer& render = {},
        Component component = Component::Select,
        Icon leading = nullptr,
        Icon trailing = nullptr,
        std::optional<Color> dotColor = {}
    );
} // namespace ImGida::Detail
