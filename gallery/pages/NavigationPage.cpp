#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Sidebar", "Pick a destination in the account sidebar. The caller owns the active page.",
             Samples::NavigationSidebar, 240},
            {"Custom Selection", "Apply a custom selected color and keep an unavailable destination visible.",
             Samples::NavigationItems, 240},
        };
        constexpr Parameter parameters[] = {
            {"width, height", "float", "220, 0", "Sidebar dimensions. Zero fills available space."},
            {"caption", "std::string_view", "Required",
             "Optional group title. Pass an empty string to hide it."},
            {"selected", "bool", "Required", "Whether this item represents the current page."},
            {"icon, trailingIcon", "Icon", "nullptr", "Add optional glyphs at either end of the row."},
            {"iconColor", "Optional color", "Label color", "Set the glyph tint separately from the label."},
            {"size", "optional<Size>", "Theme::controlSize", "Override the size of this navigation item."},
            {"disabled", "bool", "false", "Skip pointer and keyboard activation."},
            {"render", "Renderer", "Empty", "Draw custom contents inside a navigation target."},
            {"style", "Style", "{}", "Override spacing, colors and per-state appearance."},
        };
    } // namespace

    void DrawNavigationPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Navigation",
            "Build a sidebar from groups of selectable destinations.",
            examples,
            "namespace ImGida {\n"
            "    void Sidebar(std::string_view id, const Content& contents, const SidebarOptions& options = "
            "{});\n"
            "    void NavigationGroup(std::string_view caption, const Content& items, const Style& style = "
            "{});\n"
            "    bool NavigationItem(std::string_view id, std::string_view label, bool selected, const "
            "NavigationItemOptions& options = {});\n"
            "}",
            "NavigationItem returns true on activation. Give each destination a stable ID across groups.",
            parameters,
            248};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
