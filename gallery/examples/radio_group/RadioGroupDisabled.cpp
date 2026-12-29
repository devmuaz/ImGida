#include <ImGida/RadioGroup.hpp>

void RadioGroupDisabled() {
    constexpr ImGida::Option choices[] = {
        {"disabled", "Disabled", true},
        {"second", "Option 2"},
        {"third", "Option 3"},
    };
    static int selected = 1;
    (void)ImGida::RadioGroup("choices", choices, selected);
}
