#include <ImGida/Navigation.hpp>

void NavigationItems() {
    using namespace ImGida;
    static bool archived = false;
    const NavigationItemOptions row{
        .style = {.radius = 4,
                  .selected = {.background = Color::Hex("#204FCA"), .foreground = Color::Hex("#FFFFFF")}}};
    if (NavigationItem("all", "All projects", !archived, row))
        archived = false;
    if (NavigationItem("past", "Archived", archived, row))
        archived = true;
    (void)NavigationItem("shared", "Shared with me", false, {.disabled = true});
}
