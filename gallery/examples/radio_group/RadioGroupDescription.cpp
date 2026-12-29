#include <ImGida/RadioGroup.hpp>

void RadioGroupDescription() {
    using namespace ImGida;
    constexpr Option sizes[] = {
        {.id = "default", .label = "Default", .description = "Standard spacing for most use cases."},
        {.id = "comfortable", .label = "Comfortable", .description = "More space between elements."},
        {.id = "compact", .label = "Compact", .description = "Minimal spacing for dense layouts."},
    };
    static int selected = 1;
    (void)RadioGroup("spacing", sizes, selected, Orientation::Vertical, {.spacing = 8});
}
