#include <ImGida/Menubar.hpp>

bool MenubarCheckbox() {
    using namespace ImGida;
    static bool bookmarks = false, fullUrls = true;
    static bool strike = true, code = true, superscript = false;
    bool activated = false;
    const MenuSection menus[] = {
        {"View",
         [&] {
             activated |= MenuItem("Always Show Bookmarks Bar", nullptr, true, &bookmarks);
             activated |= MenuItem("Always Show Full URLs", nullptr, true, &fullUrls);
             MenuSeparator();
             activated |= MenuItem("Reload", "⌘R", true, nullptr, {.inset = true});
             (void)MenuItem("Force Reload", "⇧⌘R", false, nullptr, {.inset = true});
         },
         256},
        {"Format",
         [&] {
             activated |= MenuItem("Strikethrough", nullptr, true, &strike);
             activated |= MenuItem("Code", nullptr, true, &code);
             activated |= MenuItem("Superscript", nullptr, true, &superscript);
         }},
    };
    Menubar("formatting", menus);
    return activated;
}
