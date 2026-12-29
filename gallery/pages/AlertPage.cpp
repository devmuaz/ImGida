#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::AlertOverview, 448},
            {"Basic", "A basic alert with an icon, title, and description.", Samples::AlertBasic, 448},
            {"Destructive", "Use AlertVariant::Destructive to highlight an error.", Samples::AlertDestructive,
             448},
            {"Action", "Pass a button or another control to the action slot.", Samples::AlertAction, 448},
            {"Custom Colors", "Use a local ThemeScope to change the background, border, and title color.",
             Samples::AlertCustomColors, 448},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID for the alert and its controls."},
            {"title", "std::string_view", "Required", "Short heading in the medium font."},
            {"description", "std::string_view", "Required",
             "Wrapping message. Pass an empty string to omit it."},
            {"variant", "AlertVariant", "Default",
             "Destructive applies the error color to the icon and message."},
            {"action", "const Content&", "{}", "Optional trailing control, such as a small button."},
            {"icon", "const Content&", "{}", "Optional leading icon aligned with the first line."},
        };
    } // namespace

    void DrawAlertPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Alert",
            "Displays a callout for user attention.",
            examples,
            "namespace ImGida {\n"
            "    void Alert(std::string_view id, std::string_view title, "
            "std::string_view description, "
            "AlertVariant variant = AlertVariant::Default, "
            "const Content& action = {}, const Content& icon = {});\n"
            "}",
            "The alert fills the available width and grows with the message. Handle button activation "
            "inside the action callback.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
