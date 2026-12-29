#include <ImGida/Tabs.hpp>

void TabsDisabled() {
    using namespace ImGida;
    constexpr Option tabs[] = {{"home", "Home"}, {"disabled", "Disabled", true}};
    static int selected = 0;
    (void)Tabs("navigation", tabs, selected);
}
