#include <ImGida/DataTable.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Checkbox.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <ImGida/Input.hpp>
#include "detail/Icons.hpp"
#include "detail/TableGrid.hpp"

#include <algorithm>
#include <cmath>
#include <vector>

namespace ImGida {
    namespace {
        using Columns = std::span<const DataTableColumn>;
        using Page = std::span<const DataTableRow* const>;

        std::string_view Cell(const DataTableRow& row, std::size_t i) {
            return i < row.cells.size() ? row.cells[i] : std::string_view{};
        }

        unsigned char Fold(unsigned char c) {
            return c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c;
        }

        bool Matches(const DataTableRow& row, std::string_view query, int column) {
            if (query.empty())
                return true;
            auto contains = [&](std::string_view value) {
                return std::search(
                           value.begin(), value.end(), query.begin(), query.end(),
                           [](char a, char b) { return Fold(a) == Fold(b); }
                       ) != value.end();
            };
            return column < 0 ? std::ranges::any_of(row.cells, contains) : contains(Cell(row, column));
        }

        void Sort(std::vector<const DataTableRow*>& results, Columns columns, const DataTableState& state) {
            if (state.sortColumn < 0)
                return;
            const auto index = static_cast<std::size_t>(state.sortColumn);
            const auto& less = columns[index].less;

            // Swap the operands for descending order so equal rows retain their input order.
            std::stable_sort(results.begin(), results.end(), [&](const auto* a, const auto* b) {
                if (state.descending)
                    std::swap(a, b);
                if (less)
                    return less(*a, *b);
                const auto x = Cell(*a, index), y = Cell(*b, index);
                return std::lexicographical_compare(
                    x.begin(), x.end(), y.begin(), y.end(), [](char l, char r) { return Fold(l) < Fold(r); }
                );
            });
        }

        void Toolbar(
            Columns columns,
            DataTableState& state,
            const DataTableOptions& options,
            float width,
            float s
        ) {
            const bool menu = std::ranges::any_of(columns, &DataTableColumn::hideable);
            const float button = 102 * s;
            const bool stack = width < button + 108 * s;
            const float room = menu && !stack ? width - button - 12 * s : width;
            if (Input(
                    "filter", state.filter,
                    {.placeholder = options.filterPlaceholder, .width = std::min(room / s, 384.f)}
                ))
                state.page = 0;
            if (!menu)
                return;
            if (!stack)
                ImGui::SameLine(0, width - button - ImGui::GetItemRectSize().x);
            DropdownMenu(
                "columns",
                [&](bool open) {
                    return Button(
                        "toggle", "Columns",
                        {.variant = open ? ButtonVariant::Secondary : ButtonVariant::Outline,
                         .width = 102,
                         .icon = Detail::Icons::Expand,
                         .iconPosition = IconPosition::Trailing}
                    );
                },
                [&] {
                    for (std::size_t i = 0; i < columns.size(); ++i) {
                        if (!columns[i].hideable)
                            continue;
                        ImGui::PushID(static_cast<int>(i));
                        bool shown = !state.hiddenColumns.contains(i);
                        if (MenuItem(
                                columns[i].label, nullptr,
                                !shown || state.hiddenColumns.size() + 1 < columns.size(), &shown
                            )) {
                            if (shown)
                                state.hiddenColumns.erase(i);
                            else
                                state.hiddenColumns.insert(i);
                        }
                        ImGui::PopID();
                    }
                },
                {.width = 176, .align = PopoverAlign::End}
            );
        }

        template <int Direction> void SortIcon(ImDrawList& draw, ImVec2 center, float diameter, ImU32 ink) {
            const float u = diameter / 16;
            for (int sign : {-1, 1}) {
                if (Direction && Direction != sign)
                    continue;
                const float x = center.x + (Direction ? 0 : sign * 3.5f * u);
                const float y = center.y + sign * 5 * u;
                draw.AddLine({x, center.y - sign * 5 * u}, {x, y}, ink, 1.4f * u);
                ImVec2 head[] = {
                    {x - 2.5f * u, y - sign * 2.5f * u}, {x, y}, {x + 2.5f * u, y - sign * 2.5f * u}};
                draw.AddPolyline(head, 3, ink, 0, 1.4f * u);
            }
        }

