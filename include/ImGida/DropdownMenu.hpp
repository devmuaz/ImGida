#pragma once

#include <ImGida/Menu.hpp>
#include <ImGida/Popover.hpp>

namespace ImGida {

    /// Open a menu from an outline button. The panel starts at a minimum width of 160 logical pixels and can
    /// grow to fit its rows. A final ButtonGroup slot aligns it to the right edge.
    ///
    /// @param id Stable ID for the dropdown menu, unique in the current ImGui ID scope.
    /// @param label Trigger text. Leave empty with an icon for an icon-only button.
    /// @param items Draw the menu contents each frame the menu is open.
    /// @param icon Optional leading icon for the trigger.
    void DropdownMenu(std::string_view id, std::string_view label, const Content& items, Icon icon = nullptr);

    /// Draw an outline trigger and a menu with a custom minimum width. The trigger stays highlighted while
    /// the menu is open.
    ///
    /// @param id Stable ID for the dropdown menu, unique in the current ImGui ID scope.
    /// @param label Trigger text. Leave empty with an icon for an icon-only button.
    /// @param items Draw the menu contents each frame the menu is open.
    /// @param width Minimum menu width in logical pixels, limited by the viewport.
    /// @param icon Optional leading icon for the trigger.
    void DropdownMenu(
        std::string_view id,
        std::string_view label,
        const Content& items,
        float width,
        Icon icon = nullptr
    );

    /// Draw a configurable button and its anchored menu. The trigger stays highlighted while the
    /// menu is open. A final ButtonGroup slot aligns the menu to the right edge.
    ///
    /// @param id Stable ID for the dropdown menu, unique in the current ImGui ID scope.
    /// @param label Trigger text. Leave empty with an icon for an icon-only button.
    /// @param items Draw the menu contents each frame the menu is open.
    /// @param placement Panel placement and shape. Width sets a minimum for the menu.
    /// @param trigger Appearance and interaction settings for the built-in trigger button.
    void DropdownMenu(
        std::string_view id,
        std::string_view label,
        const Content& items,
        const PopoverOptions& placement,
        const ButtonOptions& trigger
    );

    /// Use a custom trigger. Its last submitted item anchors the menu. The trigger can restore its own
    /// styling before the menu draws.
    ///
    /// @param id Stable ID for the dropdown menu, unique in the current ImGui ID scope.
    /// @param trigger Draw the trigger each frame. The `open` argument gives the current menu state.
    ///     Return true on activation.
    /// @param items Draw the menu contents each frame the menu is open.
    /// @param placement Panel placement and shape. Width sets a minimum for the menu.
    void DropdownMenu(
        std::string_view id,
        const std::function<bool(bool open)>& trigger,
        const Content& items,
        const PopoverOptions& placement
    );

    /// Anchor a menu to the preceding item. Call every frame immediately after the anchor, even when it was
    /// not activated.
    ///
    /// @param id Stable ID for the dropdown menu, unique in the current ImGui ID scope.
    /// @param activated True in the frame the preceding item was activated.
    /// @param items Draw the menu contents each frame the menu is open.
    void DropdownMenuAtLastItem(std::string_view id, bool activated, const Content& items);

} // namespace ImGida
