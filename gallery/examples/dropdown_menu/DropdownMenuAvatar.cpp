#include <ImGida/Avatar.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <Lucide/ImGui/BadgeCheck.hpp>
#include <Lucide/ImGui/Bell.hpp>
#include <Lucide/ImGui/CreditCard.hpp>
#include <Lucide/ImGui/LogOut.hpp>
#include "../avatar/AvatarImages.hpp"

bool DropdownMenuAvatar(const AvatarImages& images) {
    using namespace ImGida;
    bool activated = false;
    DropdownMenu(
        "account", [&](bool) { return AvatarButton("user", {"CN", images.caseyColor}); },
        [&] {
            activated |= MenuItem("Account", nullptr, true, nullptr, {.icon = Lucide::ImGui::BadgeCheck});
            activated |= MenuItem("Billing", nullptr, true, nullptr, {.icon = Lucide::ImGui::CreditCard});
            activated |= MenuItem("Notifications", nullptr, true, nullptr, {.icon = Lucide::ImGui::Bell});
            MenuSeparator();
            activated |= MenuItem("Sign Out", nullptr, true, nullptr, {.icon = Lucide::ImGui::LogOut});
        },
        {.width = 128, .align = PopoverAlign::End}
    );
    return activated;
}
