#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Menu.hpp>

namespace ImGida {

    /// Preferred placement of the context menu relative to its anchor.
    enum class ContextMenuSide {
        /// Place it above the anchor.
        Top,

        /// Place it to the right of the anchor.
        Right,

        /// Place it below the anchor.
        Bottom,

        /// Place it to the left of the anchor.
        Left
    };

    /// Alignment along the chosen anchor edge.
    enum class ContextMenuAlign {
        /// Match the left edge for top or bottom placement, or the top edge for lateral placement.
        Start,

        /// Center the menu along the edge.
        Center,

        /// Match the right edge for top or bottom placement, or the bottom edge for lateral placement.
        End
    };

    /// Place a menu relative to the pointer position or focused item. The menu can flip sides to stay in the
    /// viewport.
    struct ContextMenuOptions {
        /// Menu width in logical pixels, limited by the viewport.
        float width = 192;

        /// Preferred edge of the anchor.
        ContextMenuSide side = ContextMenuSide::Bottom;

        /// Alignment along that edge.
        ContextMenuAlign align = ContextMenuAlign::Start;

        /// Gap from the anchor in logical pixels.
        float sideOffset = 4;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Attach a menu to the preceding item each frame. Right-click opens it at the pointer. The Menu key or
    /// Shift+F10 opens it at the focused item.
    ///
    /// @param id Stable ID for the context menu, unique in the current ImGui ID scope.
    /// @param items Draw the menu contents each frame the menu is open.
    /// @param width Menu width in logical pixels, limited by the viewport.
    void ContextMenu(std::string_view id, const Content& items, float width = 192);

    /// Attach a menu to the preceding item with explicit placement. A right-click uses the click position as
    /// the anchor. Keyboard activation uses the item bounds.
    ///
    /// @param id Stable ID for the context menu, unique in the current ImGui ID scope.
    /// @param items Draw the menu contents each frame the menu is open.
    /// @param options Panel width, preferred side, alignment and offset.
    void ContextMenu(std::string_view id, const Content& items, const ContextMenuOptions& options);

    /// Draw a dashed, focusable target. Right-click it or use the Menu key or Shift+F10 while focused to open
    /// its menu.
    ///
    /// @param id Stable ID for the context menu area, unique in the current ImGui ID scope.
    /// @param label Text centered in the target.
    /// @param items Draw the menu contents each frame the menu is open.
    /// @param size Target width and height in logical pixels. Zero width fills the available row.
    /// @param menuWidth Menu width in logical pixels, limited by the viewport.
    void ContextMenuArea(
        std::string_view id,
        std::string_view label,
        const Content& items,
        ImVec2 size = {320, 180},
        float menuWidth = 192
    );

    /// Draw a dashed, focusable target with a menu positioned relative to the click or keyboard target.
    ///
    /// @param id Stable ID for the context menu area, unique in the current ImGui ID scope.
    /// @param label Text centered in the target.
    /// @param items Draw the menu contents each frame the menu is open.
    /// @param size Target width and height in logical pixels. Zero width fills the available row.
    /// @param options Panel width, preferred side, alignment and offset.
    void ContextMenuArea(
        std::string_view id,
        std::string_view label,
        const Content& items,
        ImVec2 size,
        const ContextMenuOptions& options
    );

} // namespace ImGida
