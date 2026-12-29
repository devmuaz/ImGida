#include <ImGida/Button.hpp>
#include <ImGida/HoverCard.hpp>
#include <ImGida/Theme.hpp>

void HoverCardSides(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    auto example = [](const char* name, HoverCardSide side, const char* description) {
        (void)Button(name, name, {.variant = ButtonVariant::Outline});
        HoverCard(name, [&] { HoverCardContent("Hover Card", description); }, {.side = side});
    };
    example("Left", HoverCardSide::Left, "This hover card appears on the left side of the trigger.");
    ImGui::SameLine(0, 8 * scale);
    example("Top", HoverCardSide::Top, "This hover card appears on the top side of the trigger.");
    ImGui::SameLine(0, 8 * scale);
    example("Bottom", HoverCardSide::Bottom, "This hover card appears on the bottom side of the trigger.");
    ImGui::SameLine(0, 8 * scale);
    example("Right", HoverCardSide::Right, "This hover card appears on the right side of the trigger.");
}
