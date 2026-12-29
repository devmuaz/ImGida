#include <ImGida/Separator.hpp>
#include <ImGida/Theme.hpp>

void SeparatorMenu(const ImGida::Theme& theme, float scale) {
    auto item = [&](const char* title, const char* description) {
        ImGui::BeginGroup();
        ImGui::PushFont(theme.mediumFont, 0);
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(title);
        ImGui::PopFont();
        ImGui::PushFont(nullptr, 12);
        ImGui::TextColored(theme.mutedText, "%s", description);
        ImGui::PopFont();
        ImGui::EndGroup();
    };
    auto divider = [] {
        ImGui::SameLine();
        ImGida::Separator(ImGida::Orientation::Vertical, 40);
        ImGui::SameLine();
    };

    const float gap = ImGui::GetWindowWidth() < 400 * scale ? 8 : 16;
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {gap * scale, 4 * scale});
    ImGui::PushStyleVarY(ImGuiStyleVar_FramePadding, 3 * scale);
    item("Settings", "Manage preferences");
    divider();
    item("Account", "Profile & security");
    divider();
    item("Help", "Support & docs");
    ImGui::PopStyleVar(2);
}
