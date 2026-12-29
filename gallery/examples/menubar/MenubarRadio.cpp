#include <ImGida/Menubar.hpp>

bool MenubarRadio() {
    using namespace ImGida;
    static int profile = 1, theme = 2;
    bool activated = false;
    const MenuSection menus[] = {
        {"Profiles",
         [&] {
             activated |= MenuRadioItem("Casey", profile, 0);
             activated |= MenuRadioItem("Morgan", profile, 1);
             activated |= MenuRadioItem("Eli", profile, 2);
             MenuSeparator();
             activated |= MenuItem("Edit…", nullptr, true, nullptr, {.inset = true});
             activated |= MenuItem("Add Profile…", nullptr, true, nullptr, {.inset = true});
         }},
        {"Theme",
         [&] {
             activated |= MenuRadioItem("Light", theme, 0);
             activated |= MenuRadioItem("Dark", theme, 1);
             activated |= MenuRadioItem("System", theme, 2);
         }},
    };
    Menubar("preferences", menus);
    return activated;
}
