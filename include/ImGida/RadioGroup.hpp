#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Shared settings for radio buttons and radio cards.
    struct RadioGroupOptions {
        /// Disable every choice while preserving the current selection.
        bool disabled = false;

        /// Mark enabled choices with the validation color.
        bool invalid = false;

        /// Gap in logical pixels between choices. A negative value uses the layout default.
        float spacing = -1;

        /// Gap in logical pixels after the leading indicator in plain radio rows.
        float labelGap = 8;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Select one option by clicking its indicator, label or wrapped description. Arrow keys, Home and End
    /// select enabled options.
    ///
    /// @param id Stable ID for the radio group, unique in the current ImGui ID scope.
    /// @param choices Borrowed options in display order, with unique IDs.
    /// @param[in,out] selected Zero-based index into choices, or -1 for no selection.
    /// @param orientation Layout direction and axis for arrow-key selection.
    /// @param options Group availability, validation appearance and spacing.
    /// @return True only in the frame the value changes.
    [[nodiscard]] bool RadioGroup(
        std::string_view id,
        Options choices,
        int& selected,
        Orientation orientation = Orientation::Vertical,
        const RadioGroupOptions& options = {}
    );

    /// Stack full-width clickable cards with a single-line label, wrapped description and trailing indicator.
    /// Up, Down, Home and End select enabled options.
    ///
    /// @param id Stable ID for the radio group, unique in the current ImGui ID scope.
    /// @param choices Borrowed options in display order, with unique IDs.
    /// @param[in,out] selected Zero-based index into choices, or -1 for no selection.
    /// @param options Group availability, validation appearance and spacing.
    /// @return True only in the frame the value changes.
    [[nodiscard]] bool RadioCards(
        std::string_view id,
        Options choices,
        int& selected,
        const RadioGroupOptions& options = {}
    );

} // namespace ImGida
