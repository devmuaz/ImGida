#pragma once

#include <ImGida/Menu.hpp>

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

    /// Fill the available width with a single row at least 32 logical pixels high. Triggers clip at the edge.
    /// Open a section, then hover or use the arrow keys to move between menus. Escape dismisses one level.
    ///
    /// @param id Stable ID for the menubar, unique in the current ImGui ID scope.
    /// @param menus Borrowed sections in display order. Handle actions and update state inside each section
    ///     callback.
    void Menubar(std::string_view id, std::span<const MenuSection> menus);

} // namespace ImGida
