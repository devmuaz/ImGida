#include <ImGida/DropdownMenu.hpp>

void DropdownMenuRadioGroup() {
    using namespace ImGida;
    static int position = 1;
    DropdownMenu(
        "panel", "Open",
        [&] {
            MenuLabel("Panel Position");
            (void)MenuRadioItem("Top", position, 0);
            (void)MenuRadioItem("Bottom", position, 1);
            (void)MenuRadioItem("Right", position, 2);
        },
        128
    );
}
