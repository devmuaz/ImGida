#include <ImGida/Badge.hpp>
#include <ImGida/Theme.hpp>

void BadgeColors(const ImGida::Theme& base, float scale) {
    struct Pair {
        ImU32 fill, ink;
    };

    auto tag = [&](const char* label, Pair light, Pair dark) {
        const auto colors = base.canvas.x < 0.5f ? dark : light;
        auto theme = base;
        theme.accent.resting = {ImGui::ColorConvertU32ToFloat4(colors.fill),
                                ImGui::ColorConvertU32ToFloat4(colors.ink)};
        ImGida::ThemeScope scope(theme, scale);
        ImGida::Badge(label);
    };

    tag("Blue", {IM_COL32(239, 246, 255, 255), IM_COL32(20, 71, 230, 255)},
        {IM_COL32(22, 37, 86, 255), IM_COL32(142, 197, 255, 255)});
    ImGui::SameLine();
    tag("Green", {IM_COL32(240, 253, 244, 255), IM_COL32(0, 130, 54, 255)},
        {IM_COL32(3, 46, 21, 255), IM_COL32(123, 241, 168, 255)});
    ImGui::SameLine();
    tag("Sky", {IM_COL32(240, 249, 255, 255), IM_COL32(0, 105, 168, 255)},
        {IM_COL32(5, 47, 74, 255), IM_COL32(116, 212, 255, 255)});
    ImGui::SameLine();
    tag("Purple", {IM_COL32(250, 245, 255, 255), IM_COL32(130, 0, 219, 255)},
        {IM_COL32(60, 3, 102, 255), IM_COL32(218, 178, 255, 255)});
    ImGui::SameLine();
    tag("Red", {IM_COL32(254, 242, 242, 255), IM_COL32(193, 0, 7, 255)},
        {IM_COL32(70, 8, 9, 255), IM_COL32(255, 162, 162, 255)});
}
