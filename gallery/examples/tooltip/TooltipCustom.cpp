#include <ImGida/Button.hpp>
#include <ImGida/Tooltip.hpp>

void TooltipCustom() {
    using namespace ImGida;
    (void)Button("draft", "Draft", {.variant = ButtonVariant::Outline});
    Tooltip(
        "Only you can see this draft.", {
                                            .side = TooltipSide::Bottom,
                                            .sideOffset = 8,
                                            .delay = 0,
                                            .padding = {12, 6},
                                            .radius = 10,
                                            .arrow = false,
                                            .colors = ColorPair{{.12f, .25f, .68f, 1}, {1, 1, 1, 1}},
                                        }
    );
}
