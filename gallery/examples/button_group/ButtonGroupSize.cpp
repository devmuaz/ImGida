#include <ImGida/ButtonGroup.hpp>
#include <Lucide/ImGui/Plus.hpp>
#include <ImGida/Theme.hpp>

bool ButtonGroupSize(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    auto row = [](const char* label, Size size) {
        const Option actions[] = {
            {"size", label},
            {"button", "Button"},
            {"group", "Group"},
            {.id = "add", .label = "", .icon = Lucide::ImGui::Plus},
        };
        return ButtonGroup(label, actions, {.size = size}) >= 0;
    };

    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 32 * scale);
    bool clicked = row("Small", Size::Compact);
    clicked |= row("Default", Size::Standard);
    clicked |= row("Large", Size::Large);
    ImGui::PopStyleVar();
    return clicked;
}
