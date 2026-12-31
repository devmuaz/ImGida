#pragma once

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Visual treatment of the tab list and its selection.
    enum class TabVariant {
        /// Highlight the selected tab on a muted track.
        Default,

        /// Mark the selection below a horizontal tab or along the left edge of a vertical tab.
        Line
    };

    /// Draw a tab list. Submit the selected panel after this call. Arrow keys, Home and End select enabled
    /// tabs. Vertical tabs share a width. Horizontal tabs use equal widths when space is tight.
    ///
    /// @param id Stable ID for the tab list, unique in the current ImGui ID scope.
    /// @param choices Borrowed options in display order, with unique IDs.
    /// @param[in,out] selected Zero-based index into choices, or -1 for no selection.
    /// @param orientation Layout direction and axis for arrow-key selection.
    /// @param variant Highlight the selection with a filled tab or a line.
    /// @return True only in the frame the value changes.
    [[nodiscard]] bool Tabs(
        std::string_view id,
        Options choices,
        int& selected,
        Orientation orientation = Orientation::Horizontal,
        TabVariant variant = TabVariant::Default
    );

    struct TabsOptions {
        Orientation orientation = Orientation::Horizontal;
        TabVariant variant = TabVariant::Default;
        /// Give every tab equal space and fill the available width.
        bool fillWidth = false;
        Renderer item{};
        Style style{};
    };

    [[nodiscard]] bool Tabs(std::string_view id, Options choices, int& selected, const TabsOptions& options);

} // namespace ImGida
