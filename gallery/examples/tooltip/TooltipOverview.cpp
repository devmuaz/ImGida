#include <ImGida/Button.hpp>
#include <ImGida/Tooltip.hpp>

bool TooltipOverview() {
    using namespace ImGida;
    const bool pressed = Button("library", "Hover", {.variant = ButtonVariant::Outline});
    Tooltip("Add to library");
    return pressed;
}
