#include <ImGida/DropdownMenu.hpp>

bool DropdownMenuBasic() {
    using namespace ImGida;
    bool activated = false;
    DropdownMenu(
        "account", "Open",
        [&] {
            MenuLabel("My Account");
            activated |= MenuItem("Profile");
            activated |= MenuItem("Billing");
            activated |= MenuItem("Settings");
            MenuSeparator();
            activated |= MenuItem("GitHub");
            activated |= MenuItem("Support");
            (void)MenuItem("API", nullptr, false);
        },
        128
    );
    return activated;
}
