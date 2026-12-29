#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/DataTable.hpp>
#include <ImGida/Menu.hpp>

#include <cmath>
#include <string_view>

namespace ImGida::Tests {
    void DataTableInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {800 * scale, 600 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        DataTableColumn columns[] = {
            {.label = "Status", .minWidth = 120, .hideable = false},
            {.label = "Email", .minWidth = 190, .weight = 100, .sortable = true},
        };
        constexpr std::string_view cells[][2] = {
            {"Failed", "zed@example.com"},
            {"Success", "Beta@example.com"},
            {"Success", "amy@example.com"},
        };
        const DataTableRow rows[] = {{"z", cells[0]}, {"b", cells[1]}, {"a", cells[2]}};
        DataTableState state;
        DataTableOptions options{.width = 574, .pageSize = 2, .filterColumn = 1};
        const Content body = [&] {
            ThemeScope scope(scale == 1.5f ? DarkTheme() : LightTheme(), scale);
            ImGui::SetCursorScreenPos({40 * scale, 40 * scale});
            DataTable("payments", columns, rows, state, options);
            Check(
                std::abs(ImGui::GetItemRectSize().x - options.width * scale) < 2,
                "data table keeps its requested width"
            );
        };
        auto click = [&](float x, float y) {
            host.Click({x * scale, y * scale}, body);
            host.Frame(body);
        };
        host.Frame(body);
        click(100, 108);
        Check(state.sortColumn == -1, "plain headers do not sort");
        click(230, 108);
        Check(state.sortColumn == 1 && !state.descending, "sortable header starts ascending");
        click(56, 149);
        Check(state.selected.size() == 1 && state.selected.contains("a"), "sort ignores ASCII case");
        click(230, 108);
        Check(state.descending && state.selected.contains("a"), "reversing sort retains selection by ID");
        click(56, 149);
        Check(state.selected.contains("z") && !state.selected.contains("b"), "descending first row");
        click(56, 108);
        Check(state.selected.size() == 3, "mixed header selects remaining rows on page");
        click(56, 108);
        Check(state.selected.size() == 1 && state.selected.contains("a"), "header clears only this page");
        click(586, 249);
        Check(state.page == 1, "next moves to the last page");
        click(586, 208);
        Check(state.page == 1, "disabled next does not change page");
        click(520, 208);
        Check(state.page == 0, "previous returns to first page");

        options.sortAll = true;
        click(100, 108);
        Check(state.sortColumn == 0 && !state.descending, "sortAll enables other headers");
        click(586, 249);
        click(90, 56);
        host.io.AddInputCharactersUTF8("BETA");
        host.Frame(body);
        Check(state.page == 0, "filter resets current page");
        click(56, 108);
        Check(state.selected.size() == 2 && state.selected.contains("b"), "page selection respects filter");
        state.filter = "Failed";
        click(56, 108);
        Check(state.selected.size() == 2, "no matches when the query appears only outside filterColumn");
        options.filterColumn = -1;
        click(56, 108);
        Check(state.selected.size() == 3, "all-column filter finds status");
        options.sortAll = false;
        state.hiddenColumns = {0, 1, 10};
        state.page = 99;
        options.width = 240;
        host.Frame(body);
        Check(
            state.sortColumn == -1 && state.page == 0 && state.hiddenColumns.size() == 1 &&
                state.hiddenColumns.contains(1),
            "invalid state is clamped and pinned columns stay visible"
        );
        options.selectable = false;
        options.pageSize = 0;
        state.hiddenColumns.clear();
        state.filter.clear();
        host.Frame(body);

        // Rank successful payments first and preserve their input order on ties.
        columns[0].sortable = true;
        columns[0].less = [](const DataTableRow& a, const DataTableRow& b) {
            return a.cells[0] == "Success" && b.cells[0] != "Success";
        };
        options.width = 574;
        options.selectable = true;
        state.selected.clear();
        click(100, 108);
        click(56, 149);
        Check(state.selected.size() == 1 && state.selected.contains("b"), "stable custom row comparison");
        click(230, 108);
        Check(state.sortColumn == 1 && !state.descending, "two independently sortable columns");
    }

