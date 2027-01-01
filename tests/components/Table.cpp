#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Table.hpp>

#include <algorithm>
#include <cmath>
#include <string>
#include <string_view>

namespace ImGida::Tests {
    void TableInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {500 * scale, 500 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        constexpr TableColumn columns[] = {{"Name", 120, 2}, {"Actions", 80, 1, TableAlign::Right}};
        constexpr std::string_view names[][1] = {{"First"}, {"Second"}};
        constexpr std::string_view footer[] = {"Total", "2"};
        ImVec2 points[2]{};
        ImGuiID ids[2]{};
        int calls[2]{}, clicks[2]{}, frames = 0;
        bool reverse = false;
        const Content body = [&] {
            ++frames;
            ThemeScope scope(theme, scale);
            TableRow rows[2];
            for (int i = 0; i < 2; ++i) {
                rows[reverse ? 1 - i : i] = {
                    names[i][0], names[i], [&, i] {
                        ++calls[i];
                        clicks[i] +=
                            Button("action", "", {.variant = ButtonVariant::Ghost, .icon = TestIcon});
                        const auto id = ImGui::GetItemID();
                        Check(
                            id && (!ids[i] || id == ids[i]), "table actions retain their ID when rows move"
                        );
                        ids[i] = id;
                        points[i] = ImGui::GetItemRectMin();
                    }};
            }
            const auto pos = ImGui::GetCursorScreenPos();
            Table("people", columns, rows, {.footer = footer, .caption = "Two people", .width = 400});
            const auto size = ImGui::GetItemRectSize();
            Check(ids[0] != ids[1], "table rows scope identical action IDs independently");
            Check(
                std::abs(points[0].x - pos.x - 360 * scale) < 2, "right action leaves eight pixels of padding"
            );
            Check(
                std::abs(size.x - 400 * scale) < 2 && std::abs(size.y - 211 * scale) < 3,
                "table includes header, two action rows, footer and caption"
            );

            Table("narrow", columns, {}, {.width = 150, .maxHeight = 100});
            const auto narrow = ImGui::GetItemRectSize();
            Check(
                narrow.x == 150 * scale && narrow.y > 40 * scale,
                "column minima add horizontal scrolling without growing the viewport"
            );
            const TableRow many[] = {{"a", names[0]}, {"b", names[1]}, {"c", names[0]}};
            Table("short", columns, many, {.maxHeight = 110});
            Check(ImGui::GetItemRectSize().y == 110 * scale, "long tables respect the height limit");
            const auto cursor = ImGui::GetCursorScreenPos();
            Table("empty", {}, {});
            Check(ImGui::GetCursorScreenPos().y == cursor.y, "zero columns take no space");
        };
        host.Frame(body);
        host.Frame(body);
        host.Click({points[1].x + 12 * scale, points[1].y + 12 * scale}, body);
        Check(clicks[1] == 1 && !clicks[0], "table action targets its own row");
        reverse = true;
        host.Frame(body);
        host.Click({points[0].x + 12 * scale, points[0].y + 12 * scale}, body);
        Check(
            clicks[0] == 1 && clicks[1] == 1 && calls[0] == frames && calls[1] == frames,
            "reordered table actions are submitted once per frame"
        );
    }

