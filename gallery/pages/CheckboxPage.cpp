#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Invalid State",
             "Set invalid to highlight the box and label. Here, accepting the terms clears the error.",
             Samples::CheckboxInvalid},
            {"Basic",
             "Click the box or its label to toggle the value. Use Tab to focus it and Space to toggle it.",
             Samples::CheckboxBasic},
            {"Description", "Use FieldDescription to put helper text under the label.",
             Samples::CheckboxDescription},
            {"Disabled", "Set disabled to prevent changes and skip the checkbox during keyboard navigation.",
             Samples::CheckboxDisabled},
            {"Group", "Give each option its own ID and value so the checkboxes work independently.",
             Samples::CheckboxGroup},
            {"Table", "", Samples::CheckboxTable},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID unique in the current ImGui scope."},
            {"label", "std::string_view", "Required",
             "Clickable text. Pass an empty string for a box alone."},
            {"checked", "bool& or CheckState&", "Required",
             "Caller-owned value. Activating Indeterminate sets Checked."},
            {"size", "optional<Size>", "Theme::controlSize",
             "ExtraSmall, Compact, Standard, Large or Comfortable."},
            {"disabled", "bool", "false", "Suppress activation and dim the control."},
            {"invalid", "bool", "false", "Show a validation ring and error label unless disabled."},
            {"render", "Renderer", "{}",
             "Replace the visible control while retaining input and focus handling."},
            {"style", "Style", "{}",
             "Override inherited properties for this instance, including supported interaction states."},
            {"wrapLabel", "bool", "false", "Fill the available width and grow vertically for long labels."},
        };
    } // namespace

    void DrawCheckboxPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Checkbox",
            "Select one or more independent options.",
            examples,
            "namespace ImGida {\n"
            "    bool Checkbox(std::string_view id, std::string_view label, "
            "bool& checked, const ToggleOptions& options = {});\n"
            "    bool Checkbox(std::string_view id, std::string_view label, "
            "CheckState& checked, const ToggleOptions& options = {});\n"
            "}",
            "Returns true when activation changes the value. The last three parameters belong to "
            "ToggleOptions.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
