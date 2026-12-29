#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::DataTableOverview, 574, 452, nullptr, 346},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identity for the table."},
            {"columns", "span<const DataTableColumn>", "Required",
             "Headers, minimum widths, weights and alignment."},
            {"rows", "span<const DataTableRow>", "Required", "Stable row IDs and cells in column order."},
            {"state", "DataTableState&", "Required",
             "Keep filter, sorting, selection, visibility and page across frames."},
            {"sortable", "bool", "false", "Enable sorting for this column."},
            {"less", "comparison function", "{}",
             "Custom ascending order for this column. Defaults to case-insensitive text."},
            {"hideable", "bool", "true", "Include this column in the Columns menu."},
            {"sortAll", "bool", "false", "Enable sorting on every data column."},
            {"filterColumn", "int", "-1", "Zero-based column to search. Use -1 to search all columns."},
            {"filterPlaceholder", "const char*", "Filter...", "Hint in the empty search field."},
            {"selectable", "bool", "true", "Show checkboxes for each row and the current page."},
            {"pageSize", "size_t", "10", "Rows per page. Zero shows all matching rows."},
            {"actions", "row callback", "{}", "Draw menu items for the current row."},
            {"width", "float", "0", "Width in logical pixels. Zero fills the available space."},
        };
    } // namespace

    void DrawDataTablePage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Data Table",
            "Filter, sort and select rows, choose visible columns and run actions on individual records.",
            examples,
            "namespace ImGida {\n"
            "    void DataTable(std::string_view id, std::span<const DataTableColumn> columns, "
            "std::span<const DataTableRow> rows, DataTableState& state, "
            "const DataTableOptions& options = {});\n"
            "}",
            "Set sortable on individual columns or use sortAll for every column. Click Email to reverse the "
            "sort "
            "order. "
            "Selection follows row IDs across pages and filters.",
            parameters};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
