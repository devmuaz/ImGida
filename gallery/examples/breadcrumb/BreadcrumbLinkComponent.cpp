#include <ImGida/Breadcrumb.hpp>
#include <ImGida/Tooltip.hpp>

bool BreadcrumbLinkComponent() {
    using namespace ImGida;
    constexpr Option path[] = {
        {"/", "Home"},
        {"/components", "Components"},
        {"/components/breadcrumb", "Breadcrumb"},
    };
    auto routeLink = [](const Option& route) {
        const bool pressed = BreadcrumbLink(route.id, route.label);
        Tooltip(route.id);
        return pressed;
    };
    const int destination = Breadcrumb("path", path, {.renderLink = routeLink});
    // Pass path[destination].id to your router when a link is activated.
    return destination >= 0;
}
