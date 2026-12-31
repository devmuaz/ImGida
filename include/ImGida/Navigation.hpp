#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

namespace ImGida {
    struct SidebarOptions {
        float width = 220;
        float height = 0;
        Style style{};
    };

    /// A scrollable navigation surface. Zero on either axis fills the remaining space.
    void Sidebar(std::string_view id, const Content& contents, const SidebarOptions& options = {});

    /// Group navigation rows below an optional caption. Child IDs must be unique across groups.
    void NavigationGroup(std::string_view caption, const Content& items, const Style& style = {});

    struct NavigationItemOptions {
        Icon icon = nullptr;
        Icon trailingIcon = nullptr;
        /// Override the glyph tint independently of the label.
        std::optional<Color> iconColor{};
        bool disabled = false;
        /// Replace the row's painting while preserving selection, hit testing and focus.
        Renderer render{};
        Style style{};
    };

    /// A full-width navigation target. The host chooses the selected item, handles activation
    /// and supplies a stable ID even when labels change or filtering hides adjacent rows.
    [[nodiscard]] bool NavigationItem(
        std::string_view id,
        std::string_view label,
        bool selected,
        const NavigationItemOptions& options = {}
    );
} // namespace ImGida
