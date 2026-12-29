#include <ImGida/RadioGroup.hpp>

void RadioGroupBasic() {
    using namespace ImGida;
    constexpr Option sizes[] = {
        {"default", "Default"},
        {"comfortable", "Comfortable"},
        {"compact", "Compact"},
    };
    static int selected = 1;
    (void)RadioGroup("spacing", sizes, selected, Orientation::Vertical, {.spacing = 8, .labelGap = 12});
}
