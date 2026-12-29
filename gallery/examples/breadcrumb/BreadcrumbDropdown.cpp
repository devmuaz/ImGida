#include <ImGida/Breadcrumb.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <Lucide/ImGui/ChevronDown.hpp>
#include <Lucide/ImGui/Dot.hpp>

bool BreadcrumbDropdown() {
    using namespace ImGida;
    constexpr Option path[] = {
        {"home", "Home"},
        {"components", "Components"},
        {"current", "Breadcrumb"},
    };
    auto link = [](const Option& item) {
        if (std::string_view(item.id) != "components")
            return BreadcrumbLink(item.id, item.label);

        bool selected = false;
        DropdownMenu(
            "pages", [&](bool) { return BreadcrumbLink(item.id, item.label, Lucide::ImGui::ChevronDown); },
            [&] {
                selected |= MenuItem("Documentation");
                selected |= MenuItem("Themes");
                selected |= MenuItem("GitHub");
            },
            {.width = 128, .align = PopoverAlign::Start}
        );
        return selected;
    };
    return Breadcrumb("path", path, {.separator = Lucide::ImGui::Dot, .renderLink = link}) >= 0;
}
