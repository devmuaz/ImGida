#include <ImGida/Table.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Tooltip.hpp>
#include "detail/Icons.hpp"
#include "detail/TableGrid.hpp"
#include <algorithm>
#include <climits>
#include <cmath>
#include <vector>

namespace ImGida {
    namespace {
        enum class Section { Header, Body, Footer };

        void WrappedCell(
            std::string_view value,
            const TableColumn& column,
            ImVec2 size,
            ImVec2 block,
            const Detail::ThemeSelection& style
        ) {
            ImGui::Dummy(size);
            if (!ImGui::IsItemVisible() || value.empty())
                return;
            const auto& [theme, s] = style;
            Detail::FontScope font(column.medium ? theme.mediumFont : nullptr);
            const auto a = ImGui::GetItemRectMin();
            const ImVec2 pos{a.x + 8 * s, a.y + (size.y - block.y) / 2};
            Detail::AlignedTextBlock(
                value, block.x, std::max(20 * s, ImGui::GetFontSize()), true, pos,
                ImGui::GetColorU32(column.textColor.value_or(theme.text)),
                Detail::TableCellOffset(column.align, 1)
            );
        }
    } // namespace

    void Table(
        std::string_view id,
        std::span<const TableColumn> columns,
        std::span<const TableRow> rows,
        const TableOptions& options
    ) {
        ComponentScope componentScope(Component::Table, options.style);
        if (columns.empty() || columns.size() >= 512) // Dear ImGui's column limit.
            return;
        Detail::Skin skin(id);
        const auto& [theme, s] = skin.style;
        const float width = skin.Width(options.width);
        const float header = std::ceil(std::max(40 * s, ImGui::GetFontSize() + 16 * s));
        const float normal = std::ceil(std::max(37 * s, ImGui::GetFontSize() + 16 * s));
        const float action = std::max(normal, std::ceil(49 * s));
        const bool hasActions =
            std::ranges::any_of(rows, [](const TableRow& row) { return bool(row.action); });
        Detail::TableGrid grid(columns, width, s, options.minWidth, hasActions);

        // Only wrapped columns need a measurement pass. Keep a single row of text bounds,
        // including the width used for line breaks so pixel rounding cannot change them at draw time.
        std::vector<ImVec2> blocks;
        if (std::ranges::any_of(columns, &TableColumn::wrap))
            blocks.resize(columns.size());
        auto rowHeight = [&](const TableRow& row) {
            float height = row.action ? action : normal;
            if (blocks.empty())
                return height;
            const auto textColumns = row.action ? columns.size() - 1 : columns.size();
            const auto count = std::min(row.cells.size(), textColumns);
            for (std::size_t i = 0; i < count; ++i) {
                const auto& column = columns[i];
                if (!column.wrap || row.cells[i].empty())
                    continue;
                Detail::FontScope font(column.medium ? theme.mediumFont : nullptr);
                const float room = std::max(1.f, std::floor(grid.ColumnWidth(i)) - 16 * s);
                const float line = std::max(20 * s, ImGui::GetFontSize());
                blocks[i] = {room, Detail::TextBlock(row.cells[i], room, line, true).y};
                height = std::max(height, std::ceil(blocks[i].y + 16 * s));
            }
            return height;
        };

        // A non-scrolling grid grows as rows are submitted. For a bounded viewport, stop
        // measuring as soon as the vertical scrollbar is needed. Never invoke actions here.
        float height = header + (options.footer.empty() ? 0 : normal);
        if (grid.NeedsHeight(options.maxHeight)) {
            for (const auto& row : rows) {
                height += rowHeight(row);
                if (options.maxHeight > 0 && height > options.maxHeight * s)
                    break;
            }
        }

        ImGui::BeginGroup();
        if (grid.Begin(skin, height, options.maxHeight)) {
            auto tint = theme.neutral.resting.background;
            tint.w *= .5f;
            auto drawRow = [&](Section section, const TableRow& row, float h) {
                ImGui::TableNextRow(ImGuiTableRowFlags_None, h);
                const bool shaded = section == Section::Header && options.shadedHeader;
                if (shaded)
                    ImGui::TableSetBgColor(
                        ImGuiTableBgTarget_RowBg0, ImGui::GetColorU32(theme.neutral.resting.background)
                    );
                bool highlight = section == Section::Footer || row.selected;
                for (std::size_t i = 0; i < columns.size(); ++i) {
                    const bool control = row.action && i + 1 == columns.size();
                    if (!ImGui::TableSetColumnIndex(static_cast<int>(i)) && !control)
                        continue;
                    const auto a = ImGui::GetCursorScreenPos();
                    const float w = ImGui::GetContentRegionAvail().x;
                    if (ImGui::IsWindowHovered() && ImGui::IsMouseHoveringRect(a, {a.x + w, a.y + h})) {
                        if (section == Section::Body)
                            highlight = true;
                        if (shaded) {
                            const auto fill = ImGui::IsMouseDown(ImGuiMouseButton_Left)
                                                  ? theme.neutral.pressed
                                                  : theme.neutral.hovered;
                            ImGui::TableSetBgColor(ImGuiTableBgTarget_CellBg, ImGui::GetColorU32(fill));
                        }
                    }
                    const auto& column = columns[i];
                    if (control) {
                        const float x =
                            8 * s + Detail::TableCellOffset(column.align, std::max(0.f, w - 48 * s));
                        ImGui::SetCursorScreenPos({a.x + x, a.y + (h - 32 * s) / 2});
                        row.action();
                        continue;
                    }

                    const auto value = section == Section::Header ? column.label
                                       : i < row.cells.size()     ? row.cells[i]
                                                                  : std::string_view{};
                    if (section == Section::Body && column.wrap)
                        WrappedCell(value, column, {w, h}, blocks[i], skin.style);
                    else
                        Detail::TableCellText(
                            value, column.align, section != Section::Body || column.medium, {w, h},
                            skin.style, section == Section::Body ? column.textColor : std::nullopt
                        );
                }
                if (highlight)
                    ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, ImGui::GetColorU32(tint));
            };
            drawRow(Section::Header, {}, header);
            for (const auto& row : rows) {
                Detail::Skin scope(row.id);
                drawRow(Section::Body, row, rowHeight(row));
            }
            if (!options.footer.empty())
                drawRow(Section::Footer, {{}, options.footer}, normal);
            ImGui::EndTable();
        }

