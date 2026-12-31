#include <ImGida/Table.hpp>
#include <ImGida/Theme.hpp>
#include "detail/TableGrid.hpp"
#include <algorithm>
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
} // namespace ImGida
