#include "Fruits.hpp"

void SelectDisabled() {
    static int fruit = -1;
    (void)ImGida::Select("fruit", fruits, fruit, "Select a fruit", 192, {.disabled = true});
}
