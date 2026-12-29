#include <ImGida/Theme.hpp>

static float AddonTextWidth(const ImGida::Theme& theme, float scale, const char* label) {
    ImGui::PushFont(theme.mediumFont, 0);
    const float width = ImGui::CalcTextSize(label).x / scale;
    ImGui::PopFont();
    return width;
}

static void AddonText(const ImGida::Theme& theme, const char* label) {
    ImGui::PushFont(theme.mediumFont, 0);
    ImGui::TextColored(theme.mutedText, "%s", label);
    ImGui::PopFont();
}
