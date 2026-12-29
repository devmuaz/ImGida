#include <ImGida/Field.hpp>
#include "Fruits.hpp"

void SelectInvalid() {
    using namespace ImGida;
    static int fruit = -1;
    const bool missing = fruit < 0;
    Field(
        "fruit", "Fruit",
        [missing] {
            (void)Select(
                "value", fruits, fruit, "Select a fruit", 0, {.clearable = true, .invalid = missing}
            );
        },
        {.error = missing ? "Please select a fruit." : "", .invalid = missing}
    );
}