        if (!options.caption.empty()) {
            auto pos = ImGui::GetCursorScreenPos();
            pos.y += 16 * s - ImGui::GetStyle().ItemSpacing.y;
            ImGui::SetCursorScreenPos(pos);
            const float line = std::max(20 * s, ImGui::GetFontSize());
            const auto bounds = Detail::TextBlock(
                options.caption, width, line, true, pos, ImGui::GetColorU32(theme.mutedText), true
            );
            ImGui::Dummy({width, bounds.y});
        }
        ImGui::EndGroup();
    }

    namespace {
        bool TreePrefix(Rect& cell, const TreeTableRow& row, const Detail::ThemeSelection& style) {
            const auto& [theme, s] = style;
            const float size = theme.metrics.iconSize * s;
            const float gap = theme.metrics.gap * s;
            // Keep deep branches and their disclosure targets reachable in a narrow column.
            const float room = cell.Width() - 48 * s - size - (row.icon ? size + gap : 0);
            cell.min.x += std::min(std::max(0.f, room), std::max(0, row.depth) * size);
            auto& draw = *ImGui::GetWindowDrawList();
            const float mid = cell.Center().y;
            bool arrowHovered = false;
            if (row.expandable) {
                const auto arrow = row.expanded ? Detail::Icons::Expand : Detail::Icons::Submenu;
                arrow(draw, {cell.min.x + 8 * s + size / 2, mid}, size, ImGui::GetColorU32(theme.mutedText));
                arrowHovered = ImGui::IsMouseHoveringRect(
                    {cell.min.x + 4 * s, cell.min.y}, {cell.min.x + 12 * s + size, cell.max.y}
                );
            }
            cell.min.x += size + gap;
            if (row.icon) {
                row.icon(
                    draw, {cell.min.x + 8 * s + size / 2, mid}, size,
                    ImGui::GetColorU32(row.iconColor.value_or(theme.mutedText))
                );
                cell.min.x += size + gap;
            }
            return arrowHovered;
        }

        void CellTrack(Rect& bounds, const TableCell& cell, const Detail::ThemeSelection& style) {
            const auto& [theme, s] = style;
            // Reserve a consistent slot for short numeric labels. For very narrow cells prefer the text.
            const float label =
                cell.text.empty() ? 0 : std::max(52 * s, Detail::Label(cell.text).Width()) + 8 * s;
            const float width = bounds.Width() - 16 * s - label;
            if (width < 24 * s)
                return;
            const ImVec2 a{bounds.min.x + 8 * s, bounds.Center().y - 2 * s};
            const ImVec2 b{a.x + width, a.y + 4 * s};
            const float fraction = std::isfinite(*cell.fraction) ? std::clamp(*cell.fraction, 0.f, 1.f) : 0;
            auto& draw = *ImGui::GetWindowDrawList();
            Detail::Pill(draw, a, b, ImGui::GetColorU32(theme.text.Alpha(.09f)));
            if (fraction > 0) {
                draw.PushClipRect(a, {a.x + width * fraction, b.y}, true);
                Detail::Pill(draw, a, b, ImGui::GetColorU32(cell.barColor.value_or(theme.text.Alpha(.65f))));
                draw.PopClipRect();
            }
            bounds.min.x += width + 8 * s;
        }

        TreeTableEvent DrawTreeRow(
            int index,
            const TreeTableRow& row,
            std::span<const TableColumn> columns,
            std::span<const TableCell> cells,
            float height
        ) {
            const Detail::Skin scope(row.id);
            ImGui::TableNextRow(ImGuiTableRowFlags_None, height);
            bool submitted = false, pressed = false, arrowHovered = false;
            for (std::size_t i = 0; i < columns.size(); ++i) {
                if (!ImGui::TableSetColumnIndex(static_cast<int>(i)))
                    continue;
                const auto a = ImGui::GetCursorScreenPos();
                Rect bounds{a, {a.x + ImGui::GetContentRegionAvail().x, a.y + height}};
                // A single target keeps mouse, focus and navigation attached to the record even when
                // the first column is completely outside the horizontal viewport.
                if (!submitted) {
                    constexpr auto flags = ImGuiSelectableFlags_SpanAllColumns |
                                           ImGuiSelectableFlags_AllowDoubleClick |
                                           ImGuiSelectableFlags_NoAutoClosePopups;
                    pressed = ImGui::Selectable("##row", row.selected, flags, {0, height});
                    submitted = true;
                }
                const auto& cell = cells[i];
                const auto& column = columns[i];
                const bool hovered = ImGui::IsMouseHoveringRect(bounds.min, bounds.max);
                if (i == 0)
                    arrowHovered = TreePrefix(bounds, row, scope.style);
                if (cell.fraction)
                    CellTrack(bounds, cell, scope.style);
                const bool shortened = Detail::DrawTableCellText(
                    cell.text, column.align, column.medium, bounds, scope.style,
                    cell.textColor ? cell.textColor : column.textColor
                );
                if (hovered && ImGui::IsItemHovered()) {
                    if (i == 0 && !row.tooltip.empty())
                        Tooltip(row.tooltip);
                    else if (shortened)
                        Detail::Label(cell.text).ShowTooltip();
                }
            }
            if (!submitted)
                return {};
            const bool twice = ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left);
            const bool disclosure = arrowHovered && (twice || ImGui::IsMouseReleased(ImGuiMouseButton_Left));
            const bool arrowKey =
                row.expandable && ImGui::IsItemFocused() && !Detail::InDisabledGroup() &&
                ImGui::IsKeyPressed(row.expanded ? ImGuiKey_LeftArrow : ImGuiKey_RightArrow);
            if (!pressed && !arrowKey)
                return {};
            return {.index = index,
                    .activated = pressed && !disclosure,
                    .toggled = arrowKey || (row.expandable && (disclosure || twice))};
        }
    } // namespace

    TreeTableEvent TreeTable(
        std::string_view id,
        std::span<const TableColumn> columns,
        std::size_t rowCount,
        const std::function<TreeTableRow(std::size_t, std::span<TableCell>)>& provider,
        const TreeTableOptions& options
    ) {
        const ComponentScope scope(Component::Table, options.style);
        if (columns.empty() || columns.size() >= 512 || rowCount >= INT_MAX || !provider)
            return {};
        Detail::Skin skin(id);
        const auto& [theme, s] = skin.style;
        const float height =
            options.height > 0 ? options.height : std::max(1.f, ImGui::GetContentRegionAvail().y) / s;
        const float header = std::ceil(std::max(40 * s, ImGui::GetFontSize() + 16 * s));
        const float item =
            std::ceil(std::max({37 * s, ImGui::GetFontSize() + 16 * s, theme.metrics.iconSize * s}));
        Detail::TableGrid grid(columns, skin.Width(options.width), s);
        const auto& style = scope.GetStyle();
        skin.Color(ImGuiCol_Header, style.selected.background.value_or(theme.text.Alpha(.04f)));
        skin.Color(ImGuiCol_HeaderHovered, style.hovered.background.value_or(theme.text.Alpha(.06f)));
        skin.Color(ImGuiCol_HeaderActive, style.pressed.background.value_or(theme.text.Alpha(.09f)));
        skin.Color(ImGuiCol_NavCursor, theme.focus);
        if (options.resetScroll)
            ImGui::SetNextWindowScroll({0, 0});
        if (!grid.Begin(skin, header + item * static_cast<float>(rowCount), height, true))
            return {};

        ImGui::TableNextRow(ImGuiTableRowFlags_None, header);
        ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, ImGui::GetColorU32(theme.text.Alpha(.035f)));
        for (std::size_t i = 0; i < columns.size(); ++i)
            if (ImGui::TableSetColumnIndex(static_cast<int>(i)))
                Detail::TableCellText(
                    columns[i].label, columns[i].align, true, {ImGui::GetContentRegionAvail().x, header},
                    skin.style
                );

        TreeTableEvent event;
        std::vector<TableCell> cells(columns.size());
        // Selectable expands its hit area into item spacing. Keep targets inside their own rows.
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2{});
        ImGuiListClipper clipper;
        clipper.Begin(static_cast<int>(rowCount), item);
        while (clipper.Step()) {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; ++i) {
                std::ranges::fill(cells, TableCell{});
                const auto row = provider(static_cast<std::size_t>(i), cells);
                const auto result = DrawTreeRow(i, row, columns, cells, item);
                if (result.index >= 0)
                    event = result;
            }
        }
        ImGui::PopStyleVar();
        ImGui::EndTable();
        return event;
    }
} // namespace ImGida
