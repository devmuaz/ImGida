#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Table.hpp>
#include <functional>
#include <set>
#include <string>
#include <unordered_set>

namespace ImGida {

    /// Borrowed source record for a filterable, sortable table.
    struct DataTableRow {
        /// Stable, unique row ID. Selection follows this ID across sorting, filtering and page changes.
        std::string_view id;

        /// Text in original column order, including hidden columns. Missing cells read as empty text.
        std::span<const std::string_view> cells;
    };

    /// Column layout and available header actions for a data table.
    struct DataTableColumn {
        /// Non-null, null-terminated heading used in the grid and the Columns menu.
        const char* label;

        /// Minimum column width in logical pixels, including cell padding.
        float minWidth = 100;

        /// Relative share of width left after satisfying column minimums. Nonpositive weights count as one.
        float weight = 1;

        /// Alignment of the heading and body cells.
        TableAlign align = TableAlign::Left;

        /// Enable the sort button on this header. DataTableOptions::sortAll enables it on every data column.
        bool sortable = false;

        /// Allow the user to toggle this column in the Columns menu.
        bool hideable = true;

        /// Optional strict weak ordering for ascending sorts. By default, text is compared lexicographically
        /// ignoring ASCII case.
        ///
        /// - The first argument is the record on the left of the comparison.
        /// - The second argument is the record on the right.
        /// - Return true if the first record precedes the second. Descending order reverses the arguments.
        std::function<bool(const DataTableRow&, const DataTableRow&)> less{};
    };

    /// Keep one state object per table across frames. Column indices always refer to the original schema.
    struct DataTableState {
        /// Substring to match, ignoring ASCII case. An empty filter includes every row.
        std::string filter;

        /// Zero-based sort column. Negative values preserve source order. Out-of-range positive indices
        /// and columns with sorting disabled reset to -1. Hiding a column preserves its active sort.
        int sortColumn = -1;

        /// Reverse the active sort. Choosing a new sort column starts in ascending order.
        bool descending = false;

        /// Zero-based page, clamped to the filtered results. Editing the filter or activating a sort header
        /// returns to the first page.
        std::size_t page = 0;

        /// Owned copies of selected row IDs. Filtering and paging preserve them. Remove stale IDs when
        /// deleting records.
        std::set<std::string, std::less<>> selected;

        /// Original indices of hidden columns. The table drops invalid and non-hideable entries and restores
        /// the first column if the supplied state would hide every column.
        std::unordered_set<std::size_t> hiddenColumns;
    };

    /// Display and interaction settings for a data table.
    struct DataTableOptions {
        /// Width in logical pixels. Zero fills the available row.
        float width = 0;

        /// Maximum matching rows per page. Zero displays all matches on one page.
        std::size_t pageSize = 10;

        /// Zero-based column to search. A negative value searches every supplied cell, including hidden
        /// columns. A row missing the requested cell cannot match a nonempty filter.
        int filterColumn = -1;

        /// Null-terminated hint for the empty filter field.
        const char* filterPlaceholder = "Filter...";

        /// Enable sort buttons on every data column regardless of the individual sortable flags.
        bool sortAll = false;

        /// Show row checkboxes. The header checkbox toggles the current page. The footer counts selections
        /// across all filtered results.
        bool selectable = true;

        /// Add a menu to each row. The callback receives the original record while its menu is open. Draw the
        /// menu items here and defer changes to the source data until DataTable returns.
        std::function<void(const DataTableRow&)> actions{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Filter, sort and paginate borrowed records. Sorting preserves the order of equal rows and leaves
    /// the source data unchanged. Keep rows, cells and column definitions valid throughout the call.
    ///
    /// @param id Stable ID for the data table, unique in the current ImGui ID scope.
    /// @param columns Original schema. Supply at least one data column and at most 511 total columns
    ///     including optional selection and action columns. Other counts submit no table.
    /// @param rows Source records with unique IDs independent of their positions.
    /// @param[in,out] state Persistent filter, sort, page, selected IDs and column visibility for this table.
    /// @param options Width, paging, search, sorting, selection and row actions.
    void DataTable(
        std::string_view id,
        std::span<const DataTableColumn> columns,
        std::span<const DataTableRow> rows,
        DataTableState& state,
        const DataTableOptions& options = {}
    );

} // namespace ImGida
