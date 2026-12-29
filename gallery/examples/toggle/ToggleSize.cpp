#include <ImGida/Theme.hpp>
#include <ImGida/Toggle.hpp>

void ToggleSize(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static bool small = false, standard = false, large = false;
    const auto& metrics = theme.metrics;
    const float top = ImGui::GetCursorPosY();
    auto align = [&](float height) {
        ImGui::SetCursorPosY(top + (metrics.large.height - height) * scale / 2);
    };

    align(metrics.compact.height);
    (void)Toggle("small", "Small", small, ToggleVariant::Outline, {.size = Size::Compact});
    ImGui::SameLine();
    align(metrics.standard.height);
    (void)Toggle("default", "Default", standard, ToggleVariant::Outline);
    ImGui::SameLine();
    align(metrics.large.height);
    (void)Toggle("large", "Large", large, ToggleVariant::Outline, {.size = Size::Large});
}
