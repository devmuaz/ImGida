#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::TableOverview, 558, 480},
            {"Footer", "Add a footer to summarize the table and a caption to describe its contents.",
             Samples::TableFooter, 558, 288},
            {"Actions", "Use a dropdown menu to edit, duplicate or delete a product in this example.",
             Samples::TableActions, 558, 288},
            {"Wrapped cells", "Resize the preview to see how text wraps and row heights adapt.",
             Samples::TableWrapped, 480, 288},
            {"Tree rows", "Click a row to select it. Toggle a folder with its chevron or a double-click.",
             Samples::TableTree, 558, 288},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identity for the table."},
            {"columns", "span<const TableColumn>", "Required",
             "Labels, minimum widths, weights, alignment and body text styles."},
            {"rows", "span<const TableRow>", "Required",
             "Stable row IDs, text cells, optional actions and selection."},
            {"textColor", "optional<ImVec4>", "Theme text", "Override the body text color for this column."},
            {"wrap", "bool", "false", "Wrap body text and grow each row to fit its tallest cell."},
            {"footer", "span<const string_view>", "{}", "Values for a shaded final row."},
            {"caption", "std::string_view", "{}", "Centered description below the table."},
            {"width", "float", "0", "Width in logical pixels. Zero fills the available space."},
            {"minWidth", "float", "0", "Scroll horizontally below this width."},
            {"maxHeight", "float", "0", "Scroll extra rows under a fixed header. Zero fits all rows."},
            {"shadedHeader", "bool", "false", "Use the theme's neutral colors behind header cells."},
            {"rowCount", "std::size_t", "TreeTable", "Number of rows after filtering and expansion."},
            {"provider", "Row callback", "TreeTable",
             "Fill the cells and return a TreeTableRow for each requested index."},
            {"height", "float", "0", "Tree viewport height. Zero fills the remaining space."},
            {"resetScroll", "bool", "false", "Return the tree to the top left on this frame."},
        };
    } // namespace

    void DrawTablePage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Table",
            "Display rows of data in a responsive table.",
            examples,
            "namespace ImGida {\n"
            "    void Table(std::string_view id, std::span<const TableColumn> columns, "
            "std::span<const TableRow> rows, const TableOptions& options = {});\n"
            "    TreeTableEvent TreeTable(std::string_view id, std::span<const TableColumn> columns, "
            "std::size_t rowCount, const std::function<TreeTableRow(std::size_t, std::span<TableCell>)>& "
            "provider, const TreeTableOptions& options = {});\n"
            "}",
            "Set align, textColor and wrap on each TableColumn. An action replaces the last cell of its row. "
            "TreeTable requests single-line rows on demand. Keep the data alive through the call and apply "
            "edits after it returns.",
            parameters};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
