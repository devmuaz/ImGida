#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>
#include <initializer_list>

namespace ImGida {

    /// Layout, availability and validation messages around a field control.
    struct FieldOptions {
        /// Helper text below the control by default.
        std::string_view description{};

        /// Message below the field in the destructive color, independent of the invalid flag.
        std::string_view error{};

        /// Disable the label and all controls drawn in the slot.
        bool disabled = false;

        /// Place the label above the control for vertical layout or beside it for horizontal layout.
        Orientation orientation = Orientation::Vertical;

        /// Append a destructive-colored asterisk to a nonempty label. The host checks the value.
        bool required = false;

        /// Highlight the label. Set the editor's own invalid flag to highlight its border.
        bool invalid = false;

        /// In vertical layout, move the description between the label and the control.
        bool descriptionAbove = false;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Draw a label and control together. Clicking the label requests focus for the next focusable item in
    /// the slot. The host manages the value and validation.
    ///
    /// @param id Stable ID for the field, unique in the current ImGui ID scope.
    /// @param label Visible label. Leave empty to omit it.
    /// @param control Draw the editor and handle changes synchronously inside the field scope.
    /// @param options Layout, help text, availability and validation settings.
    void Field(
        std::string_view id,
        std::string_view label,
        const Content& control,
        const FieldOptions& options = {}
    );

    /// Draw muted, wrapping helper text at the cursor. It has no interaction of its own.
    ///
    /// @param text Literal UTF-8 helper text.
    /// @param width Wrap width in logical pixels. Zero uses the available width.
    void FieldDescription(std::string_view text, float width = 0);

    /// Stack fields, separators and actions under one ID without adding a keyboard stop.
    ///
    /// @param id Stable ID for the field group, unique in the current ImGui ID scope.
    /// @param fields Draw the contents in display order.
    /// @param gap Vertical gap between items in logical pixels.
    void FieldGroup(std::string_view id, const Content& fields, float gap = 20);

    /// One field in a responsive row. Text and callback captures must remain valid for the call.
    struct FieldColumn {
        /// Stable field ID unique within the row.
        std::string_view id;

        /// Visible text, or an empty string for a control without a label.
        std::string_view label;

        /// Draw the control within its column and handle any changes.
        Content control;

        /// Layout, availability and validation settings for this field.
        FieldOptions options{};
    };

    /// Give each field an equal column. Stack the fields in source order if the available width cannot fit
    /// all columns and their gaps.
    ///
    /// @param id Stable ID for the field row, unique in the current ImGui ID scope.
    /// @param fields Fields and their callbacks in display order.
    /// @param gap Gap in logical pixels between columns or stacked fields.
    /// @param minWidth Minimum width per column in logical pixels before the row stacks.
    void FieldRow(
        std::string_view id,
        std::initializer_list<FieldColumn> fields,
        float gap = 16,
        float minWidth = 96
    );

    /// Draw a group of fields with an optional heading and description. Fields use a vertical gap of 20
    /// logical pixels. The legend uses the theme's heading font at its own size. A StyleScope for
    /// Component::Field can override the font.
    ///
    /// @param id Stable ID for the field set, unique in the current ImGui ID scope.
    /// @param legend Heading above the fields. Leave empty to omit it.
    /// @param fields Draw the fields and handle their changes inside this callback.
    /// @param description Optional helper text before the fields.
    void FieldSet(
        std::string_view id,
        std::string_view legend,
        const Content& fields,
        std::string_view description = {}
    );

} // namespace ImGida
