#include <ImGida/ContextMenu.hpp>

void ContextMenuRadio() {
    using namespace ImGida;
    static int person = 0, theme = 0;
    ContextMenuArea(
        "preferences", "Right click here",
        [&] {
            MenuLabel("People");
            (void)MenuRadioItem("Casey Nguyen", person, 0);
            (void)MenuRadioItem("Morgan Lee", person, 1);
            MenuSeparator();
            MenuLabel("Theme");
            (void)MenuRadioItem("Light", theme, 0);
            (void)MenuRadioItem("Dark", theme, 1);
            (void)MenuRadioItem("System", theme, 2);
        },
        {320, 180}, 144
    );
}
