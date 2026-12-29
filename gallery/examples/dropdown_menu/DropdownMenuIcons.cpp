#include <ImGida/DropdownMenu.hpp>
#include <Lucide/ImGui/CreditCard.hpp>
#include <Lucide/ImGui/LogOut.hpp>
#include <Lucide/ImGui/Settings.hpp>
#include <Lucide/ImGui/User.hpp>

bool DropdownMenuIcons() {
    using namespace ImGida;
    bool activated = false;
    DropdownMenu(
        "account", "Open",
        [&] {
            activated |= MenuItem("Profile", nullptr, true, nullptr, {.icon = Lucide::ImGui::User});
            activated |= MenuItem("Billing", nullptr, true, nullptr, {.icon = Lucide::ImGui::CreditCard});
            activated |= MenuItem("Settings", nullptr, true, nullptr, {.icon = Lucide::ImGui::Settings});
            MenuSeparator();
            activated |= MenuItem(
                "Log out", nullptr, true, nullptr,
                {.icon = Lucide::ImGui::LogOut, .variant = MenuVariant::Destructive}
            );
        },
        128
    );
    return activated;
}
