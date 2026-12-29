#include <ImGida/Input.hpp>
#include <ImGida/Label.hpp>
#include <ImGida/Theme.hpp>
#include <imgui.h>

void LabelRequired(const ImGida::Theme& theme, float scale) {
    static std::string name = "Design studio";
    const bool focus = ImGida::Label("Workspace name");
    ImGui::SameLine(0, 4 * scale);
    ImGui::TextColored(theme.destructive, "*");
    if (focus)
        ImGui::SetKeyboardFocusHere();
    (void)ImGida::Input("workspace", name, {.invalid = name.empty()});
    if (name.empty())
        ImGui::TextColored(theme.destructive, "Enter a workspace name.");
    else
        ImGui::TextColored(theme.mutedText, "Visible to everyone in this workspace.");
}
