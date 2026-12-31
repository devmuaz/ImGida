#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::ProgressOverview, 335},
            {"Label", "Pass a label to show the task name and percentage above the track.",
             Samples::ProgressLabel, 384},
            {"Controlled", "Drag the slider or use the arrow keys to change the progress.",
             Samples::ProgressControlled, 384},
        };

        constexpr Parameter parameters[] = {
            {"value", "float", "Required", "Completed fraction, clamped to the range 0 to 1."},
            {"label", "std::string_view", "{}", "A nonempty label adds a caption and a percentage."},
            {"width", "float", "0", "Width in logical pixels. Zero fills the available space."},
            {"id", "std::string_view", "Optional",
             "Use the ID overload for smooth changes. Keep the ID stable across frames."},
        };
    } // namespace

    void DrawProgressPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Progress",
            "Show how much of a task is complete.",
            examples,
            "namespace ImGida {\n"
            "    void Progress(float value, std::string_view label = {}, float width = 0.0f);\n"
            "    void Progress(std::string_view id, float value, std::string_view label = {}, float width = "
            "0.0f);\n"
            "}",
            "Pass the current fraction each frame. The bar displays the value without taking keyboard focus.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
