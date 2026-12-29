#include <ImGida/DropdownMenu.hpp>

bool DropdownMenuShortcuts() {
    using namespace ImGida;
    bool activated = false;
    DropdownMenu(
        "account", "Open",
        [&] {
            MenuLabel("My Account");
            activated |= MenuItem("Profile", "⇧⌘P");
            activated |= MenuItem("Billing", "⌘B");
            activated |= MenuItem("Settings", "⌘S");
            MenuSeparator();
            activated |= MenuItem("Log out", "⇧⌘Q");
        },
        128
    );
    return activated;
}
