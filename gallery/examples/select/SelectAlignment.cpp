#include <ImGida/Field.hpp>
#include <ImGida/Switch.hpp>
#include "Fruits.hpp"

void SelectAlignment() {
    using namespace ImGida;
    static bool align = true;
    static int fruit = 1;
    FieldGroup("alignment", [] {
        (void)SwitchField(
            "align", "Align Item", align,
            {
                .description = "Toggle to align the item with the trigger.",
                .width = 0,
            }
        );
        (void)Select("fruit", fruits, fruit, "Select a fruit", 0, {.alignSelected = align});
    });
}
