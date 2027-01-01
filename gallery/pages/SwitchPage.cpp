#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "Click the track or its label to change a setting immediately.", Samples::SwitchBasic},
            {"Description", "Use SwitchField to place a switch beside a label and helper text.",
             Samples::SwitchDescription, 384},
            {"Choice Card",
             "Set card to true to make the entire field clickable. Each card has its own setting.",
             Samples::SwitchChoiceCard, 384},
            {"Disabled", "Set disabled to prevent changes and skip the switch during keyboard navigation.",
             Samples::SwitchDisabled},
            {"Invalid",
             "Use invalid to highlight a setting that needs attention. Accept the terms to clear the error.",
             Samples::SwitchInvalid, 384},
            {"Size", "The switch follows the theme size. Use Size::ExtraSmall for the smallest track.",
             Samples::SwitchSize, 160},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID unique in the current ImGui scope."},
            {"label", "std::string_view", "Required",
             "Clickable text. An empty label gives a standalone track."},
            {"on", "bool&", "Required", "Caller-owned setting. The thumb moves right when on."},
            {"size", "optional<Size>", "Theme::controlSize",
             "ExtraSmall, Compact, Standard, Large or Comfortable."},
            {"disabled", "bool", "false", "Dim the control and prevent activation."},
            {"invalid", "bool", "false", "Mark the label and track unless disabled."},
            {"description", "std::string_view", "Empty", "SwitchField helper text wraps below the label."},
            {"card", "bool", "false", "Make the full field clickable and tint it when selected."},
            {"width", "float", "384", "Field width in logical pixels. Zero fills the available space."},
            {"control", "ToggleOptions", "{}", "Size, disabled and invalid settings for SwitchField."},
            {"fullRow", "bool", "false", "Include the description in the hit area without requiring a card."},
            {"render", "Renderer", "{}",
             "Replace the visible control while retaining input and focus handling."},
            {"style", "Style", "{}",
             "Override inherited properties for this instance, including supported interaction states."},
            {"wrapLabel", "bool", "false", "Fill the available width and grow vertically for long labels."},
        };
    } // namespace

    void DrawSwitchPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Switch",
            "Turn a setting on or off.",
            examples,
            "namespace ImGida {\n"
            "    bool Switch(std::string_view id, std::string_view label, "
            "bool& on, const ToggleOptions& options = {});\n"
            "    bool SwitchField(std::string_view id, std::string_view label, "
            "bool& on, const SwitchFieldOptions& options = {});\n"
            "}",
            "Both functions return true on change. Tab to a setting and press Space or Enter to toggle it.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
