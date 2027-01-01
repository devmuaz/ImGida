#include "TableGrid.hpp"
#include <algorithm>
#include <cmath>

namespace ImGida::Detail {
    bool DrawTableCellText(
        std::string_view value,
        TableAlign align,
        bool medium,
        Rect bounds,
        const ThemeSelection& style,
        std::optional<ImVec4> textColor
    ) {
        const auto& [theme, s] = style;
        if (value.empty())
            return false;
        FontScope font(medium ? theme.mediumFont : nullptr);
        const Label label(value);
        // Keep the aligned edge fixed. Allow a few pixels of the opposite inset
        // for labels that would otherwise lose several characters to an ellipsis.
        const float space = bounds.Width() - 16 * s;
        const auto text = label.Fit(std::max(0.f, space + 4 * s));
        const auto& [a, b] = bounds;
        const float x = a.x + 8 * s + TableCellOffset(align, space - text.width);
        text.Draw(
            {x, a.y + (bounds.Height() - ImGui::GetFontSize()) / 2}, {a.x + 4 * s, a.y, b.x - 4 * s, b.y},
            ImGui::GetColorU32(textColor.value_or(theme.text))
        );
        return text.truncated;
    }

    void TableCellText(
        std::string_view value,
        TableAlign align,
        bool medium,
        ImVec2 size,
        const ThemeSelection& style,
        std::optional<ImVec4> textColor
    ) {
        ImGui::Dummy(size);
        const Rect bounds{ImGui::GetItemRectMin(), ImGui::GetItemRectMax()};
        if (ImGui::IsItemVisible() && DrawTableCellText(value, align, medium, bounds, style, textColor))
            Label(value).ShowTooltip();
    }

    namespace {
        float Weight(const TableColumn& column) {
            return column.weight > 0 ? column.weight : 1.f;
        }
    } // namespace

    TableGrid::TableGrid(
        std::span<const TableColumn> columns,
        float width,
        float scale,
        float minWidth,
        bool hasActions
    )
        : m_Columns(columns), m_Width(width), m_Scale(scale), m_HasActions(hasActions) {
        for (std::size_t i = 0; i < columns.size(); ++i) {
            m_Required += Minimum(i);
            m_Weights += Weight(columns[i]);
        }
        m_MinWidth = std::max(m_Required, minWidth * scale);
        m_Extra = (std::max(m_MinWidth, width) - m_Required) / m_Weights;
    }

    float TableGrid::Minimum(std::size_t index) const {
        const bool controls = m_HasActions && index + 1 == m_Columns.size();
        return std::ceil(std::max(controls ? 48.f : 17.f, m_Columns[index].minWidth) * m_Scale);
    }

    float TableGrid::ColumnWidth(std::size_t index) const {
        return Minimum(index) + m_Extra * Weight(m_Columns[index]);
    }

    bool TableGrid::NeedsHeight(float maxHeight) const {
        return maxHeight > 0 || m_MinWidth > m_Width;
    }

    bool TableGrid::Begin(Skin& skin, float height, float maxHeight, bool fillHeight) {
        const auto& [theme, s] = skin.style;
        const float bar = ImGui::GetStyle().ScrollbarSize;
        const bool needsBar = maxHeight > 0 && height + (m_MinWidth > m_Width ? bar : 0) > maxHeight * s;
        const float available = m_Width - (needsBar ? bar : 0);
        const bool scrollY = needsBar || fillHeight;
        const bool scrollX = m_MinWidth > available;
        if (needsBar)
            m_Extra = (std::max(m_MinWidth, available) - m_Required) / m_Weights;
        height = scrollY ? maxHeight * s : height + (scrollX ? bar : 0);

        ImGuiTableFlags flags = ImGuiTableFlags_SizingStretchProp | ImGuiTableFlags_NoSavedSettings |
                                ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_NoPadOuterX |
                                ImGuiTableFlags_NoPadInnerX;
        if (scrollX)
            flags |= ImGuiTableFlags_ScrollX;
        if (scrollY)
            flags |= ImGuiTableFlags_ScrollY;

        skin.Var(ImGuiStyleVar_CellPadding, ImVec2{});
        skin.Color(ImGuiCol_TableBorderLight, theme.border);
        skin.Color(ImGuiCol_TableBorderStrong, theme.border);
        skin.Color(ImGuiCol_ChildBg, {});
        if (!ImGui::BeginTable(
                "##grid", static_cast<int>(m_Columns.size()), flags,
                {m_Width, scrollX || scrollY ? height : 0}, scrollX ? m_MinWidth : 0
            ))
            return false;
        for (std::size_t i = 0; i < m_Columns.size(); ++i)
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, ColumnWidth(i));
        if (scrollY)
            ImGui::TableSetupScrollFreeze(0, 1);
        return true;
    }
} // namespace ImGida::Detail
