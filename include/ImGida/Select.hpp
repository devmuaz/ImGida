#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// A Select-style trigger for a picker managed by the caller, such as a search dialog.
    struct PickerButtonOptions {
        std::string_view placeholder{};
        float width = 0;
        bool disabled = false;
        bool invalid = false;
        Icon icon = nullptr;
        /// Replaces the default dropdown glyph.
        Icon trailingIcon = nullptr;
        Style style{};
    };

    /// Show a value or placeholder, with a tooltip when the text is shortened. Returns true on
    /// pointer or keyboard activation. The caller opens the picker and owns its selection.
    [[nodiscard]] bool PickerButton(
        std::string_view id,
        std::string_view value,
        const PickerButtonOptions& options = {}
    );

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

    /// Measure the current label (or placeholder) and trigger insets in logical pixels.
    /// A positive style width wins. The result is independent of the popup and available space.
    [[nodiscard]] float SelectTriggerWidth(
        Options choices,
        int selected,
        const char* placeholder = "Select an option",
        const SelectOptions& options = {}
    );

    /// Open the list with a click, Space, Enter or Down. Navigate with arrows or type a prefix of the
    /// label or description. Confirm with Enter or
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

    struct SelectFieldOptions {
        std::string_view description{};
        const char* placeholder = "Select an option";
        /// Stack the select below the text when the label column would be narrower.
        float minLabelWidth = 160;
        /// The trigger fits its value. The popup fits the longest option by default.
        SelectOptions control{.fitPopup = true};
        /// Styles the containing FormRow. Use control.style for the select itself.
        Style style{};
    };

    /// A responsive FormRow with a right-aligned select sized to its current value.
    /// Returns true only when the selection changes.
    [[nodiscard]] bool SelectField(
        std::string_view id,
        std::string_view title,
        Options choices,
        int& selected,
        const SelectFieldOptions& options = {}
    );

} // namespace ImGida
