#pragma once

#include <ImGida/Input.hpp>
#include <ImGida/Composition.hpp>
#include <optional>

namespace ImGida {

    /// Draw a single-line editor and inline add-ons within one border. Click unused space to focus the
    /// editor. Handle add-on actions in their callbacks.
    ///
    /// @param id Stable ID for the input group, unique in the current ImGui ID scope.
    /// @param[in,out] value Caller-owned UTF-8 text to edit. Preserve it across frames.
    /// @param options Editor settings. Disabled applies to all slots. Read-only applies only to the editor.
    /// @param leading Optional callback to draw a prefix before the text.
    /// @param trailing Optional callback to draw a suffix after the text.
    /// @return True in a frame where the editor changes the text.
    [[nodiscard]] bool InputGroup(
        std::string_view id,
        std::string& value,
        const InputOptions& options = {},
        const Content& leading = {},
        const Content& trailing = {}
    );

    /// Add-ons and layout within a single input border. Callbacks run synchronously. Use distinct widget IDs
    /// inside the group.
    struct InputGroupSlots {
        /// Draw an optional inline prefix before the editor.
        Content leading{};

        /// Draw an optional inline suffix after the editor.
        Content trailing{};

        /// Draw a full-width row above the editor.
        Content above{};

        /// Draw a full-width row below the editor.
        Content below{};

        /// Space reserved for the suffix in logical pixels, capped at half the row.
        float trailingWidth = 80;

        /// Positive values request a block layout and set the editor height in logical pixels. Zero uses a
        /// single line.
        float multilineHeight = 0;

        /// Request focus for the editor this frame, for example after a shortcut.
        bool focusEditor = false;

        /// Edge padding in logical pixels on sides with inline add-ons.
        float addonInset = 10;

        /// Optional right padding in logical pixels that overrides addonInset for the suffix.
        std::optional<float> trailingInset{};
    };

    /// Compose an editor with inline and block add-ons. A positive multiline height enables wrapping,
    /// vertical scrolling and Enter for new lines. Password masking applies only to a single line.
    ///
    /// @param id Stable ID for the input group, unique in the current ImGui ID scope.
    /// @param[in,out] value Caller-owned UTF-8 text to edit. Preserve it across frames.
    /// @param options Editor settings. Disabled applies to all slots. Read-only applies only to the editor.
    /// @param slots Add-on callbacks, insets, editor height and focus request.
    /// @return True in a frame where the editor changes the text.
    [[nodiscard]] bool InputGroup(
        std::string_view id,
        std::string& value,
        const InputOptions& options,
        const InputGroupSlots& slots
    );

    /// Draw a custom editor synchronously. Submit one focusable ImGui item last so the group can track focus.
    ///
    /// - `size` gives the available width and requested height in screen pixels, already scaled.
    ///   The editor may adjust the height.
    /// - Return true when the editor changes its value.
    using InputGroupControl = std::function<bool(ImVec2 size)>;

    /// Draw a custom editor with a transparent frame inside the group border. The host owns its text, hint,
    /// editing rules and final height.
    ///
    /// @param id Stable ID for the input group, unique in the current ImGui ID scope.
    /// @param editor Callback that draws and updates the custom control.
    /// @param options Group width, disabled state and validation border. Other editor settings are up to the
    ///     callback.
    /// @param slots Inline and block add-ons, sizing and focus request.
    /// @return The editor callback's result, or false if the callback is empty.
    [[nodiscard]] bool InputGroup(
        std::string_view id,
        const InputGroupControl& editor,
        const InputOptions& options = {},
        const InputGroupSlots& slots = {}
    );

    /// Layout and feedback for a selectable value with an inline copy action.
    struct CopyFieldOptions {
        /// Total width in logical pixels. Zero fills the available row.
        float width = 0;

        /// Disable selection and the copy button.
        bool disabled = false;

        /// Override the built-in copy icon.
        Icon copyIcon = nullptr;

        /// Override the check mark shown briefly after copying.
        Icon copiedIcon = nullptr;

        /// Tooltip for the copy button.
        std::string_view copyLabel = "Copy";

        /// Tooltip shown during copy feedback.
        std::string_view copiedLabel = "Copied";

        /// Override the input group's theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Display read-only text in a single-line input group. Users can select part of the text or
    /// activate the trailing button to copy the full value, including text outside the visible area.
    /// An empty value or missing clipboard handler disables copying. Very narrow fields omit the button.
    /// Copy feedback lasts up to 1.5 seconds and clears when the displayed value changes.
    ///
    /// @param id Stable ID for the field, unique in the current ImGui ID scope.
    /// @param value Single-line UTF-8 text without embedded null bytes, borrowed for this call.
    /// @param options Width, disabled state, icons, tooltips and input group styling.
    /// @return True only when the button sends the value to Dear ImGui's clipboard handler.
    [[nodiscard]] bool CopyField(
        std::string_view id,
        std::string_view value,
        const CopyFieldOptions& options = {}
    );

} // namespace ImGida
