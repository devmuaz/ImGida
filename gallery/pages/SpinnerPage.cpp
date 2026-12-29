#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "Pair a spinner with a status message and the payment amount.", Samples::SpinnerBasic,
             320},
            {"Customization", "Pass a static icon to Spinner to rotate it in place.", Samples::SpinnerCustom},
            {"Size", "Compare 12, 16, 24 and 32 logical pixels.", Samples::SpinnerSize},
            {"Button",
             "Use Busy to block repeated clicks. Set iconPosition to Trailing to move the spinner after the "
             "text.",
             Samples::SpinnerButton, 108},
            {"Badge", "Pass SpinnerIcon to a badge to show a background task in progress.",
             Samples::SpinnerBadge},
            {"Input Group", "Show progress beside the editor or in a separate row while validation runs.",
             Samples::SpinnerInputGroup, 448},
            {"Empty", "Cancel the simulated request, then choose Try again to restart it.",
             Samples::SpinnerEmpty, 288},
        };

        constexpr Parameter parameters[] = {
            {"diameter", "float", "16", "Square size in logical pixels. The theme scale applies once."},
            {"icon", "Icon", "LoaderCircle", "Static glyph to rotate. A null icon takes no space."},
        };
    } // namespace

    void DrawSpinnerPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Spinner",
            "Show that work is in progress when the completion time is unknown.",
            examples,
            "namespace ImGida {\n"
            "    void Spinner(float diameter = 16.0f);\n"
            "    void Spinner(float diameter, Icon icon);\n"
            "}",
            "Spinner has no keyboard stop. Render it while a task is running. Use SpinnerIcon in icon slots.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
