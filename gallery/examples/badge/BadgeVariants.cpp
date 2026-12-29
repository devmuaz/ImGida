#include <ImGida/Badge.hpp>

void BadgeVariants() {
    using namespace ImGida;
    Badge("Default");
    ImGui::SameLine();
    Badge("Secondary", ButtonVariant::Secondary);
    ImGui::SameLine();
    Badge("Destructive", ButtonVariant::Destructive);
    if (ImGui::GetWindowWidth() >= 30 * ImGui::GetFontSize())
        ImGui::SameLine();
    Badge("Outline", ButtonVariant::Outline);
    ImGui::SameLine();
    Badge("Ghost", ButtonVariant::Ghost);
}
