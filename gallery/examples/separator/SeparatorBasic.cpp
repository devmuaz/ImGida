#include <ImGida/Field.hpp>
#include <ImGida/Separator.hpp>
#include <ImGida/Theme.hpp>

void SeparatorBasic(const ImGida::Theme& theme, float scale) {
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 6 * scale);
    ImGui::PushFont(theme.mediumFont, 0);
    ImGui::TextUnformatted("ImGida");
    ImGui::PopFont();
    ImGui::PopStyleVar();

    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 16 * scale);
    ImGida::FieldDescription("A C++20 UI kit for Dear ImGui");
    ImGida::Separator();
    ImGui::PopStyleVar();

    // Keep the same line spacing as the subtitle, using the normal text color.
    auto body = theme;
    body.mutedText = theme.text;
    const ImGida::ThemeScope scope(body, scale);
    ImGida::FieldDescription("Combine buttons, fields and menus with your own Dear ImGui widgets.");
}
