#pragma once

#include <ImGida/Button.hpp>
#include <string_view>

namespace ImGida {

    /// Appearance of a toggle when released.
    enum class ToggleVariant {
        /// Leave the resting surface transparent.
        Default,

        /// Add a border around the toggle.
        Outline
    };

    /// Toggle a button on click, Space or Enter. Disabled buttons preserve their value and skip keyboard
    /// navigation.
    ///
    /// @param id Stable ID for the toggle, unique in the current ImGui ID scope.
    /// @param label Text after the icon. Leave empty with an icon for a square button.
    /// @param[in,out] pressed Caller-owned value. True shows the pressed state.
    /// @param variant Surface treatment for the toggle.
    /// @param options Size and disabled state. Toggle ignores the invalid flag.
    /// @param icon Optional leading symbol.
    /// @return True only in the frame the value changes.
    [[nodiscard]] bool Toggle(
        std::string_view id,
        std::string_view label,
        bool& pressed,
        ToggleVariant variant = ToggleVariant::Default,
        const ToggleOptions& options = {},
        Icon icon = nullptr
    );

} // namespace ImGida
