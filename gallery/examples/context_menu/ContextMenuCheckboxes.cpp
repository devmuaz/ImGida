#include <ImGida/ContextMenu.hpp>

void ContextMenuCheckboxes() {
    using namespace ImGida;
    static bool bookmarks = true, fullUrls = false, developerTools = true;
    ContextMenuArea("view", "Right click here", [&] {
        (void)MenuItem("Show Bookmarks Bar", nullptr, true, &bookmarks);
        (void)MenuItem("Show Full URLs", nullptr, true, &fullUrls);
        (void)MenuItem("Show Developer Tools", nullptr, true, &developerTools);
    });
}
