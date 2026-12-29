#include <ImGida/Tabs.hpp>

void TabsVertical() {
    using namespace ImGida;
    constexpr Option tabs[] = {
        {"account", "Account"},
        {"password", "Password"},
        {"notifications", "Notifications"},
    };
    static int selected = 1;
    (void)Tabs("preferences", tabs, selected, Orientation::Vertical);
}
