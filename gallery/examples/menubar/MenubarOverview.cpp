#include <ImGida/Menubar.hpp>

bool MenubarOverview() {
    using namespace ImGida;
    static bool bookmarks = false, fullUrls = true;
    static int profile = 1;
    bool activated = false;
    const MenuItemOptions inset{.inset = true};
    const MenuSection menus[] = {
        {"File",
         [&] {
             activated |= MenuItem("New Tab", "⌘T");
             activated |= MenuItem("New Window", "⌘N");
             (void)MenuItem("New Incognito Window", nullptr, false);
             MenuSeparator();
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
                 activated |= MenuItem("Search the web");
                 MenuSeparator();
                 activated |= MenuItem("Find…");
                 activated |= MenuItem("Find Next");
                 activated |= MenuItem("Find Previous");
             });
             MenuSeparator();
             activated |= MenuItem("Cut");
             activated |= MenuItem("Copy");
             activated |= MenuItem("Paste");
         }},
        {"View",
         [&] {
             activated |= MenuItem("Bookmarks Bar", nullptr, true, &bookmarks);
             activated |= MenuItem("Full URLs", nullptr, true, &fullUrls);
             MenuSeparator();
             activated |= MenuItem("Reload", "⌘R", true, nullptr, inset);
             (void)MenuItem("Force Reload", "⇧⌘R", false, nullptr, inset);
             MenuSeparator();
             activated |= MenuItem("Toggle Fullscreen", nullptr, true, nullptr, inset);
             MenuSeparator();
             activated |= MenuItem("Hide Sidebar", nullptr, true, nullptr, inset);
         },
         176},
        {"Profiles",
         [&] {
             activated |= MenuRadioItem("Casey", profile, 0);
             activated |= MenuRadioItem("Morgan", profile, 1);
             activated |= MenuRadioItem("Eli", profile, 2);
             MenuSeparator();
             activated |= MenuItem("Edit…", nullptr, true, nullptr, inset);
             MenuSeparator();
             activated |= MenuItem("Add Profile…", nullptr, true, nullptr, inset);
         }},
    };
    Menubar("browser", menus);
    return activated;
}
