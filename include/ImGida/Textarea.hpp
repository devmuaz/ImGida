#pragma once

#include <ImGida/Input.hpp>

namespace ImGida {

    /// Vertical resize settings in logical pixels. Keep the referenced height alive across frames.
    struct TextareaResize {
        /// Caller-owned height. Dragging the lower-right grip updates this value.
        float& height;

        /// Minimum height. The editor also reserves enough room for a line, padding and the grip.
        float minHeight = 64;

        /// Maximum height, raised to the minimum if necessary. Zero removes the upper limit.
        float maxHeight = 0;
    };

    /// Edit multiline text with wrapping and vertical scrolling. Click or Tab to focus, press Enter for a new
    /// line and Tab to leave.
    ///
    /// @param id Stable ID for the multiline editor, unique in the current ImGui ID scope.
    /// @param[in,out] value Caller-owned UTF-8 text to edit. Preserve it across frames.
    /// @param options Hint, width, validation and editing rules. Multiline editors ignore password masking.
    /// @param height Fixed height in logical pixels, with a minimum of one logical pixel.
    /// @return True in a frame where the editor changes the text.
    [[nodiscard]] bool Textarea(
        std::string_view id,
        std::string& value,
        const InputOptions& options = {},
        float height = 64.0f
    );

    /// Edit multiline text with a vertical resize grip. Read-only editors remain selectable and resizable.
    /// Disabling the editor also disables resizing.
    ///
    /// @param id Stable ID for the multiline editor, unique in the current ImGui ID scope.
    /// @param[in,out] value Caller-owned UTF-8 text to edit. Preserve it across frames.
    /// @param options Hint, width, validation and editing rules. Multiline editors ignore password masking.
    /// @param resize Reference to the current height and bounds for dragging.
    /// @return True on a text edit. Resizing alone returns false.
    [[nodiscard]] bool Textarea(
        std::string_view id,
        std::string& value,
        const InputOptions& options,
        TextareaResize resize
    );

} // namespace ImGida
