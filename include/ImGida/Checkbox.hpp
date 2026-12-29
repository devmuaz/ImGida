#pragma once

#include <ImGida/Control.hpp>

#include <string_view>

namespace ImGida {

    /// Caller-owned state of a three-state checkbox.
    enum class CheckState {
        /// Show an empty box.
        Unchecked,

        /// Show a checkmark.
        Checked,

        /// Show a horizontal dash for a mixed selection. Activation changes this state to Checked.
        Indeterminate
    };

    /// Toggle a checkbox by clicking the indicator or label, or pressing Space or Enter while focused.
    ///
    /// @param id Stable ID for the checkbox, unique in the current ImGui ID scope.
    /// @param label Clickable text. Leave empty for just the indicator. Hover a shortened label to see the
    ///     full text.
    /// @param[in,out] checked Caller-owned value. True displays a checkmark.
    /// @param options Size and interaction settings. Disabled takes precedence over invalid.
    /// @return True only in the frame the value changes.
    [[nodiscard]] bool Checkbox(
        std::string_view id,
        std::string_view label,
        bool& checked,
        const ToggleOptions& options = {}
    );

    /// Draw a checkbox that can display a mixed selection. The caller sets the mixed state.
    ///
    /// @param id Stable ID for the checkbox, unique in the current ImGui ID scope.
    /// @param label Clickable text. Leave empty for just the indicator. Hover a shortened label to see the
    ///     full text.
    /// @param[in,out] checked Current state. Activation checks an empty or mixed box and clears a checked
    ///     box.
    /// @param options Size and interaction settings. Disabled takes precedence over invalid.
    /// @return True only in the frame the value changes.
    [[nodiscard]] bool Checkbox(
        std::string_view id,
        std::string_view label,
        CheckState& checked,
        const ToggleOptions& options = {}
    );

} // namespace ImGida
