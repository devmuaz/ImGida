#include <ImGida/Tabs.hpp>

void TabsLine() {
    using namespace ImGida;
    constexpr Option tabs[] = {
        {"overview", "Overview"},
        {"analytics", "Analytics"},
        {"reports", "Reports"},
    };
    static int selected = 0;
    (void)Tabs("dashboard", tabs, selected, Orientation::Horizontal, TabVariant::Line);
}
