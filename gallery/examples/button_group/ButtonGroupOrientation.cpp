#include <ImGida/ButtonGroup.hpp>
#include <Lucide/ImGui/Minus.hpp>
#include <Lucide/ImGui/Plus.hpp>

bool ButtonGroupOrientation() {
    using namespace ImGida;
    constexpr Option zoom[] = {
        {.id = "in", .label = "", .icon = Lucide::ImGui::Plus},
        {.id = "out", .label = "", .icon = Lucide::ImGui::Minus},
    };
    return ButtonGroup("zoom", zoom, Orientation::Vertical) >= 0;
}
