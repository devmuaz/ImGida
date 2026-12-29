#include "Sides.hpp"

void ToggleGroupSpacing() {
    using namespace ImGida;
    static int side = 0;
    (void)ToggleGroup(
        "sides", sides, side, Orientation::Horizontal,
        {
            .variant = ToggleVariant::Outline,
            .size = Size::Compact,
            .spacing = 8,
        }
    );
}
