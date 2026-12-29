#include "Fruits.hpp"

void SelectBasic() {
    static int fruit = -1;
    (void)ImGida::Select("fruit", fruits, fruit, "Select a fruit", 192, {.clearable = true});
}
