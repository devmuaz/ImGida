#include <ImGida/DropdownMenu.hpp>

bool DropdownMenuSubmenu() {
    using namespace ImGida;
    bool activated = false;
    DropdownMenu(
        "team", "Open",
        [&] {
            activated |= MenuItem("Team");
            Submenu("Invite users", [&] {
                activated |= MenuItem("Email");
                activated |= MenuItem("Message");
                Submenu("More options", [&] {
                    activated |= MenuItem("Calendly");
                    activated |= MenuItem("Slack");
                    MenuSeparator();
                    activated |= MenuItem("Webhook");
                });
                MenuSeparator();
                activated |= MenuItem("Advanced…");
            });
            activated |= MenuItem("New Team", "⌘+T");
        },
        128
    );
    return activated;
}
