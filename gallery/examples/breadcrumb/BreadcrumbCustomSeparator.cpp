#include <ImGida/Breadcrumb.hpp>
#include <Lucide/ImGui/Dot.hpp>

bool BreadcrumbCustomSeparator() {
    using namespace ImGida;
    constexpr Option path[] = {
        {"home", "Home"},
        {"components", "Components"},
        {"current", "Breadcrumb"},
    };
    return Breadcrumb("path", path, {.separator = Lucide::ImGui::Dot}) >= 0;
}
