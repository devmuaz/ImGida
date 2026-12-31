#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>
#include <optional>

namespace ImGida {

    /// Horizontal placement of content within a table cell.
    enum class TableAlign {
        /// Align to the left content edge.
        Left,

        /// Center between the padded edges.
        Center,

        /// Align to the right content edge.
        Right
    };

    /// Header, layout and body typography of a table column.
    struct TableColumn {
        /// Text for the header cell.
        std::string_view label;

        /// Minimum column width in logical pixels, including cell padding.
        float minWidth = 0;

        /// Relative share of width left after satisfying column minimums. Nonpositive weights count as one.
        float weight = 1;

        /// Alignment of the header, body and footer cells in this column.
        TableAlign align = TableAlign::Left;

        /// Use the medium font for body text, for example to emphasize record IDs.
        bool medium = false;

        /// Optional RGBA color for body text. Defaults to the active theme's text color.
        /// Headers, footers and action controls keep their own colors.
        std::optional<ImVec4> textColor{};

        /// Wrap body text within the padded column and honor explicit line breaks. The tallest
        /// cell sets the row height. By default, long text elides and shows a tooltip on hover.
        bool wrap = false;
    };

    /// One borrowed row of text and an optional trailing control.
    struct TableRow {
        /// Stable row ID unique within the table. The action runs inside this ID scope.
        std::string_view id;

        /// Text in column order. Missing cells are blank and extra cells are ignored.
        std::span<const std::string_view> cells;

        /// Optional callback replacing the last cell with a control sized to 32 logical pixels.
        Content action{};

        /// Keep the row highlighted independently of hover, for example while its menu is open.
        bool selected = false;
    };

    /// Optional summary text, sizing and scrolling for a table.
    struct TableOptions {
        /// Summary cells in column order. An empty span omits the footer.
        std::span<const std::string_view> footer{};

        /// Optional text centered below the grid.
        std::string_view caption{};

        /// Width in logical pixels. Zero fills the available row.
        float width = 0;

        /// Minimum grid width in logical pixels. The grid scrolls horizontally when it or its column minimums
        /// exceed the available width.
        float minWidth = 0;

        /// Limit the grid height in logical pixels and scroll additional rows. Zero fits all rows.
        float maxHeight = 0;

        /// Give the header cells the theme's neutral background, hover and pressed colors.
        /// The default header has no fill.
        bool shadedHeader = false;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Draw a header, rows and optional footer and caption. Keep all borrowed data valid through the call.
    /// Apply changes requested by row actions after the table returns.
    ///
    /// @param id Stable ID for the table, unique in the current ImGui ID scope.
    /// @param columns Column definitions in display order. Supply 1 to 511 columns. Other counts submit no
    ///     table.
    /// @param rows Rows in display order, with a unique ID for each record.
    /// @param options Footer, caption, dimensions, scroll limits and header fill.
    void Table(
        std::string_view id,
        std::span<const TableColumn> columns,
        std::span<const TableRow> rows,
        const TableOptions& options = {}
    );

} // namespace ImGida
