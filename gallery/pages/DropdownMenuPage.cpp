#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::DropdownMenuOverview},
            {"Basic", "A basic dropdown menu with labels and separators.", Samples::DropdownMenuBasic},
            {"Submenu", "Open Invite users and More options to explore nested actions.",
             Samples::DropdownMenuSubmenu},
            {"Shortcuts", "Show keyboard hints beside menu actions.", Samples::DropdownMenuShortcuts},
            {"Icons", "Combine icons with labels for quick scanning.", Samples::DropdownMenuIcons},
            {"Checkboxes", "Toggle individual options while the menu stays open.",
             Samples::DropdownMenuCheckboxes},
            {"Checkboxes Icons", "Add icons to checkbox items.", Samples::DropdownMenuCheckboxesIcons},
            {"Radio Group", "Choose one panel position at a time.", Samples::DropdownMenuRadioGroup},
            {"Radio Icons", "Show radio options with icons.", Samples::DropdownMenuRadioIcons},
            {"Destructive", "Use MenuVariant::Destructive for irreversible actions.",
             Samples::DropdownMenuDestructive},
            {"Avatar", "Open an account menu from an avatar.", Samples::DropdownMenuAvatar},
            {"Complex", "Combine groups, icons, toggles and nested menus.", Samples::DropdownMenuComplex},
        };
        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identity for the trigger and popup."},
            {"label", "std::string_view", "Standard", "Text on the outline trigger."},
            {"items", "Content", "Required", "Draw actions, labels, separators and submenus."},
            {"width", "float", "160", "Minimum panel width in logical pixels."},
            {"icon", "Icon", "nullptr", "Optional leading icon on the trigger."},
            {"trailing", "Renderer", "Empty", "Paint a status in a menu row beside the label."},
            {"trailingWidth", "float", "16", "Reserve space for the status in logical pixels."},
            {"closeOnActivate", "bool", "false",
             "Dismiss the menu when a checkbox or radio item is activated."},
            {"onActivate", "Content", "Empty",
             "Respond to activation, including reselecting the current radio item."},
            {"trigger", "std::function<bool(bool)>", "Custom",
             "Receives the open state and returns activation."},
            {"placement", "PopoverOptions", "Custom",
             "Choose the minimum width, alignment, offsets and radius."},
        };
    } // namespace

    void DrawDropdownMenuPage(
        const ImGida::Theme& theme,
        ImFont* codeFont,
        float scale,
        const GalleryImages& images
    ) {
        static const ExamplePage page{
            "Dropdown Menu",
            "Show a menu of actions when the user activates a button.",
            examples,
            "void DropdownMenu(std::string_view id, std::string_view label, const Content& items, "
            "Icon icon = nullptr);\n"
            "void DropdownMenu(std::string_view id, std::string_view label, const Content& items, "
            "float width, Icon icon = nullptr);\n"
            "void DropdownMenu(std::string_view id, const std::function<bool(bool)>& trigger, "
            "const Content& items, const PopoverOptions& placement);\n"
            "void DropdownMenuAtLastItem(std::string_view id, bool activated, const Content& items);",
            "MenuItem returns true on activation. Pass a bool pointer for a toggle or use MenuRadioItem for "
            "an exclusive choice. Both keep the menu open. Shortcut hints leave key bindings to your "
            "application.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale, {}, images);
    }
} // namespace Gallery
