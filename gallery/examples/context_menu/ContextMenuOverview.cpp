#include "MoreTools.hpp"

bool ContextMenuOverview() {
    using namespace ImGida;
    static bool bookmarks = true, fullUrls = false;
    static int person = 0;
    bool activated = false;
    ContextMenuArea("browser", "Right click here", [&] {
        activated |= MenuItem("Back", "⌘[");
        (void)MenuItem("Forward", "⌘]", false);
        activated |= MenuItem("Reload", "⌘R");
        activated |= MoreTools();
        MenuSeparator();
        (void)MenuItem("Show Bookmarks", nullptr, true, &bookmarks);
        (void)MenuItem("Show Full URLs", nullptr, true, &fullUrls);
        MenuSeparator();
        MenuLabel("People");
        (void)MenuRadioItem("Casey Nguyen", person, 0);
        (void)MenuRadioItem("Morgan Lee", person, 1);
    });
    return activated;
}
