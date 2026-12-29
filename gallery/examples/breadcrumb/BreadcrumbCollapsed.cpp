#include <ImGida/Breadcrumb.hpp>

bool BreadcrumbCollapsed() {
    using namespace ImGida;
    constexpr Option path[] = {
        {"home", "Home"},          {"docs", "Documentation"},
        {"library", "Library"},    {"components", "Components"},
        {"current", "Breadcrumb"},
    };
    return Breadcrumb("path", path, {.visibleItems = 4, .overflowMenu = false}) >= 0;
}
