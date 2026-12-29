#include <ImGida/Progress.hpp>
#include "../Slider.hpp"

void ProgressControlled(const ImGida::Theme& theme, float scale) {
    static int percent = 50;
    // Handle input first so the bar reflects the drag in the same frame.
    ImGui::BeginGroup();
    const auto origin = ImGui::GetCursorScreenPos();
    ImGui::SetCursorScreenPos({origin.x, origin.y + 20 * scale});
    ExampleSlider("completion", percent, theme, scale);
    ImGui::SetCursorScreenPos({origin.x, origin.y + 8 * scale});
    ImGida::Progress(percent / 100.f);
    ImGui::EndGroup();
}
