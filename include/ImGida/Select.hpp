#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// A Select-style trigger for a picker managed by the caller, such as a search dialog.
    struct PickerButtonOptions {
        /// Borrowed UTF-8 hint shown in muted text when the value is empty.
        std::string_view placeholder{};

        /// Width in logical pixels, limited to the available row. Zero fills the row.
        float width = 0;

        /// Dim the trigger and suppress pointer and keyboard activation.
        bool disabled = false;

        /// Show the validation border unless the trigger is disabled.
        bool invalid = false;

        /// Optional leading glyph. The trigger omits it when space is tight.
        Icon icon = nullptr;

        /// Replace the default dropdown glyph at the right edge.
        Icon trailingIcon = nullptr;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Show the current value or placeholder, with a tooltip when the text is shortened.
    /// The caller opens the picker and owns its selection.
    ///
    /// @param id Stable ID for the trigger, unique in the current ImGui ID scope.
    /// @param value Borrowed UTF-8 text for the current selection. Leave empty to show the hint.
    /// @param options Placeholder, icons, width, availability and validation appearance.
    /// @return True on click or when Space, Enter or Down activates the focused trigger.
    [[nodiscard]] bool PickerButton(
        std::string_view id,
        std::string_view value,
        const PickerButtonOptions& options = {}
    );

    /// Placement, sizing and behavior of a single-choice popup.
    struct SelectOptions {
        /// Align the selected row with its trigger when possible. Set false to open below or above it.
        bool alignSelected = true;

        /// Offer a nonempty placeholder as a row that sets the selection to -1.
        bool clearable = false;

        /// Popup width in logical pixels. Zero matches the trigger unless fitPopup is enabled.
        float popupWidth = 0;

        /// Dim the trigger, prevent input and close an open list.
        bool disabled = false;

        /// Show the validation border unless disabled. The host validates the choice.
        bool invalid = false;

        /// Insert a divider when the option group changes.
        bool groupSeparators = false;

        /// Preferred height limit in logical pixels, allowing room for a row and scroll arrows.
        /// Zero uses the available viewport height.
        float maxPopupHeight = 320;

        /// Fit the trigger to its current label or placeholder when no explicit width is supplied.
        bool fitContent = false;

        /// Fit the popup to its widest option or group heading when popupWidth is zero.
        bool fitPopup = false;

        /// Replace the trigger painting. The renderer receives the displayed label or placeholder.
        Renderer trigger{};

        /// Replace the painting of each visible row, including the optional clear row.
        Renderer item{};

        /// Draw extra controls after the options in the scrolling popup. Handle their actions here.
        Content footer{};

        /// Height in logical pixels reserved for the footer when supplied.
        float footerHeight = 36;

        /// Style the popup and its rows independently of the trigger.
        Style popupStyle{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Measure a content-sized trigger without submitting an item or running render callbacks.
    ///
    /// @param choices Borrowed options in display order.
    /// @param selected Zero-based index. An out-of-range index measures the placeholder.
    /// @param placeholder Null-terminated text for an empty selection.
    /// @param options Use the same style as the Select being measured.
    /// @return A positive style width or the label width including insets and any status dot,
    ///     in logical pixels before clipping to available space.
    [[nodiscard]] float SelectTriggerWidth(
        Options choices,
        int selected,
        const char* placeholder = "Select an option",
        const SelectOptions& options = {}
    );

    /// Open the list with a click, Space, Enter or Down. Navigate with arrows or type a prefix of the
    /// label or description. Confirm with Enter or dismiss with Escape. Use the wheel or edge arrows
    /// to scroll long lists.
    ///
    /// @param id Stable ID for the select control, unique in the current ImGui ID scope.
    /// @param choices Borrowed options in display order, with unique IDs.
    /// @param[in,out] selected Zero-based index into choices, or -1 for no selection.
    /// @param placeholder Null-terminated text for an empty selection. Also labels the optional clear row.
    /// @param width Trigger width in logical pixels. Zero fills the row unless fitContent is enabled.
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

    /// Label layout and picker settings for a responsive select field.
    struct SelectFieldOptions {
        /// Borrowed UTF-8 helper text that wraps below the title.
        std::string_view description{};

        /// Null-terminated text shown for an empty selection. Also labels the optional clear row.
        const char* placeholder = "Select an option";

        /// Minimum label column width in logical pixels before the trigger moves below the text.
        float minLabelWidth = 160;

        /// The trigger uses SelectTriggerWidth. The popup fits its contents by default.
        SelectOptions control{.fitPopup = true};

        /// Style the containing FormRow. Use control.style for the select itself.
        Style style{};
    };

    /// Draw a FormRow with a right-aligned select sized to its current value.
    ///
    /// @param id Stable ID for the field, unique in the current ImGui ID scope.
    /// @param title Visible UTF-8 label above the optional description.
    /// @param choices Borrowed options in display order, with unique IDs.
    /// @param[in,out] selected Zero-based index into choices, or -1 for no selection.
    /// @param options Label layout, trigger and popup settings.
    /// @return True only in the frame the selection changes.
    [[nodiscard]] bool SelectField(
        std::string_view id,
        std::string_view title,
        Options choices,
        int& selected,
        const SelectFieldOptions& options = {}
    );

} // namespace ImGida
