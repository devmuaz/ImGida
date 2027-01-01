#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::MenubarOverview, 288},
            {"Checkbox", "Toggle individual options in View or Format.", Samples::MenubarCheckbox, 288},
            {"Radio", "Use MenuRadioItem to select one profile and one theme.", Samples::MenubarRadio, 288},
            {"Submenu", "Open Share under File or Find under Edit to explore nested menus.",
             Samples::MenubarSubmenu, 288},
            {"With Icons", "Save is also available as a trailing action.", Samples::MenubarWithIcons, 288},
        };
        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identity for this menubar."},
            {"actions", "span<const MenubarAction>", "Empty",
             "Right-aligned actions collapse to icons and then into the menu."},
            {"overflowIcon", "Icon", "nullptr", "Optional icon for collapsed menus."},
            {"actionSize", "Size", "Standard", "Button preset for trailing actions and overflow."},
            {"menus", "span<const MenuSection>", "Required", "Sections in display order."},
            {"label", "const char*", "Required", "Unique trigger label. Use ## for a hidden ID suffix."},
            {"items", "Content", "Required", "Draw the rows while the section is open."},
            {"width", "float", "144", "Minimum panel width in logical pixels for this section."},
        };
    } // namespace

    void DrawMenubarPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Menubar",
            "A persistent row of menus for quick access to application commands.",
            examples,
            "namespace ImGida {\n"
            "    struct MenuSection {\n"
            "        const char* label;\n"
            "        Content items;\n"
            "        float width = 144;\n"
            "    };\n"
            "    float MenubarHeight(Size actionSize = Size::Standard);\n"
            "    float MenubarWidth(std::span<const MenuSection> menus, const MenubarOptions& options = "
            "{});\n"
            "    void Menubar(std::string_view id, std::span<const MenuSection> menus);\n"
            "    void Menubar(std::string_view id, std::span<const MenuSection> menus, const MenubarOptions& "
            "options);\n"
            "}",
            "Compose sections with MenuItem, MenuRadioItem, MenuSeparator and Submenu. "
            "Checkbox and radio items stay open by default. The host handles actions and shortcut bindings.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
