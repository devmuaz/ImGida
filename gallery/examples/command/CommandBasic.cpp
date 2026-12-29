#include <ImGida/Button.hpp>
#include <ImGida/Command.hpp>

bool CommandBasic() {
    using namespace ImGida;
    constexpr Option commands[] = {
        {"calendar", "Calendar", false, "Suggestions"},
        {"emoji", "Search Emoji", false, "Suggestions"},
        {"calculator", "Calculator", false, "Suggestions"},
    };
    static std::string query;
    static bool open = false;
    if (Button("open", "Open Menu", {.variant = ButtonVariant::Outline})) {
        query.clear();
        open = true;
    }
    return CommandDialog("palette", commands, query, open) >= 0;
}
