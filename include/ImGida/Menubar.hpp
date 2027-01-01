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

    /// One trailing action on either kind of menubar. Keep borrowed strings valid until the bar returns.
    struct MenubarAction {
        /// Non-null, null-terminated ID unique among actions. Keep it stable when the label changes.
        const char* id;

        /// Non-null, null-terminated UTF-8 label. For a dropdown, this is the current value.
        const char* label;

        /// Handle activation from the button or the overflow menu. Ignored when menu.items is set.
        Content onActivate{};

        /// Leading glyph. When space is tight, the bar can show just this glyph and a tooltip.
        Icon icon = nullptr;

        /// Button appearance when unselected. Destructive actions retain their emphasis in overflow.
        ButtonVariant variant = ButtonVariant::Outline;

        /// Set false to omit the action from both the bar and the overflow menu.
        bool visible = true;

        /// Set false to dim the action and prevent activation or opening its dropdown.
        bool enabled = true;

        /// Always hide the button label when an icon is supplied. Keep it in the tooltip and overflow.
        bool iconOnly = false;

        /// Set for a toggle and leave empty for an ordinary action. A true value highlights the button
        /// and checks its overflow entry. Update the caller's value in onActivate.
        std::optional<bool> selected{};

        /// Separate this group from the preceding visible action.
        bool separatorBefore = false;

        /// Supplying items turns the button into a dropdown instead of invoking onActivate.
        MenubarDropdown menu{};
    };

    /// Shared trailing actions, sizing and overflow behavior for Menubar and MainMenubar.
    struct MenubarOptions {
        /// Borrowed buttons in display order. Keep the span valid through the call. Hidden buttons
        /// reserve no space.
        std::span<const MenubarAction> actions{};

        /// Glyph for the compact menu button. Null uses the built-in overflow glyph.
        Icon overflowIcon = nullptr;

        /// Use the same button preset for trailing actions, dropdowns and the overflow button.
        Size actionSize = Size::Standard;
    };

    /// Measure an embedded bar before it collapses any menus or action labels. Submits no items.
    ///
    /// @param menus Top-level sections in display order.
    /// @param options Use the same actions and size as the corresponding Menubar call.
    /// @return Preferred width in logical pixels, respecting hidden and icon-only actions.
    [[nodiscard]] float MenubarWidth(std::span<const MenuSection> menus, const MenubarOptions& options = {});

    /// Measure the menu row with the current font and theme. Submits no items.
    ///
    /// @param actionSize Button preset used by the bar.
    /// @return Height in logical pixels, excluding host window padding and MainMenubar's outer insets.
    [[nodiscard]] float MenubarHeight(Size actionSize = Size::Standard);

    /// Fill the available width with a single row. The default height is at least 32 logical pixels.
    /// Open a section, then hover or use the arrow keys to move between menus. Escape dismisses one level.
    /// When sections cannot fit, they move into one dropdown.
    ///
    /// @param id Stable ID for the bar, unique in the current ImGui ID scope.
    /// @param menus Borrowed sections in display order. Keep them valid until the call returns.
    void Menubar(std::string_view id, std::span<const MenuSection> menus);

    /// Right-align trailing buttons. As space shrinks, actions with icons drop their labels and gain
    /// tooltips, sections collapse to a dropdown and finally the actions move inside that dropdown.
    ///
    /// @param id Stable ID for the bar, unique in the current ImGui ID scope.
    /// @param menus Borrowed sections in display order. Keep them valid until the call returns.
    /// @param options Trailing actions, overflow icon and button size.
    void Menubar(std::string_view id, std::span<const MenuSection> menus, const MenubarOptions& options);

    /// Optional leading identity on the main menubar. The texture belongs to the caller.
    struct MenubarBrand {
        /// Borrowed application name. Leave empty for a logo alone.
        std::string_view label{};

        /// Optional 20 by 20 logical pixel logo. Keep its texture valid through rendering.
        ImTextureRef image{};
    };

    /// Draw a flat full-width bar at the top of the main viewport, with a divider below it.
    /// Call once per frame before laying out other windows. The work area includes the inset immediately.
    /// Panels grow to fit their rows and show checkmarks on the right like other dropdowns.
    /// Branding is hidden as necessary to keep the menus and actions accessible.
    ///
    /// @param id Stable ID for the main menubar.
    /// @param menus Borrowed sections in display order. Keep them valid until the call returns.
    /// @param options Trailing actions, overflow icon and button size.
    /// @param brand Optional name and logo before the first menu.
    void MainMenubar(
        std::string_view id,
        std::span<const MenuSection> menus,
        const MenubarOptions& options = {},
        const MenubarBrand& brand = {}
    );

} // namespace ImGida
