#pragma once

#include <ImGida/Menu.hpp>
#include <optional>

namespace ImGida {

    /// A top-level menu in a menubar.
    struct MenuSection {
        /// Non-null, unique ImGui label. Use a ## suffix to distinguish identical visible labels.
        const char* label;

        /// Draw the section contents synchronously while it is open.
        Content items;

        /// Minimum panel width in logical pixels, limited by the viewport.
        float width = 144;
    };

    /// An optional menu for a trailing action, such as a workspace or device selector.
    struct MenubarDropdown {
        /// Draw the panel contents synchronously. In the overflow menu this becomes a submenu.
        Content items{};
        /// Muted text between the icon and the current value. Also names the collapsed submenu.
        std::string_view prefix{};
        /// Minimum panel width in logical pixels. Set to zero to fit the rows within the viewport.
        float width = 160;
    };

    /// A trailing action. Its activation callback is shared with the overflow menu.
    struct MenubarAction {
        /// Stable ID independent of the translated label.
        const char* id;
        const char* label;
        Content onActivate{};
        Icon icon = nullptr;
        ButtonVariant variant = ButtonVariant::Outline;
        bool visible = true;
        bool enabled = true;
        /// Keep the label in a tooltip and the overflow menu when an icon is supplied.
        bool iconOnly = false;
        /// Highlight a toggle and show its checkmark in overflow. The host updates this on activation.
        std::optional<bool> selected{};
        /// Separate this group from the preceding visible action.
        bool separatorBefore = false;
        /// Supplying items turns the button into a dropdown instead of invoking onActivate.
        MenubarDropdown menu{};
    };

    struct MenubarOptions {
        /// Borrowed buttons in display order. Hidden buttons reserve no space.
        std::span<const MenubarAction> actions{};

        /// Glyph for the compact menu button. Null uses the built-in overflow glyph.
        Icon overflowIcon = nullptr;

        /// Use the same button preset for trailing actions, dropdowns and the overflow button.
        Size actionSize = Size::Standard;
    };

    /// Preferred embedded bar width in logical pixels, including all visible action labels.
    [[nodiscard]] float MenubarWidth(std::span<const MenuSection> menus, const MenubarOptions& options = {});

    /// Height of the menu row in logical pixels, excluding any padding in the host window.
    [[nodiscard]] float MenubarHeight(Size actionSize = Size::Standard);

    /// Fill the available width with a single row. The default height is at least 32 logical pixels.
    /// Open a section, then hover or use the arrow keys to move between menus. Escape dismisses one level.
    /// When sections cannot fit, they move into one dropdown.
    void Menubar(std::string_view id, std::span<const MenuSection> menus);

    /// Right-align trailing buttons. As space shrinks, actions with icons drop their labels and gain
    /// tooltips, sections collapse to a dropdown and finally the actions move inside that dropdown.
    void Menubar(std::string_view id, std::span<const MenuSection> menus, const MenubarOptions& options);

    /// Optional leading identity on the main menubar. The texture belongs to the caller.
    struct MenubarBrand {
        std::string_view label{};
        ImTextureRef image{};
    };

    /// Draw a flat full-width bar at the top of the main viewport, with a divider below it.
    /// Call once per frame before laying out other windows. The work area includes the inset immediately.
    /// Panels grow to fit their rows and show checkmarks on the right like other dropdowns.
    /// Branding is hidden as necessary to keep the menus and actions accessible.
    void MainMenubar(
        std::string_view id,
        std::span<const MenuSection> menus,
        const MenubarOptions& options = {},
        const MenubarBrand& brand = {}
    );

} // namespace ImGida
