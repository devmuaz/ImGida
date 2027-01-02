#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr ExampleSection align{
            "Align", "Place add-ons before or after the editor, or stack them above and below it."};

        constexpr Example examples[] = {
            {"Basic", "Search the component names to update the result count.", Samples::InputGroupBasic, 320,
             416},
            {"inline-start", "Use leading for a prefix inside the input.", Samples::InputGroupInlineStart,
             384, 192, &align},
            {"inline-end", "Use trailing for a suffix. Click the eye to reveal or hide the password.",
             Samples::InputGroupInlineEnd, 384, 192, &align},
            {"block-start", "Use above to add a header to an input or textarea.",
             Samples::InputGroupBlockStart, 384, 416, &align},
            {"block-end", "Use below to add a footer to an input or textarea.", Samples::InputGroupBlockEnd,
             384, 416, &align},
            {"Icon", "", Samples::InputGroupIcon, 384, 320},
            {"Text", "", Samples::InputGroupText, 384, 320},
            {"Button", "Copy the full link, inspect the domain or submit a search.",
             Samples::InputGroupButton, 384, 288},
            {"Kbd", "Press Ctrl+K or Command+K to focus search.", Samples::InputGroupKbd, 384, 160},
            {"Dropdown", "", Samples::InputGroupDropdown, 384, 224},
            {"Spinner", "", Samples::InputGroupSpinner, 384, 320},
            {"Textarea", "Copy or reset the C++ snippet. Run records a click without executing the code.",
             Samples::InputGroupTextarea, 448, 384},
            {"Custom Input", "This custom editor grows as you type and scrolls after six lines.",
             Samples::InputGroupCustom, 384, 224},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable group ID. Each slot runs inside its group."},
            {"value", "std::string&", "Required", "Caller-owned UTF-8 text for the built-in editor."},
            {"options", "InputOptions", "{}",
             "Width, placeholder, read-only, disabled, invalid and password settings."},
            {"leading", "Content", "Empty", "Inline content on the left. Its width follows the content."},
            {"trailing", "Content", "Empty", "Inline content on the right."},
            {"above", "Content", "Empty", "Full-width header inside the border."},
            {"below", "Content", "Empty", "Full-width footer inside the border."},
            {"trailingWidth", "float", "80",
             "Reserved suffix width in logical pixels, capped at half the row."},
            {"multilineHeight", "float", "0",
             "Positive values set the multiline editor height in logical pixels."},
            {"focusEditor", "bool", "false", "Request editor focus for one frame."},
            {"addonInset", "float", "10",
             "Edge padding for inline add-ons. Use 5 for a 22-pixel button in a 32-pixel row."},
            {"trailingInset", "optional<float>", "addonInset",
             "Override just the right inset, e.g. 6 for a 20-pixel keycap."},
            {"editor", "InputGroupControl", "Optional",
             "Custom control in place of value. Return true on an edit."},
            {"copyIcon, copiedIcon", "Icon", "Built-in", "CopyField action and feedback icons."},
            {"copyLabel, copiedLabel", "std::string_view", "Copy, Copied", "CopyField button tooltips."},
        };
    } // namespace

    void DrawInputGroupPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Input Group",
            "Add icons, text, actions and helper content to an editor.",
            examples,
            "namespace ImGida {\n"
            "    bool InputGroup(std::string_view id, std::string& value, "
            "const InputOptions& options = {}, "
            "const Content& leading = {}, const Content& trailing = {});\n"
            "    bool InputGroup(std::string_view id, std::string& value, "
            "const InputOptions& options, const InputGroupSlots& slots);\n"
            "    bool InputGroup(std::string_view id, const InputGroupControl& editor, "
            "const InputOptions& options = {}, const InputGroupSlots& slots = {});\n"
            "    bool CopyField(std::string_view id, std::string_view value, "
            "const CopyFieldOptions& options = {});\n"
            "}",
            "InputGroup reports text edits. Handle actions inside their slots. "
            "For custom controls, submit the editor last so the shared border follows focus. "
            "CopyField returns true when its button copies the full read-only value.",
            parameters};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
