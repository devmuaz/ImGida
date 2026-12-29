#include <ImGida/ContextMenu.hpp>
#include <ImGida/Theme.hpp>
#include <algorithm>

bool ContextMenuSides(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    bool activated = false;
    const auto actions = [&] {
        activated |= MenuItem("Back");
        activated |= MenuItem("Forward");
        activated |= MenuItem("Reload");
    };
    const float column = std::clamp((ImGui::GetContentRegionAvail().x / scale - 16) / 2, 1.f, 184.f);
    const auto area = [&](const char* label, ContextMenuSide side,
                          ContextMenuAlign align = ContextMenuAlign::Start) {
        ContextMenuArea(label, label, actions, {column, 104}, {.width = 144, .side = side, .align = align});
    };
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {16 * scale, 16 * scale});
    area("Right click (top)", ContextMenuSide::Top);
    ImGui::SameLine();
    area("Right click (right)", ContextMenuSide::Right, ContextMenuAlign::Center);
    area("Right click (bottom)", ContextMenuSide::Bottom);
    ImGui::SameLine();
    area("Right click (left)", ContextMenuSide::Left, ContextMenuAlign::Center);
    ImGui::PopStyleVar();
    return activated;
}
