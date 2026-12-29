#include <ImGida/Theme.hpp>
#include "Sides.hpp"

void ToggleGroupSize(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    static int small = 0, standard = 0;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 16 * scale);
    (void)ToggleGroup(
        "small", sides, small, Orientation::Horizontal,
        {.variant = ToggleVariant::Outline, .size = Size::Compact}
    );
    (void)ToggleGroup(
        "standard", sides, standard, Orientation::Horizontal, {.variant = ToggleVariant::Outline}
    );
    ImGui::PopStyleVar();
}