        void SortHeader(
            const DataTableColumn& column,
            int index,
            DataTableState& state,
            float w,
            float h,
            const Detail::ThemeSelection& style
        ) {
            const auto& [theme, s] = style;
            const bool active = state.sortColumn == index;
            const auto icon = !active ? SortIcon<0> : state.descending ? SortIcon<1> : SortIcon<-1>;
            const float inset = std::min(8 * s, w / 4);
            Detail::FontScope font(theme.mediumFont);
            const float button = std::min(w - 2 * inset, Detail::Label(column.label).Width() + 42 * s);
            const float extra = w - 2 * inset - button;
            const float offset = Detail::TableCellOffset(column.align, extra);
            auto pos = ImGui::GetCursorScreenPos();
            ImGui::SetCursorScreenPos({pos.x + inset + offset, pos.y + (h - 32 * s) / 2});
            ImGui::PushID(index);
            if (Button(
                    "sort", column.label,
                    {.variant = ButtonVariant::Ghost,
                     .width = button / s,
                     .icon = icon,
                     .iconPosition = IconPosition::Trailing}
                )) {
                state.descending = active && !state.descending;
                state.sortColumn = index;
                state.page = 0;
            }
            ImGui::PopID();
        }

        void SelectCell(Page page, const DataTableRow* row, DataTableState& state, float h, float s) {
            const auto a = ImGui::GetCursorScreenPos();
            ImGui::SetCursorScreenPos({a.x + 8 * s, a.y + (h - 32 * s) / 2});
            auto select = [&](const DataTableRow& item, bool checked) {
                if (checked)
                    state.selected.emplace(item.id);
                else
                    state.selected.erase(std::string(item.id));
            };
            if (row) {
                bool checked = state.selected.contains(row->id);
                if (Checkbox("selected", "", checked))
                    select(*row, checked);
                return;
            }

            // The header checkbox affects only this page. Preserve selections on other pages.
            const auto count = std::ranges::count_if(page, [&](const auto* item) {
                return state.selected.contains(item->id);
            });
            auto checked = count == 0                          ? CheckState::Unchecked
                           : std::size_t(count) == page.size() ? CheckState::Checked
                                                               : CheckState::Indeterminate;
            if (Checkbox("page", "", checked, {.disabled = page.empty()}))
                for (const auto* item : page)
                    select(*item, checked == CheckState::Checked);
        }

        void Grid(
            Columns columns,
            Page page,
            DataTableState& state,
            const DataTableOptions& options,
            float width
        ) {
            Detail::Skin skin("grid");
            const auto& [theme, s] = skin.style;
            const float h = std::ceil(std::max(41 * s, ImGui::GetFontSize() + 16 * s));
            std::vector<TableColumn> layout;
            if (options.selectable)
                layout.push_back({"", 32, 1});
            for (std::size_t i = 0; i < columns.size(); ++i) {
                const auto& c = columns[i];
                if (!state.hiddenColumns.contains(i))
                    layout.push_back({c.label, c.minWidth, c.weight, c.align});
            }
            if (options.actions)
                layout.push_back({"", 48, 6});

            const auto origin = ImGui::GetCursorScreenPos();
            ImGui::BeginGroup();
            Detail::TableGrid grid(layout, width, s);
            if (grid.Begin(skin, h * (page.size() + 1))) {
                auto draw = [&](const DataTableRow* row) {
                    ImGui::TableNextRow(ImGuiTableRowFlags_None, h);
                    bool hovered = false;
                    auto next = [&] {
                        ImGui::TableNextColumn();
                        const auto a = ImGui::GetCursorScreenPos();
                        const float w = ImGui::GetContentRegionAvail().x;
                        if (row && ImGui::IsWindowHovered() &&
                            ImGui::IsMouseHoveringRect(a, {a.x + w, a.y + h}))
                            hovered = true;
                        return w;
                    };
                    if (options.selectable) {
                        next();
                        SelectCell(page, row, state, h, s);
                    }

                    // Advance the grid only for visible columns. Cell and sort indices
                    // still refer to the caller's full column list.
                    for (std::size_t i = 0; i < columns.size(); ++i) {
                        if (state.hiddenColumns.contains(i))
                            continue;
                        const auto& c = columns[i];
                        const float w = next();
                        if (!row && (c.sortable || options.sortAll))
                            SortHeader(c, static_cast<int>(i), state, w, h, skin.style);
                        else
                            Detail::TableCellText(
                                row ? Cell(*row, i) : std::string_view(c.label), c.align, !row, {w, h},
                                skin.style
                            );
                    }
                    if (!row)
                        return;

                    if (options.actions) {
                        next();
                        const auto a = ImGui::GetCursorScreenPos();
                        ImGui::SetCursorScreenPos({a.x + 8 * s, a.y + (h - 24 * s) / 2});
                        DropdownMenu(
                            "actions",
                            [&](bool open) {
                                hovered |= open;
                                return Button(
                                    "more", "",
                                    {.size = Size::ExtraSmall,
                                     .variant = open ? ButtonVariant::Secondary : ButtonVariant::Ghost,
                                     .icon = Detail::Icons::Overflow}
                                );
                            },
                            [&] { options.actions(*row); }, {.width = 176, .align = PopoverAlign::End}
                        );
                    }
                    const bool selected = options.selectable && state.selected.contains(row->id);
                    if (hovered || selected) {
                        auto tint = theme.neutral.resting.background;
                        if (!selected)
                            tint.w *= .5f;
                        ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, ImGui::GetColorU32(tint));
                    }
                };

                draw(nullptr);
                for (const auto* row : page) {
                    // Keep open menus and keyboard focus attached to the record when rows move.
                    Detail::Skin scope(row->id);
                    draw(row);
                }
                ImGui::EndTable();
            }
            if (page.empty()) {
                ImGui::SetCursorPosY(ImGui::GetCursorPosY() - ImGui::GetStyle().ItemSpacing.y);
                const auto a = ImGui::GetCursorScreenPos();
                ImGui::GetWindowDrawList()->AddLine(
                    a, {a.x + width, a.y}, ImGui::GetColorU32(theme.border), s
                );
                Detail::TableCellText("No results.", TableAlign::Center, false, {width, 96 * s}, skin.style);
            }
            ImGui::EndGroup();
            ImGui::GetWindowDrawList()->AddRect(
                origin, {origin.x + width, ImGui::GetItemRectMax().y}, ImGui::GetColorU32(theme.border),
                8 * s, 0, s
            );
        }

