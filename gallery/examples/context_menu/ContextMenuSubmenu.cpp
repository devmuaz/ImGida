#include "MoreTools.hpp"

bool ContextMenuSubmenu() {
    using namespace ImGida;
    bool activated = false;
    ContextMenuArea(
        "tools", "Right click here",
        [&] {
            activated |= MenuItem("Copy", "⌘C");
            activated |= MenuItem("Cut", "⌘X");
            activated |= MoreTools();
        },
        {320, 180}, 144
    );
    return activated;
}
