#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "", Samples::TextareaBasic, 320},
            {"Field", "Click the label to focus the editor. Place a short hint above the text.",
             Samples::TextareaField, 320},
            {"Disabled", "Disable both the field and its editor to dim the label and prevent changes.",
             Samples::TextareaDisabled, 320},
            {"Invalid", "Enter a message to clear the validation error.", Samples::TextareaInvalid, 320},
            {"Button", "Pair a textarea with a full-width submit button.", Samples::TextareaButton, 320},
            {"Read-only output", "Search the output and press Enter to select a match for copying.",
             Samples::TextareaOutput, 320},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID within the current ImGui scope."},
            {"value", "std::string&", "Required", "Caller-owned UTF-8 text."},
            {"placeholder", "const char*", "Empty", "Hint shown while the editor is empty."},
            {"width", "float", "0", "Logical pixels. Zero fills the available width."},
            {"disabled", "bool", "false", "Prevent editing, focus and resizing."},
            {"readOnly", "bool", "false", "Allow selection and copying without editing."},
            {"invalid", "bool", "false", "Keep the validation border even while focused."},
            {"height", "float", "64", "Fixed height in logical pixels."},
            {"resize.height", "float&", "Required", "Caller-owned height for the resizable overload."},
            {"resize.minHeight", "float", "64", "Minimum height with room for a line and the grip."},
            {"resize.maxHeight", "float", "0", "Maximum height. Zero removes the upper limit."},
            {"scroll", "TextScroll", "Preserve", "Send Top or Bottom to move the output on this frame."},
            {"reveal", "optional<TextRange>", "{}", "Reveal a half-open UTF-8 byte range in the output."},
            {"select", "bool", "false", "Focus the output and select the revealed range."},
        };
    } // namespace

    void DrawTextareaPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Textarea",
            "Edit multiline text. Drag the lower-right corner to resize.",
            examples,
            "namespace ImGida {\n"
            "    bool Textarea(std::string_view id, std::string& value, "
            "const InputOptions& options = {}, float height = 64);\n"
            "    bool Textarea(std::string_view id, std::string& value, "
            "const InputOptions& options, TextareaResize resize);\n"
            "    void TextOutput(std::string_view id, std::string& value, const TextOutputOptions& options = "
            "{});\n"
            "}",
            "Enter starts a new line. Tab moves to the next control. Long lines wrap. "
            "Textarea returns true only when the text changes. Password masking applies to Input only.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
