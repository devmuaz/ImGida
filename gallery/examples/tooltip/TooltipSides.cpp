#include <ImGida/Button.hpp>
#include <ImGida/Tooltip.hpp>

void TooltipSides(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    auto example = [](const char* name, TooltipSide side) {
        (void)Button(name, name, {.variant = ButtonVariant::Outline});
        Tooltip(name, {.side = side});
    };
    example("Left", TooltipSide::Left);
    ImGui::SameLine(0, 8 * scale);
    example("Top", TooltipSide::Top);
    ImGui::SameLine(0, 8 * scale);
    example("Bottom", TooltipSide::Bottom);
    ImGui::SameLine(0, 8 * scale);
    example("Right", TooltipSide::Right);
}
