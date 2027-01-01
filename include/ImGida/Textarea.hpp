#pragma once

#include <ImGida/Input.hpp>

#include <cstddef>
#include <optional>

namespace ImGida {

    /// A half-open UTF-8 byte range in the displayed text.
    struct TextRange {
        /// Byte offset of the first character in the range.
        std::size_t begin = 0;

        /// Byte offset just past the last character. An end before begin gives an empty range.
        std::size_t end = 0;
    };

    /// Scroll request for a read-only output area.
    enum class TextScroll {
        /// Leave scrolling under user control.
        Preserve,

        /// Show the first line.
        Top,

        /// Show the end of the text, for example after appending log entries.
        Bottom
    };

    /// Read-only, selectable output with the same appearance and wrapping as a Textarea.
    struct TextOutputOptions {
        /// Width in logical pixels. Zero fills the available row.
        float width = 0;

        /// Height in logical pixels. Zero fills the remaining vertical space.
        float height = 0;

        /// Minimum height in logical pixels, applied to both fixed and automatic heights.
        float minHeight = 64;

        /// Request scrolling on this frame, for example when new output arrives.
        TextScroll scroll = TextScroll::Preserve;

        /// Scroll to the start of this range instead of applying scroll. Offsets are clamped to the
        /// buffer and rounded back to UTF-8 character boundaries.
        std::optional<TextRange> reveal{};

        /// With reveal, request focus and select the range for copying. False preserves input focus.
        bool select = false;

        /// A zero borderWidth keeps the output borderless while focused and selectable.
        Style style{};
    };

    /// Show wrapped, selectable output. Pass scroll or reveal only on the frame of the request.
    /// The editor reapplies the request after it measures the content, then resumes normal scrolling.
    ///
    /// @param id Stable ID for the output, unique in the current ImGui ID scope.
    /// @param value Caller-owned UTF-8 text. The read-only editor borrows the buffer without editing it.
    /// @param options Size, scroll request, optional range selection and style.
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
