#include <ImGida/Layout.hpp>
#include <ImGida/Progress.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Typography.hpp>

void ProgressHistory(const ImGida::Theme& theme, float) {
    constexpr float samples[] = {20, 26, 24, 32, 40, 28, 34, 36, 24, 30, 48, 74, 60, 65, 42, 45, 38, 52};
    const ImGida::ProgressSegment cpu[]{
        {38, theme.accent.resting.background}, {14, theme.mutedText}, {48, theme.border}};
    ImGida::Stack({.gap = 8}, [&] {
        ImGida::Property("CPU usage", "52%");
        ImGida::SegmentedProgress(cpu, {.height = 8});
        ImGida::Caption("38% user · 14% system · 48% idle");
        ImGida::Sparkline(samples, {.minimum = 0, .maximum = 100, .format = [](float value) {
                                        return std::to_string(static_cast<int>(value)) + "%";
                                    }});
    });
}
