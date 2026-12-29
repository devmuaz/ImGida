#include "Formatting.hpp"

void ToggleGroupDisabled() {
    using namespace ImGida;
    static std::uint8_t pressed[3]{};
    (void)ToggleGroup("format", formatting, pressed, Orientation::Horizontal, {.disabled = true});
}
