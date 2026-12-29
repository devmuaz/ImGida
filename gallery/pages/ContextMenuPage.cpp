#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::ContextMenuOverview, 320},
            {"Basic", "A simple context menu with a few actions.", Samples::ContextMenuBasic, 320},
            {"Submenu", "Open More Tools to explore secondary actions.", Samples::ContextMenuSubmenu, 320},
            {"Shortcuts", "Show keyboard hints beside menu actions.", Samples::ContextMenuShortcuts, 320},
            {"Groups", "Group related actions and separate them with dividers.", Samples::ContextMenuGroups,
             320},
            {"Icons", "Combine icons with labels for quick scanning.", Samples::ContextMenuIcons, 320},
            {"Checkboxes", "Toggle individual options without closing the menu.",
             Samples::ContextMenuCheckboxes, 320},
            {"Radio", "Choose one person and one theme.", Samples::ContextMenuRadio, 320},
            {"Destructive", "Use MenuVariant::Destructive to highlight Delete.",
             Samples::ContextMenuDestructive, 320},
            {"Sides", "Use side and align to position the menu relative to the click.",
             Samples::ContextMenuSides, 384},
        };
        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identity for this menu."},
            {"label", "std::string_view", "Area only", "Text centered in the dashed target."},
            {"items", "Content", "Required", "Submit menu rows, labels, separators and submenus here."},
            {"size", "ImVec2", "{320, 180}", "Area dimensions in logical pixels."},
            {"width", "float", "192", "Panel width in logical pixels."},
            {"side", "ContextMenuSide", "Bottom", "Preferred side. Flips near the viewport edge."},
            {"align", "ContextMenuAlign", "Start", "Align the start, center or end of the menu edge."},
            {"sideOffset", "float", "4", "Gap between the anchor and panel in logical pixels."},
        };
    } // namespace

    void DrawContextMenuPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Context Menu",
            "Right-click a target to open a menu of related actions.",
            examples,
            "void ContextMenu(std::string_view id, const Content& items, float width = 192);\n"
            "void ContextMenuArea(std::string_view id, std::string_view label, const Content& items, "
            "ImVec2 size = {320, 180}, float menuWidth = 192);",
            "ContextMenu attaches to the preceding item. ContextMenuArea draws a focusable target. "
            "Pass ContextMenuOptions in place of the width for placement control. "
            "Use Menu or Shift+F10 on a focused target. The host handles actions and keyboard shortcuts.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
