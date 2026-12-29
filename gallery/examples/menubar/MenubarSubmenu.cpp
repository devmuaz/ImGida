#include <ImGida/Menubar.hpp>

bool MenubarSubmenu() {
    using namespace ImGida;
    bool activated = false;
    const MenuSection menus[] = {
        {"File",
         [&] {
             Submenu("Share", [&] {
                 activated |= MenuItem("Email link");
                 activated |= MenuItem("Messages");
                 activated |= MenuItem("Notes");
             });
             MenuSeparator();
             activated |= MenuItem("Print…", "⌘P");
         }},
        {"Edit",
         [&] {
             activated |= MenuItem("Undo", "⌘Z");
             activated |= MenuItem("Redo", "⇧⌘Z");
             MenuSeparator();
             Submenu("Find", [&] {
                 activated |= MenuItem("Find…");
                 activated |= MenuItem("Find Next");
                 activated |= MenuItem("Find Previous");
             });
             MenuSeparator();
             activated |= MenuItem("Cut");
             activated |= MenuItem("Copy");
             activated |= MenuItem("Paste");
         }},
    };
    Menubar("editor", menus);
    return activated;
}
