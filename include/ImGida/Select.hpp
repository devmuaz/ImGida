#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Placement, sizing and behavior of a single-choice popup.
    struct SelectOptions {
        /// Align the selected row with its trigger when the viewport permits.
        bool alignSelected = true;

        /// Offer a nonempty placeholder as a row that clears the selection.
        bool clearable = false;

        /// List width in logical pixels. Zero matches the trigger.
        float popupWidth = 0;

        /// Dim the trigger, prevent input and close an open list.
        bool disabled = false;

        /// Show the validation border unless disabled. The host validates the choice.
        bool invalid = false;

        /// Insert a divider when the option group changes.
        bool groupSeparators = false;

        /// Maximum list height in logical pixels. Zero uses the available viewport height.
        float maxPopupHeight = 320;

        /// Fit the trigger to its current label and the popup to its longest option independently.
        /// Explicit widths take precedence.
        bool fitContent = false;
        bool fitPopup = false;

        /// Optional painting callbacks for the trigger and each visible option.
        Renderer trigger{};
        Renderer item{};

        /// Extra controls after the options. Reserve footerHeight logical pixels for their layout.
        Content footer{};
        float footerHeight = 36;
        Style popupStyle{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Open the list with a click, Space, Enter or Down. Navigate with arrows or type a prefix of the
    /// description, falling back to the label for choices without a description. Confirm with Enter or
    /// dismiss with Escape. Use the wheel or edge arrows to scroll long lists.
    ///
    /// @param id Stable ID for the select control, unique in the current ImGui ID scope.
    /// @param choices Borrowed options in display order, with unique IDs.
    /// @param[in,out] selected Zero-based index into choices, or -1 for no selection.
    /// @param placeholder Null-terminated text for an empty selection. Also labels the optional clear row.
    /// @param width Width in logical pixels. Zero fills the available row.
    /// @param options List placement, grouping, sizing and trigger states.
    /// @return True only in the frame the value changes.
    [[nodiscard]] bool Select(
        std::string_view id,
        Options choices,
        int& selected,
        const char* placeholder = "Select an option",
        float width = 0.0f,
        const SelectOptions& options = {}
    );

} // namespace ImGida
