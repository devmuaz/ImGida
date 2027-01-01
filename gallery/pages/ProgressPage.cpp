#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::ProgressOverview, 335},
            {"Label", "Pass a label to show the task name and percentage above the track.",
             Samples::ProgressLabel, 384},
            {"Controlled", "Drag the slider or use the arrow keys to change the progress.",
             Samples::ProgressControlled, 384},
            {"History",
             "The bar splits CPU time into user, system and idle time. Hover over the chart to inspect a "
             "sample.",
             Samples::ProgressHistory, 384},
        };

        constexpr Parameter parameters[] = {
            {"value", "float", "Required", "Completed fraction, clamped to the range 0 to 1."},
            {"label", "std::string_view", "{}", "A nonempty label adds a caption and a percentage."},
            {"width", "float", "0", "Width in logical pixels. Zero fills the available space."},
            {"id", "std::string_view", "Optional",
             "Use the ID overload for smooth changes. Keep the ID stable across frames."},
            {"segments", "span<const ProgressSegment>", "Required for SegmentedProgress",
             "Give each segment a positive weight and a color. Only finite weights contribute."},
            {"style", "Style", "{}",
             "Set the segmented track's width, height, corner radius or empty background."},
            {"labels", "span<const string_view>", "Required for Steps",
             "Ordered stage names. They appear in tooltips when the row is narrow."},
            {"current", "int", "Required for Steps",
             "Zero-based active stage. Pass the stage count to mark all complete."},
            {"completedIcon", "Icon", "nullptr", "Replace the check mark on completed stages."},
            {"samples", "span<const float>", "Required",
             "Sparkline history ordered from oldest to newest. Nonfinite values leave gaps."},
            {"minimum, maximum", "optional<float>", "Auto",
             "Clamp the history to a fixed range or fit the finite values."},
            {"format", "function", "{}",
             "Format the sample in the tooltip. Set showTooltip to false to hide it."},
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
            "    struct ProgressSegment { double value; Color color; };\n"
            "    void SegmentedProgress(std::span<const ProgressSegment> segments, const Style& style = "
            "{});\n"
            "    void Steps(std::string_view id, std::span<const std::string_view> labels, int current, "
            "const StepsOptions& options = {});\n"
            "    void Sparkline(std::span<const float> samples, const SparklineOptions& options = {});\n"
            "}",
            "Pass a fraction to Progress or a set of weights to SegmentedProgress. The segments divide "
            "the track proportionally. An empty total shows a neutral track.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