    void TreeTableInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {540 * scale, 420 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        constexpr TableColumn columns[] = {{"Record", 200}, {"Share", 180, 1, TableAlign::Right}};
        constexpr ImVec4 icon{.2f, .7f, .9f, 1}, track{.8f, .2f, .3f, 1};
        int calls = 0, selected = -1, toggles = 0;
        float width = 420;
        ImVec2 origin{}, scroll{};
        bool reset = false;
        std::size_t count = 100000;
        const auto provide = [&](std::size_t i, std::span<TableCell> cells) {
            ++calls;
            scroll = {ImGui::GetScrollX(), ImGui::GetScrollY()};
            Check(
                cells.size() == 2 && cells[0].text.empty() && !cells[1].fraction,
                "tree providers receive fresh cells"
            );
            cells[0].text = "Title##" + std::to_string(i);
            cells[1] = {.text = "50%", .fraction = .5f, .barColor = track};
            return TreeTableRow{.id = cells[0].text,
                                .depth = i == 0 ? 0 : 1,
                                .expandable = i == 0,
                                .expanded = toggles % 2 == 1,
                                .selected = selected == static_cast<int>(i),
                                .icon = TestIcon,
                                .iconColor = icon,
                                .tooltip = "Full name"};
        };
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            origin = ImGui::GetCursorScreenPos();
            calls = 0;
            const auto result = TreeTable(
                "tree", columns, count, provide, {.width = width, .height = 170, .resetScroll = reset}
            );
            const auto size = ImGui::GetItemRectSize();
            Check(
                std::abs(size.x - width * scale) < 1 && std::abs(size.y - 170 * scale) < 1,
                "tree viewport stays the same size even with a short result set"
            );
            Check(calls < 12, "tree table visits only visible rows and navigation candidates");
            if (result.activated)
                selected = result.index;
            if (result.toggled) {
                Check(result.index == 0, "only branches toggle");
                ++toggles;
            }
        };
        host.Frame(body);
        host.Frame(body);
        Check(calls >= 3, "the visible tree rows were requested");
        bool glyph = false, bar = false;
        for (const auto* list : ImGui::GetDrawData()->CmdLists) {
            for (const auto& v : list->VtxBuffer) {
                glyph |= v.col == ImGui::GetColorU32(icon);
                bar |= v.col == ImGui::GetColorU32(track);
            }
        }
        Check(glyph && bar, "tree cells draw tinted glyphs and inline tracks");
        const auto at = [&](float x, float y) {
            return ImVec2{origin.x + x * scale, origin.y + y * scale};
        };
        host.Click(at(16, 57), body);
        Check(toggles == 1 && selected == -1, "a disclosure click leaves selection alone");
        host.Key(ImGuiKey_LeftArrow, body);
        Check(toggles == 2 && selected == -1, "left collapses a focused branch");
        host.Click(at(320, 94), body);
        Check(toggles == 2 && selected == 1, "a second-column click activates the entire row");
        host.Click(at(110, 57), body);
        host.Click(at(110, 57), body);
        Check(toggles == 3 && selected == 0, "double-clicking a branch selects and toggles it once");
        host.io.AddMouseWheelEvent(0, -3);
        host.Frame(body);
        host.Frame(body);
        Check(scroll.y > 0, "long trees scroll vertically");
        host.Click(at(120, 20), body);
        Check(selected == 0, "the frozen header cannot activate scrolled content");
        reset = true;
        count = 1;
        host.Frame(body);
        Check(scroll.y == 0 && calls == 1, "a filter reset returns to the first row immediately");
        width = 140;
        count = 2;
        reset = false;
        host.Frame(body);
        host.Frame(body);
        host.io.AddMouseWheelEvent(-12, 0);
        host.Frame(body);
        host.Frame(body);
        Check(scroll.x > 200 * scale, "column minima allow scrolling past the tree column");
        host.Click(at(70, 94), body);
        Check(selected == 1, "the visible columns still activate a row with its label offscreen");
        count = 0;
        host.Frame(body);
        Check(!calls, "an empty tree never reads a row");
    }

    void TableWrapping(float scale) {
        Host host;
        host.io.DisplaySize = {540 * scale, 1000 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        constexpr ImVec4 blue{.15f, .4f, .9f, 1};
        constexpr ImVec4 green{.1f, .7f, .4f, 1};
        const auto header = theme.neutral.resting.background;
        int frames = 0, calls = 0;
        const Content body = [&] {
            ++frames;
            ThemeScope scope(theme, scale);
            const TableColumn columns[] = {
                {.label = "ID", .minWidth = 120, .textColor = green},
                {.label = "Notes",
                 .minWidth = 120,
                 .align = TableAlign::Right,
                 .textColor = blue,
                 .wrap = true},
                {.label = "Action", .minWidth = 120, .wrap = true},
            };
            constexpr std::string_view cells[] = {"A", "Wide\ni\nWide", "Hidden\nby\nthe\ncontrol"};
            constexpr std::string_view footer[] = {"Total", "1"};
            ImVec2 action{};
            const auto drawAction = [&] {
                ++calls;
                action = ImGui::GetCursorScreenPos();
                ImGui::Dummy({32 * scale, 32 * scale});
            };
            const TableRow rows[] = {{"a", cells, drawAction}};
            const auto pos = ImGui::GetCursorScreenPos();
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int start = vertices.Size;
            // A height limit forces premeasurement even though this row will fit.
            Table(
                "wrapped", columns, rows,
                {.footer = footer, .width = 360, .maxHeight = 200, .shadedHeader = true}
            );
            const auto size = ImGui::GetItemRectSize();
            Check(
                std::abs(size.y - 153 * scale) < 2, "three lines grow the row between the header and footer"
            );
            Check(std::abs(action.y - pos.y - 62 * scale) < 2, "a trailing action centers in the taller row");

            bool shaded = false, single = false;
            float right[3]{};
            for (int i = start; i < vertices.Size; ++i) {
                const auto& v = vertices[i];
                const float y = (v.pos.y - pos.y) / scale;
                if (v.col == ImGui::GetColorU32(header))
                    shaded = true;
                if (v.col == ImGui::GetColorU32(green)) {
                    Check(y > 40 && y < 116, "the single-line color stays in the body");
                    single = true;
                }
                if (v.col == ImGui::GetColorU32(blue)) {
                    Check(y > 40 && y < 116, "the wrapped color stays in the body");
                    const int line = y < 68 ? 0 : y < 88 ? 1 : 2;
                    right[line] = std::max(right[line], (v.pos.x - pos.x) / scale);
                }
            }
            Check(shaded && single, "header fill and single-line column color are independent");
            for (float x : right)
                Check(std::abs(x - 232) < 5, "each wrapped line follows the right inset");

            constexpr std::string_view notes[] = {"alpha beta gamma delta epsilon"};
            const TableRow note[] = {{"note", notes}, {"empty", {}}};
            TableColumn text[] = {{.label = "Notes", .minWidth = 90, .wrap = true}};
            Table("wide", text, note, {.width = 420});
            const float wide = ImGui::GetItemRectSize().y;
            Table("narrow", text, note, {.width = 90});
            const float narrow = ImGui::GetItemRectSize().y;
            Check(narrow > wide + 20 * scale, "narrow cells reflow across multiple lines");
            Table("scroll-x", text, note, {.width = 64});
            Check(
                std::abs(ImGui::GetItemRectSize().y - narrow - ImGui::GetStyle().ScrollbarSize) < 2,
                "horizontal scrolling reserves the full wrapped height"
            );
            Table("scroll-y", text, note, {.width = 110, .maxHeight = 120});
            Check(
                ImGui::GetItemRectSize().y == 120 * scale, "wrapped text alone can trigger vertical scrolling"
            );
            text[0].wrap = false;
            Table("elided", text, note, {.width = 90});
            Check(ImGui::GetItemRectSize().y == wide, "single-line columns retain their original height");
        };
        host.Frame(body);
        host.Frame(body);
        Check(calls == frames, "measuring wrapped cells does not invoke row actions");
    }
} // namespace ImGida::Tests
