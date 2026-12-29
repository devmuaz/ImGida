#include <ImGida/Kbd.hpp>

void KbdOverview(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 20 * scale);
    KbdGroup({"⌘", "⇧", "⌥", "⌃"}, {.gap = 5});
    ImGui::PopStyleVar();

    constexpr std::string_view keys[] = {"Ctrl", "B"};
    const KbdGroupOptions style{.separator = "+"};
    const float offset = (ImGui::GetItemRectSize().x - KbdGroupWidth(keys, style) * scale) / 2;
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + offset);
    KbdGroup(keys, style);
}
