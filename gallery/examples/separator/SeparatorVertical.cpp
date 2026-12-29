#include <ImGida/Separator.hpp>
#include <ImGida/Theme.hpp>

void SeparatorVertical(const ImGida::Theme&, float scale) {
    ImGui::PushStyleVarX(ImGuiStyleVar_ItemSpacing, 16 * scale);
    ImGui::PushStyleVarY(ImGuiStyleVar_FramePadding, 3 * scale);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Blog");
    for (const char* item : {"Docs", "Source"}) {
        ImGui::SameLine();
        ImGida::Separator(ImGida::Orientation::Vertical, 20);
        ImGui::SameLine();
        ImGui::TextUnformatted(item);
    }
    ImGui::PopStyleVar(2);
}
