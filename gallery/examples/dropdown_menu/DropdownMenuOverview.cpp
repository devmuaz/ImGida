#include <ImGida/DropdownMenu.hpp>

bool DropdownMenuOverview() {
    using namespace ImGida;
    bool activated = false;
    DropdownMenu("account", "Open", [&] {
        MenuLabel("My Account");
        activated |= MenuItem("Profile", "⇧⌘P");
        activated |= MenuItem("Billing", "⌘B");
        activated |= MenuItem("Settings", "⌘S");
        MenuSeparator();
        activated |= MenuItem("Team");
        Submenu("Invite users", [&] {
            activated |= MenuItem("Email");
            activated |= MenuItem("Message");
            MenuSeparator();
            activated |= MenuItem("More…");
        });
        activated |= MenuItem("New Team", "⌘+T");
        MenuSeparator();
        activated |= MenuItem("GitHub");
        activated |= MenuItem("Support");
        (void)MenuItem("API", nullptr, false);
        MenuSeparator();
        activated |= MenuItem("Log out", "⇧⌘Q");
    });
    return activated;
}
