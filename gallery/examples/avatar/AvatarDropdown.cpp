#include <ImGida/Avatar.hpp>
#include <ImGida/DropdownMenu.hpp>
#include "AvatarImages.hpp"

bool AvatarDropdown(const AvatarImages& images) {
    using namespace ImGida;
    bool activated = false;
    DropdownMenu(
        "account", [&](bool) { return AvatarButton("user", {"CN", images.caseyColor}); },
        [&] {
            activated |= MenuItem("Profile");
            activated |= MenuItem("Billing");
            activated |= MenuItem("Settings");
            MenuSeparator();
            activated |= MenuItem("Log out", nullptr, true, nullptr, {.variant = MenuVariant::Destructive});
        },
        {.width = 128, .align = PopoverAlign::Start}
    );
    return activated;
}
