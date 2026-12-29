#include <ImGida/Breadcrumb.hpp>

bool BreadcrumbOverview() {
    using namespace ImGida;
    constexpr Option path[] = {
        {"home", "Home"},     {"docs", "Documentation"},    {"themes", "Themes"},
        {"github", "GitHub"}, {"components", "Components"}, {"current", "Breadcrumb"},
    };
    return Breadcrumb("path", path, 4) >= 0;
}