    void DataTableMenus(float scale) {
        Host host;
        host.io.DisplaySize = {640 * scale, 480 * scale};
        ImGui::GetStyle().FontScaleDpi = scale;
        DataTableColumn columns[] = {{.label = "Status", .minWidth = 110},
                                     {.label = "Email", .minWidth = 210, .sortable = true}};
        constexpr std::string_view cells[][2] = {{"Failed", "zed@example.com"}, {"Paid", "amy@example.com"}};
        const DataTableRow rows[] = {{"z", cells[0]}, {"a", cells[1]}};
        DataTableState state;
        state.sortColumn = 1;
        state.selected.insert("z");
        const DataTableRow* openRow = nullptr;
        const DataTableRow* actedOn = nullptr;
        ImVec2 action{};
        int calls = 0;
        // Fit the data columns, checkboxes and action buttons without distributing spare width.
        DataTableOptions options{.width = 400, .actions = [&](const DataTableRow& row) {
                                     openRow = &row;
                                     if (MenuItem("View payment")) {
                                         actedOn = &row;
                                         ++calls;
                                     }
                                     action = ImGui::GetItemRectMin();
                                 }};
        const ImVec2 origin{40 * scale, 40 * scale};
        const Content body = [&] {
            ThemeScope scope(scale == 1.5f ? DarkTheme() : LightTheme(), scale);
            openRow = nullptr;
            ImGui::SetCursorScreenPos(origin);
            DataTable("payments", columns, rows, state, options);
        };
        auto click = [&](float x, float y) {
            host.Click({origin.x + x * scale, origin.y + y * scale}, body);
            host.Frame(body);
            host.Frame(body);
        };
        host.Frame(body);
        click(349, 16); // Columns
        click(320, 54); // Status
        Check(state.hiddenColumns.size() == 1 && state.hiddenColumns.contains(0), "Columns hides Status");
        click(320, 82); // Email
        Check(
            state.hiddenColumns.size() == 1 && !state.hiddenColumns.contains(1),
            "Columns keeps the last visible column enabled in the table"
        );
        click(320, 54);
        Check(state.hiddenColumns.empty(), "Columns stays open and restores a hidden column");
        host.Key(ImGuiKey_Escape, body);
        host.Frame(body);

        click(372, 109); // First row after sorting by email.
        Check(openRow == &rows[1] && !calls, "opening a row menu passes the original sorted record");
        host.Click({action.x + 12 * scale, action.y + 12 * scale}, body);
        host.Frame(body);
        Check(!openRow && calls == 1 && actedOn == &rows[1], "row action runs once and closes its menu");
        click(372, 150);
        Check(openRow == &rows[0], "the second action menu has its own row ID");
        host.Key(ImGuiKey_Escape, body);
        host.Frame(body);
        Check(
            !openRow && calls == 1 && state.selected.size() == 1 && state.selected.contains("z"),
            "dismissing the other row menu preserves selection and invokes no action"
        );

        state.hiddenColumns = {0, 1};
        host.Frame(body);
        Check(
            state.hiddenColumns.size() == 1 && state.hiddenColumns.contains(1),
            "an all-hidden schema recovers its first column"
        );
        columns[0].hideable = false;
        click(349, 16);
        click(320, 54);
        Check(state.hiddenColumns.empty(), "Columns skips pinned entries and retains original indices");
        host.Key(ImGuiKey_Escape, body);
        host.Frame(body);
        columns[1].hideable = false;
        state.hiddenColumns = {0, 1};
        host.Frame(body);
        Check(state.hiddenColumns.empty(), "pinning every column restores visibility");

        host.Frame([&] {
            const auto before = ImGui::GetCursorScreenPos();
            state.page = 3;
            DataTable("no-schema", {}, rows, state, options);
            Check(
                ImGui::GetCursorScreenPos().y == before.y && state.page == 3,
                "missing schema leaves host layout and table state untouched"
            );
        });
    }
} // namespace ImGida::Tests
