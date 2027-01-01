#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "", Samples::ButtonGrouped},
            {"Orientation", "Use Orientation::Vertical to stack related actions.",
             Samples::ButtonGroupOrientation},
            {"Size", "Choose a size for each group of buttons.", Samples::ButtonGroupSize},
            {"Nested", "Use SameLine to leave a gap between groups.", Samples::ButtonGroupNested, 252},
            {"Separator", "Set separator to divide filled buttons. Outline buttons already share a border.",
             Samples::ButtonGroupSeparator},
            {"Split", "Pair a primary action with a separate icon button.", Samples::ButtonGroupSplit},
            {"Input", "Join an input to its search button.", Samples::ButtonGroupInput},
            {"Input Group", "Pair a round attachment button with a pill-shaped input group.",
             Samples::ButtonGroupInputGroup, 255},
            {"Dropdown Menu", "Use a dropdown for secondary actions next to Follow.",
             Samples::ButtonGroupDropdown},
            {"Select", "Choose the currency separately from the amount.", Samples::ButtonGroupSelect},
            {"Popover", "Open a popover to edit the task description.", Samples::ButtonGroupPopover},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID for the group."},
            {"actions", "Options", "Required",
             "Actions with IDs, labels and optional icons or disabled states."},
            {"orientation", "Orientation", "Horizontal", "Use Vertical to stack actions."},
            {"variant", "ButtonVariant", "Outline", "Surface shared by all actions."},
            {"size", "optional<Size>", "Theme::controlSize",
             "Height of each action, including square icon buttons."},
            {"separator", "bool", "false", "Divide adjacent filled buttons."},
            {"more", "Content", "Optional", "Add a right-aligned ellipsis menu to an action group."},
            {"controls", "List of Content", "Alternative",
             "Submit one standard-height control in each slot."},
        };
    } // namespace

    void DrawButtonGroupPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Button Group",
            "Group related buttons and controls with shared borders.",
            examples,
            "namespace ImGida {\n"
            "    int ButtonGroup(std::string_view id, Options actions, "
            "Orientation orientation = Orientation::Horizontal, "
            "ButtonVariant variant = ButtonVariant::Outline);\n"
            "    int ButtonGroup(std::string_view id, Options actions, const ButtonGroupOptions& options);\n"
            "    int ButtonGroup(std::string_view id, Options actions, const Content& more);\n"
            "    void ButtonGroup(std::string_view id, std::initializer_list<Content> controls);\n"
            "}",
            "Click or press Space or Enter to activate a focused action. The action overloads return its "
            "index "
            "or -1. "
            "In mixed groups, handle each control inside its own slot.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
