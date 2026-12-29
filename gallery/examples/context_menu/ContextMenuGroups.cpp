#include <ImGida/ContextMenu.hpp>

bool ContextMenuGroups() {
    using namespace ImGida;
    bool activated = false;
    ContextMenuArea(
        "editor", "Right click here",
        [&] {
            MenuLabel("File");
            activated |= MenuItem("New File", "⌘N");
            activated |= MenuItem("Open File", "⌘O");
            activated |= MenuItem("Save", "⌘S");
            MenuSeparator();
            MenuLabel("Edit");
            activated |= MenuItem("Undo", "⌘Z");
            activated |= MenuItem("Redo", "⇧⌘Z");
            MenuSeparator();
            activated |= MenuItem("Cut", "⌘X");
            activated |= MenuItem("Copy", "⌘C");
            activated |= MenuItem("Paste", "⌘V");
            MenuSeparator();
            activated |= MenuItem("Delete", "⌫", true, nullptr, {.variant = MenuVariant::Destructive});
        },
        {320, 180}, 144
    );
    return activated;
}
