#include <ImGida/Breadcrumb.hpp>

bool BreadcrumbBasic() {
    using namespace ImGida;
    constexpr Option path[] = {
        {"home", "Home"},
        {"components", "Components"},
        {"current", "Breadcrumb"},
    };
    return Breadcrumb("path", path) >= 0;
}
