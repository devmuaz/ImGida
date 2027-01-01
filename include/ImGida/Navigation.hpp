#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

namespace ImGida {
    /// Size and appearance of a scrollable navigation column.
    struct SidebarOptions {
        /// Width in logical pixels. Zero fills the available width.
        float width = 220;

        /// Height in logical pixels. Zero fills the available height.
        float height = 0;

        /// Override the sidebar's dimensions, surface, padding and gap between children.
        Style style{};
    };

    /// Submit navigation groups and rows inside a scrollable surface with its own ID scope.
    void Sidebar(std::string_view id, const Content& contents, const SidebarOptions& options = {});

    /// Group navigation rows below an optional caption. Child IDs must be unique across groups.
    void NavigationGroup(std::string_view caption, const Content& items, const Style& style = {});

    /// Glyphs, interaction and rendering of a single navigation row.
    struct NavigationItemOptions {
        /// Optional leading glyph.
        Icon icon = nullptr;

        /// Optional glyph at the opposite edge, omitted when space is tight.
        Icon trailingIcon = nullptr;

        /// Override both glyphs' tint independently of the label while enabled.
        std::optional<Color> iconColor{};

        /// Dim the row and prevent activation and keyboard focus.
        bool disabled = false;

        /// Replace the row's painting while preserving selection, hit testing and focus.
        Renderer render{};

        /// Override the row's dimensions, spacing and state colors.
        Style style{};

        /// Override Theme::controlSize for this row.
        std::optional<Size> size{};
    };

    /// A full-width navigation target. The host chooses the selected item and supplies a stable ID
    /// even when labels change or filtering hides adjacent rows.
    ///
    /// @return True when the user activates the row, including an already selected row.
    [[nodiscard]] bool NavigationItem(
        std::string_view id,
        std::string_view label,
        bool selected,
        const NavigationItemOptions& options = {}
    );
} // namespace ImGida
