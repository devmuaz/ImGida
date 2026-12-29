#include <ImGida/ContextMenu.hpp>

inline bool MoreTools() {
    using namespace ImGida;
    bool activated = false;
    Submenu("More Tools", [&] {
        activated |= MenuItem("Save Page…");
        activated |= MenuItem("Create Shortcut…");
        activated |= MenuItem("Name Window…");
        MenuSeparator();
        activated |= MenuItem("Developer Tools");
        MenuSeparator();
        activated |= MenuItem("Delete", nullptr, true, nullptr, {.variant = MenuVariant::Destructive});
    });
    return activated;
}
