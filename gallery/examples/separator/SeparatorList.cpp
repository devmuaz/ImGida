#include <ImGida/Separator.hpp>
#include <ImGida/Theme.hpp>

void SeparatorList(const ImGida::Theme& theme, float scale) {
    const float right = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x;
    auto row = [&](const char* name, const char* value) {
        ImGui::TextUnformatted(name);
        ImGui::SameLine();
        ImGui::SetCursorPosX(right - ImGui::CalcTextSize(value).x);
        ImGui::TextColored(theme.mutedText, "%s", value);
    };

    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 11 * scale);
    row("Item 1", "Value 1");
    ImGida::Separator();
    row("Item 2", "Value 2");
    ImGida::Separator();
    row("Item 3", "Value 3");
    ImGui::PopStyleVar();
}
