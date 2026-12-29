#include <ImGida/ToggleGroup.hpp>

void ToggleGroupOutline() {
    using namespace ImGida;
    constexpr Option calls[] = {{"all", "All"}, {"missed", "Missed"}};
    static int filter = 0;
    (void)ToggleGroup("calls", calls, filter, Orientation::Horizontal, {.variant = ToggleVariant::Outline});
}
