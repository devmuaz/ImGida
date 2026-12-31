#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "Pair an outline button with an icon-only action.", Samples::ButtonUsage},
            {"Size", "Use the same size for a text button and its square icon button.", Samples::ButtonSizes},
            {"Default", "", Samples::ButtonDefault},
            {"Outline", "", Samples::ButtonOutline},
            {"Secondary", "", Samples::ButtonSecondary},
            {"Ghost", "", Samples::ButtonGhost},
            {"Destructive", "", Samples::ButtonDestructive},
            {"Link", "", Samples::ButtonLink},
            {"Icon", "Pass an empty label to make the icon button square.", Samples::ButtonIcon},
            {"With Icon", "Icons lead by default. Use IconPosition::Trailing to place one after the label.",
             Samples::ButtonWithIcon},
            {"Rounded", "Use Radius::Full for a pill or a circular icon button.", Samples::ButtonRounded},
            {"Spinner", "Busy blocks activation while the spinner runs. Reserve its space with SpinnerIcon.",
             Samples::ButtonSpinner},
            {"Button Group",
             "Join related actions with ButtonGroup. Open the ellipsis menu to change the message label.",
             Samples::ButtonGrouped},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Unique within the current ImGui ID scope."},
            {"label", "std::string_view", "Required", "Visible text. Leave empty for an icon-only action."},
            {"size", "Size", "Standard", "ExtraSmall, Compact, Standard, Large, Comfortable."},
            {"variant", "ButtonVariant", "Primary", "Primary, Secondary, Outline, Ghost, Destructive, Link."},
            {"state", "ButtonState", "Ready", "Ready, Disabled or Busy. Only Ready can activate."},
            {"width", "float", "0.0f", "Zero fits the content. Positive widths use logical pixels."},
            {"radius", "Radius or float", "Default", "Default, None, Small, Large, Full or a custom radius."},
            {"icon", "Icon", "nullptr", "An optional drawing callback, such as Lucide::ImGui::Download."},
            {"iconPosition", "IconPosition", "Leading", "Leading or Trailing relative to the label."},
            {"keys", "std::span", "{}", "Optional keycaps after the action label."},
            {"showDisabledIcon", "bool", "true", "Show the disabled indicator beside text."},
            {"content", "Renderer", "{}", "Paint custom content on the standard button frame."},
            {"render", "Renderer", "{}",
             "Replace the visible control while retaining input and focus handling."},
            {"style", "Style", "{}",
             "Override inherited properties for this instance, including supported interaction states."},
        };
    } // namespace

    void DrawButtonPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{"Button",
                                      "Trigger an action with a click, Space or Enter.",
                                      examples,
                                      "bool ImGida::Button(std::string_view id, std::string_view label, "
                                      "const ImGida::ButtonOptions& options = {});",
                                      "Returns true on the activation frame. Pass id and label directly. The "
                                      "remaining fields belong to ButtonOptions.",
                                      parameters,
                                      288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
