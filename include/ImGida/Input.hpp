#pragma once

#include <ImGida/Style.hpp>

#include <functional>
#include <span>
#include <string>
#include <string_view>

namespace ImGida {

    /// Shared presentation and editing settings for text fields.
    struct InputOptions {
        /// Null-terminated UTF-8 hint displayed when the editor is empty.
        const char* placeholder = "";

        /// Width in logical pixels. Zero fills the available row.
        float width = 0.0f;

        /// Dim the editor and suppress editing and focus.
        bool disabled = false;

        /// Allow text selection and copying while preventing edits.
        bool readOnly = false;

        /// Highlight the border to show a validation error. The host validates the value.
        bool invalid = false;

        /// Mask single-line text and disable cut and copy. The caller's buffer retains the plain text.
        bool password = false;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};

        /// Called when Enter submits a focused single-line editor. Submission alone is not an edit.
        std::function<void()> onSubmit{};

        /// Return true to accept a typed or pasted Unicode code point. Existing text is left untouched.
        std::function<bool(char32_t)> filter{};
    };

    /// Edit a single line with Dear ImGui selection, undo, clipboard and input method support. Click or Tab
    /// to focus. Long lines scroll horizontally with the caret.
    ///
    /// @param id Stable ID for the editor, unique in the current ImGui ID scope.
    /// @param[in,out] value Caller-owned UTF-8 text to edit. Preserve it across frames.
    /// @param options Hint, width, validation appearance and editing rules.
    /// @return True in a frame where the editor changes the text.
    [[nodiscard]] bool Input(std::string_view id, std::string& value, const InputOptions& options = {});

    /// Edit a single line directly in fixed-capacity storage. The byte limit includes the terminating
    /// null byte. Typed and pasted text stops at a complete UTF-8 character when space runs out.
    ///
    /// @param id Stable ID for the editor, unique in the current ImGui ID scope.
    /// @param[in,out] buffer Caller-owned, null-terminated UTF-8 text. Pass a writable character array
    ///     or a span covering its full capacity. Empty or unterminated buffers skip the editor.
    /// @param options The same hint, width, validation and editing rules as the string overload.
    /// @return True only when the text changes. Submitting with Enter calls options.onSubmit separately.
    [[nodiscard]] bool Input(std::string_view id, std::span<char> buffer, const InputOptions& options = {});

    /// Presentation of the trigger for a host-provided file picker.
    struct FileInputOptions {
        /// Width in logical pixels. Zero fills the available row.
        float width = 0;

        /// Dim the trigger and suppress pointer and keyboard activation.
        bool disabled = false;

        /// Draw the validation border.
        bool invalid = false;

        /// Label for the leading action, drawn in the medium font.
        std::string_view buttonText = "Choose File";

        /// Text to display when the filename is empty.
        std::string_view placeholder = "No file chosen";

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Draw a file selection trigger. The host opens the picker and supplies the chosen name on the next
    /// frame. The control never accesses the file.
    ///
    /// @param id Stable ID for the file trigger, unique in the current ImGui ID scope.
    /// @param filename Display name to show. Hover a shortened name to read it in full.
    /// @param options Trigger labels, width, disabled state and validation appearance.
    /// @return True in the frame a pointer or keyboard action activates the control.
    [[nodiscard]] bool FileInput(
        std::string_view id,
        std::string_view filename,
        const FileInputOptions& options = {}
    );

} // namespace ImGida
