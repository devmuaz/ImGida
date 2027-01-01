#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>
#include <optional>
#include <string>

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

        /// Wrap body text in Table and honor explicit line breaks. The tallest cell sets the row height.
        /// TreeTable always uses single-line cells. Hover a shortened label to read it in full.
        bool wrap = false;
    };

    /// One borrowed row of text and an optional trailing control.
    struct TableRow {
        /// Stable row ID unique within the table. The action runs inside this ID scope.
        std::string_view id;

        /// Text in column order. Missing cells are blank and extra cells are ignored.
        std::span<const std::string_view> cells;

        /// Replace the last cell with a control. The table reserves a 32 by 32 logical pixel slot.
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

        /// Limit the grid height in logical pixels, excluding the caption. When rows overflow, the header
        /// stays pinned and the body scrolls. Zero fits all rows.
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

    /// One single-line cell supplied on demand to TreeTable.
    struct TableCell {
        /// Owned UTF-8 text. The provider can assign a temporary formatted string.
        std::string text{};

        /// Show a bar before the text when space permits. Values are clamped to [0, 1]. Nonfinite values
        /// yield an empty track. Leave unset to omit the track entirely.
        std::optional<float> fraction{};

        /// Fill for the completed part of the bar. Defaults to the theme text color at 65% opacity.
        std::optional<ImVec4> barColor{};

        /// Override the column's text color for this cell only.
        std::optional<ImVec4> textColor{};
    };

    /// Hierarchy and selection supplied by the caller for one displayed record. Keep the borrowed ID and
    /// tooltip alive until the next provider call or until TreeTable returns, whichever comes first.
    struct TreeTableRow {
        /// Stable, unique row ID. Keep it unchanged as the row moves during filtering or expansion.
        std::string_view id;

        /// Nesting depth for the first column. Roots use zero. Indentation is capped to leave room for text.
        int depth = 0;

        /// Show a disclosure arrow and accept requests to expand or collapse this row.
        bool expandable = false;

        /// Show the branch as open. The caller includes its visible descendants in the flattened rows.
        bool expanded = false;

        /// Highlight the row independently of keyboard focus and hover.
        bool selected = false;

        /// Optional glyph between the disclosure slot and the first cell's contents.
        Icon icon = nullptr;

        /// Glyph tint. Defaults to the theme's muted text color.
        std::optional<ImVec4> iconColor{};

        /// Hover text for the first cell. Takes precedence over its automatic tooltip for shortened text.
        std::string_view tooltip{};
    };

    /// Viewport and appearance of a scrolling TreeTable.
    struct TreeTableOptions {
        /// Viewport width in logical pixels. Zero fills the available row.
        float width = 0;

        /// Viewport height in logical pixels, including the header. Zero fills the remaining height.
        float height = 0;

        /// Return to the top left this frame, for example after applying a new filter.
        bool resetScroll = false;

        /// Override the table style, including the selected, hovered and pressed row backgrounds.
        Style style{};
    };

    /// Interaction reported by TreeTable for this frame. Both flags can be true for the same row.
    struct TreeTableEvent {
        /// Zero-based index in the supplied view, or -1 when idle.
        int index = -1;

        /// The user activated the row by mouse or keyboard. Clicking the disclosure alone leaves this false.
        bool activated = false;

        /// Request to invert the branch's expanded state. A click on its arrow, a double-click on its
        /// label, Right on a closed branch or Left on an open branch can trigger this request.
        bool toggled = false;
    };

    /// Draw a virtualized tree with a pinned header. The grid scrolls horizontally when the column
    /// minimums exceed its width. Supply the visible hierarchy in display order, omitting filtered rows
    /// and descendants of closed branches. For a flat table, leave depth and expandable at their defaults.
    ///
    /// Only rows needed for display or keyboard navigation are requested. Keep the view stable during
    /// the call and apply the returned event to the caller's selection and hierarchy afterward.
    ///
    /// @param id Stable table ID, unique in the current ImGui ID scope.
    /// @param columns Borrowed definitions for 1 to 511 columns. All cells stay on one line.
    /// @param rowCount Number of rows in the flattened view. Must be less than INT_MAX.
    /// @param provider Receive a zero-based view index and one empty cell per column. Fill the cells and
    ///     return the row metadata. The cell span is temporary and reused for subsequent rows.
    /// @param options Viewport dimensions, scroll reset and style.
    /// @return The affected row and requested changes. The index is -1 when idle. Invalid column or row
    ///     counts and an empty provider also return an idle event without drawing a table.
    [[nodiscard]] TreeTableEvent TreeTable(
        std::string_view id,
        std::span<const TableColumn> columns,
        std::size_t rowCount,
        const std::function<TreeTableRow(std::size_t, std::span<TableCell>)>& provider,
        const TreeTableOptions& options = {}
    );

} // namespace ImGida
