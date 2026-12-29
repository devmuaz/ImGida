#include <ImGida/ContextMenu.hpp>

bool ContextMenuShortcuts() {
    using namespace ImGida;
    bool activated = false;
    ContextMenuArea(
        "shortcuts", "Right click here",
        [&] {
            activated |= MenuItem("Back", "⌘[");
            (void)MenuItem("Forward", "⌘]", false);
            activated |= MenuItem("Reload", "⌘R");
            MenuSeparator();
            activated |= MenuItem("Save", "⌘S");
            activated |= MenuItem("Save As…", "⇧⌘S");
        },
        {320, 180}, 144
    );
    return activated;
}
