#include <ImGida/Kbd.hpp>

void KbdGroupExample(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_FramePadding, 3 * scale);
    ImGui::AlignTextToFramePadding();
    ImGui::TextColored(theme.mutedText, "Use");
    ImGui::SameLine(0, 4 * scale);
    KbdGroup({"Ctrl + B", "Ctrl + K"});
    ImGui::SameLine(0, 4 * scale);
    ImGui::TextColored(theme.mutedText, "to open the command palette");
    ImGui::PopStyleVar();
}
