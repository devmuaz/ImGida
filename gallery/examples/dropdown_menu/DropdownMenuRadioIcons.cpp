#include <ImGida/DropdownMenu.hpp>
#include <Lucide/ImGui/Building2.hpp>
#include <Lucide/ImGui/CreditCard.hpp>
#include <Lucide/ImGui/Wallet.hpp>

void DropdownMenuRadioIcons() {
    using namespace ImGida;
    static int method = 0;
    DropdownMenu(
        "payment", "Payment Method",
        [&] {
            MenuLabel("Select Payment Method");
            (void)MenuRadioItem("Credit Card", method, 0, true, {.icon = Lucide::ImGui::CreditCard});
            (void)MenuRadioItem("PayPal", method, 1, true, {.icon = Lucide::ImGui::Wallet});
            (void)MenuRadioItem("Bank Transfer", method, 2, true, {.icon = Lucide::ImGui::Building2});
        },
        224
    );
}
