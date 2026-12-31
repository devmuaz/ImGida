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
    bool PickerTrigger(
        Skin& skin,
        const char* label,
        bool muted,
        float width,
        bool disabled,
        bool invalid,
        bool pressedFill,
        const Renderer& render = {},
        Component component = Component::Select
    );
} // namespace ImGida::Detail
