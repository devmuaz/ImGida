#include <ImGida/Button.hpp>
#include <ImGida/Command.hpp>
#include <Lucide/ImGui/CreditCard.hpp>
#include <Lucide/ImGui/Settings.hpp>
#include <Lucide/ImGui/User.hpp>

bool CommandShortcuts() {
    using namespace ImGida;
    constexpr Option commands[] = {
        {"profile", "Profile", false, "Settings", "⌘P", Lucide::ImGui::User},
        {"billing", "Billing", false, "Settings", "⌘B", Lucide::ImGui::CreditCard},
        {"settings", "Settings", false, "Settings", "⌘S", Lucide::ImGui::Settings},
    };
    static std::string query;
    static bool open = false;
    if (Button("open", "Open Menu", {.variant = ButtonVariant::Outline})) {
        query.clear();
        open = true;
    }
    return CommandDialog("palette", commands, query, open) >= 0;
}
