#include <Lucide/ImGui/FileCode2.hpp>
#include <ImGida/Theme.hpp>

static void CodeHeader(const ImGida::Theme& theme, float scale, ImFont* codeFont, int actions) {
    const float right = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x;
    ImGui::BeginGroup();
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 4 * scale);
    ImGida::DrawIcon(Lucide::ImGui::FileCode2, 16, theme.mutedText);
    ImGui::SameLine();
    ImGui::PushFont(codeFont, 14);
    ImGui::TextColored(theme.mutedText, "main.cpp");
    ImGui::PopFont();
    ImGui::EndGroup();
    // Match the 8-pixel top inset for the last 24-pixel toolbar button.
    const float toolbarWidth = 24 * actions + 8 * (actions - 1);
    ImGui::SameLine(right + (2 - toolbarWidth) * scale);
}
