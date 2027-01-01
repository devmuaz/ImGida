#pragma once

#include <ImGida/Input.hpp>

#include <cstddef>
#include <optional>

namespace ImGida {

    /// A half-open UTF-8 byte range in the displayed text.
    struct TextRange {
        std::size_t begin = 0;
        std::size_t end = 0;
    };

    enum class TextScroll { Preserve, Top, Bottom };

    /// Read-only, selectable output with the same appearance and wrapping as a Textarea.
    struct TextOutputOptions {
        /// Zero fills the available width or remaining height. All dimensions are logical pixels.
        float width = 0;
        float height = 0;
        float minHeight = 64;
        /// Request scrolling on this frame, for example when new output arrives.
        TextScroll scroll = TextScroll::Preserve;
        /// Reveal a range without interrupting a focused search editor. Overrides scroll.
        std::optional<TextRange> reveal{};
        /// Focus the output and select the revealed text for copying.
        bool select = false;
        /// A zero borderWidth keeps the output borderless while focused and selectable.
        Style style{};
    };

    /// The native editor borrows the string buffer without copying or editing it. Pass scroll or
    /// reveal only on the frame of the request. Normal scrolling and selection resume afterwards.
    void TextOutput(std::string_view id, std::string& value, const TextOutputOptions& options = {});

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
