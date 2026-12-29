#include <ImGida/Input.hpp>
#include <ImGida/Label.hpp>
#include <ImGida/Theme.hpp>
#include <imgui.h>

void LabelOptional(const ImGida::Theme& theme, float) {
    static std::string company;
    const float width = ImGui::GetContentRegionAvail().x;
    const float hint = ImGui::CalcTextSize("Optional").x;
    const bool focus = ImGida::Label("Company");
    const float gap = width - ImGui::GetItemRectSize().x - hint;
    if (gap >= ImGui::GetStyle().ItemSpacing.x)
        ImGui::SameLine(0, gap);
    ImGui::TextColored(theme.mutedText, "Optional");
    if (focus)
        ImGui::SetKeyboardFocusHere();
    (void)ImGida::Input("company", company, {.placeholder = "Acme Inc."});
}
