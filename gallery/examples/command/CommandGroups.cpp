#include <ImGida/Button.hpp>
#include <ImGida/Command.hpp>
#include <Lucide/ImGui/Calculator.hpp>
#include <Lucide/ImGui/Calendar.hpp>
#include <Lucide/ImGui/CreditCard.hpp>
#include <Lucide/ImGui/Settings.hpp>
#include <Lucide/ImGui/Smile.hpp>
#include <Lucide/ImGui/User.hpp>

bool CommandGroups() {
    using namespace ImGida;
    constexpr Option commands[] = {
        {"calendar", "Calendar", false, "Suggestions", "", Lucide::ImGui::Calendar},
        {"emoji", "Search Emoji", false, "Suggestions", "", Lucide::ImGui::Smile},
        {"calculator", "Calculator", false, "Suggestions", "", Lucide::ImGui::Calculator},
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