        void Footer(
            DataTableState& state,
            std::size_t last,
            Page results,
            bool selectable,
            float width,
            const Detail::ThemeSelection& style
        ) {
            const auto& [theme, s] = style;
            const float controls = 132 * s;
            const auto pos = ImGui::GetCursorScreenPos();
            std::string text = std::to_string(results.size()) + " row(s)";
            if (selectable) {
                const auto count = std::ranges::count_if(results, [&](const auto* row) {
                    return state.selected.contains(row->id);
                });
                text = std::to_string(count) + " of " + text + " selected.";
            }
            const Detail::Label label(text);
            const bool stack = width < controls + label.Width() + 12 * s;
            const float room = stack ? width : width - controls;
            ImGui::Dummy({room, 28 * s});
            label.Fit(room).Draw(
                {pos.x, pos.y + (28 * s - ImGui::GetFontSize()) / 2},
                {pos.x, pos.y, pos.x + room, pos.y + 28 * s}, ImGui::GetColorU32(theme.mutedText)
            );
            if (!stack)
                ImGui::SameLine(0, 0);
            else
                ImGui::SetCursorScreenPos({pos.x + std::max(0.f, width - controls), pos.y + 32 * s});

            auto button = [](const char* label, bool enabled, float w) {
                return Button(
                    label, label,
                    {.size = Size::Compact,
                     .variant = ButtonVariant::Outline,
                     .state = enabled ? ButtonState::Ready : ButtonState::Disabled,
                     .width = w,
                     .showDisabledIcon = false}
                );
            };
            if (button("Previous", state.page > 0, 74))
                --state.page;
            if (width >= controls)
                ImGui::SameLine(0, 8 * s);
            if (button("Next", state.page < last, 50))
                ++state.page;
        }
    } // namespace

    void DataTable(
        std::string_view id,
        Columns columns,
        std::span<const DataTableRow> rows,
        DataTableState& state,
        const DataTableOptions& options
    ) {
        ComponentScope componentScope(Component::DataTable, options.style);
        if (columns.empty() || columns.size() + options.selectable + bool(options.actions) >= 512)
            return;

        // The caller can reuse table state after changing the columns or their capabilities.
        std::erase_if(state.hiddenColumns, [&](auto i) {
            return i >= columns.size() || !columns[i].hideable;
        });
        if (state.hiddenColumns.size() == columns.size())
            state.hiddenColumns.erase(0);
        if (state.sortColumn >= 0 && (std::size_t(state.sortColumn) >= columns.size() ||
                                      (!options.sortAll && !columns[state.sortColumn].sortable)))
            state.sortColumn = -1;

        Detail::Skin skin(id);
        const auto& [theme, s] = skin.style;
        const float width = skin.Width(options.width);
        skin.Var(ImGuiStyleVar_ItemSpacing, {8 * s, 16 * s});
        ImGui::BeginGroup();
        Toolbar(columns, state, options, width, s);

        // Sort a view of the matching rows so the caller's data stays in its original order.
        std::vector<const DataTableRow*> results;
        results.reserve(rows.size());
        for (const auto& row : rows)
            if (Matches(row, state.filter, options.filterColumn))
                results.push_back(&row);
        Sort(results, columns, state);

        // The grid shows one page, while the footer counts selections across all filtered rows.
        const auto limit = options.pageSize ? options.pageSize : std::max<std::size_t>(1, results.size());
        const auto last = results.empty() ? 0 : (results.size() - 1) / limit;
        state.page = std::min(state.page, last);
        const auto page =
            Page(results).subspan(state.page * limit, std::min(limit, results.size() - state.page * limit));
        Grid(columns, page, state, options, width);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8 * s);
        Footer(state, last, results, options.selectable, width, skin.style);
        ImGui::EndGroup();
    }
} // namespace ImGida
