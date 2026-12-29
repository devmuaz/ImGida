#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::BreadcrumbOverview},
            {"Basic", "A breadcrumb with links to Home and Components.", Samples::BreadcrumbBasic},
            {"Custom separator", "Pass a custom icon to replace the chevron between items.",
             Samples::BreadcrumbCustomSeparator},
            {"Dropdown", "Open the Components menu to choose a destination.", Samples::BreadcrumbDropdown},
            {"Collapsed", "Use a passive ellipsis to shorten a long path.", Samples::BreadcrumbCollapsed},
            {"Link component", "Use renderLink to show the destination of each link in a tooltip.",
             Samples::BreadcrumbLinkComponent},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identity for the path."},
            {"path", "Options", "Required", "Ancestors in order, followed by the current page."},
            {"visibleItems", "int", "0", "At least three limits the path length, including the ellipsis."},
            {"overflowMenu", "bool", "true", "Open hidden ancestors from the ellipsis."},
            {"separator", "Icon", "ChevronRight", "Icon between adjacent items."},
            {"renderLink", "callback", "BreadcrumbLink",
             "Draw a visible ancestor and return its activation."},
        };
    } // namespace

    void DrawBreadcrumbPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Breadcrumb",
            "Displays the path to the current resource using a hierarchy of links.",
            examples,
            "namespace ImGida {\n"
            "    int Breadcrumb(std::string_view id, Options path, int visibleItems = 0);\n"
            "    int Breadcrumb(std::string_view id, Options path, const BreadcrumbOptions& options);\n"
            "    bool BreadcrumbLink(std::string_view id, std::string_view label, "
            "Icon trailingIcon = nullptr);\n"
            "}",
            "Breadcrumb returns the activated ancestor's index in the original path or -1. "
            "Use that index to navigate after the call. The current page is a label.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
