#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>
#include <cstdint>
#include <string>

namespace ImGida {

    /// Behavior of the search field, suggestions and selected values.
    struct ComboboxOptions {
        /// Prevent editing, opening the list and removing chips.
        bool disabled = false;

        /// Show the validation border unless the control is disabled.
        bool invalid = false;

        /// Replace the arrow with a clear button when the inline single-choice editor has a selection.
        bool showClear = false;

        /// Highlight the first enabled match after an edit leaves a nonempty query.
        bool autoHighlight = false;

        /// Insert a divider when the option group changes.
        bool groupSeparators = false;

        /// Optional symbol at the start of the inline field.
        Icon leadingIcon = nullptr;

        /// Put the search field inside the popup for single selection. Multiple selection always uses an
        /// inline field.
        bool popup = false;

        /// Popup width in logical pixels. Zero matches the trigger width.
        float popupWidth = 0;

        /// Maximum height in logical pixels for the scrolling rows, excluding popup padding.
        float maxListHeight = 244;

        /// Replace the trigger painting in single-selection popup mode. Inline editors ignore this.
        Renderer trigger{};

        /// Replace the painting of each visible suggestion in either mode.
        Renderer item{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Filter choices by label or group. Use arrow keys to navigate enabled matches, Enter to accept and
    /// Escape to cancel. Filtering preserves the original option indices.
    ///
    /// @param id Stable ID for the combobox, unique in the current ImGui ID scope.
    /// @param choices Borrowed options in display order, with unique IDs.
    /// @param[in,out] selected Zero-based index into choices, or -1 for no selection.
    /// @param[in,out] query Caller-owned search text. The control clears it after a pick or dismissal.
    /// @param placeholder Null-terminated hint for the empty field.
    /// @param width Width in logical pixels. Zero fills the available row.
    /// @param options Editor, suggestion list and interaction settings.
    /// @return True when the selected index changes. Editing the query alone returns false.
    [[nodiscard]] bool Combobox(
        std::string_view id,
        Options choices,
        int& selected,
        std::string& query,
        const char* placeholder = "Choose an option",
        float width = 0.0f,
        const ComboboxOptions& options = {}
    );

    /// Toggle matching choices as chips. Click an enabled chip or press Backspace with an empty query to
    /// remove a selection. A length mismatch draws nothing and returns false.
    ///
    /// @param id Stable ID for the combobox, unique in the current ImGui ID scope.
    /// @param choices Borrowed options in display order, with unique IDs.
    /// @param[in,out] selected One byte per original choice, zero for unselected or one for selected.
    /// @param[in,out] query Caller-owned search text. The control clears it after a pick or dismissal.
    /// @param placeholder Null-terminated hint for the empty field.
    /// @param width Width in logical pixels. Zero fills the available row.
    /// @param options Editor, suggestion list and interaction settings.
    /// @return True when the selected set changes. Editing the query alone returns false.
    [[nodiscard]] bool Combobox(
        std::string_view id,
        Options choices,
        std::span<std::uint8_t> selected,
        std::string& query,
        const char* placeholder = "Choose options",
        float width = 0.0f,
        const ComboboxOptions& options = {}
    );

} // namespace ImGida
