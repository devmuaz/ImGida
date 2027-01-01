#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Control.hpp>

#include <string_view>

namespace ImGida {

    /// Click the track or label, or press Space or Enter while focused, to toggle a setting.
    /// With LightTheme() or DarkTheme(), the track measures 32 by 18.4 logical pixels at Size::Standard
    /// and 24 by 14 at Size::ExtraSmall.
    ///
    /// @param id Stable ID for the switch, unique in the current ImGui ID scope.
    /// @param label Optional clickable text beside the track. Hover a shortened label to see the full text.
    /// @param[in,out] on Caller-owned setting. True places the thumb in the on position.
    /// @param options Size and interaction settings. Disabled takes precedence over invalid.
    /// @return True only in the frame the value changes.
    [[nodiscard]] bool Switch(
        std::string_view id,
        std::string_view label,
        bool& on,
        const ToggleOptions& options = {}
    );

    /// Layout and behavior for a labeled setting with a trailing switch.
    struct SwitchFieldOptions {
        /// Borrowed helper text that wraps below the label in the muted color.
        std::string_view description{};

        /// Make the entire field clickable, outline it and tint it when switched on.
        bool card = false;

        /// Field width in logical pixels, limited to available space. Zero fills the row.
        float width = 384;

        /// Size, disabled state, validation and optional label wrapping for the switch.
        ToggleOptions control{};

        /// Include the description in the hit area and reserve at least the control's height.
        bool fullRow = false;

        /// Replace the visual presentation while retaining input, focus and ID handling.
        Renderer render{};

        /// Set the minimum hit-target height with style.height. Wrapped content may grow taller.
        Style style{};
    };

    /// Draw a label, optional description and trailing switch as one keyboard stop. A card also accepts
    /// clicks on its description.
    ///
    /// @param id Stable ID for the field, unique in the current ImGui ID scope.
    /// @param label Setting name on the left of the switch.
    /// @param[in,out] on Caller-owned setting. True places the thumb in the on position.
    /// @param options Description, card treatment, width and switch settings.
    /// @return True only in the frame the value changes.
    [[nodiscard]] bool SwitchField(
        std::string_view id,
        std::string_view label,
        bool& on,
        const SwitchFieldOptions& options = {}
    );

} // namespace ImGida
