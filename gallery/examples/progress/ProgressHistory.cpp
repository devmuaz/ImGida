#include <ImGida/Layout.hpp>
#include <ImGida/Progress.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Typography.hpp>

void ProgressHistory(const ImGida::Theme&, float) {
    constexpr float samples[] = {20, 26, 24, 32, 40, 28, 34, 36, 24, 30, 48, 74, 60, 65, 42, 45, 38, 52};
    ImGida::Stack({.gap = 8}, [&] {
        ImGida::Property("CPU usage", "52%");
        ImGida::Sparkline(samples, {.minimum = 0, .maximum = 100, .format = [](float value) {
                                        return std::to_string(static_cast<int>(value)) + "%";
                                    }});
    });
}
