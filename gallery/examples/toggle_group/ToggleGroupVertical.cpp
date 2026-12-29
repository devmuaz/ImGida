#include "Formatting.hpp"

void ToggleGroupVertical() {
    using namespace ImGida;
    static std::uint8_t pressed[] = {1, 1, 0};
    (void)ToggleGroup("format", formatting, pressed, Orientation::Vertical, {.spacing = 4});
}
