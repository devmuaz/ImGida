#pragma once

#include "Primitives.hpp"
#include <ImGida/Table.hpp>

namespace ImGida::Detail {

    inline float TableCellOffset(TableAlign align, float extra) {
        return align == TableAlign::Right ? extra : align == TableAlign::Center ? extra / 2 : 0;
    }

    // A scrolling table needs its outer height before BeginTable. Use the same column
    // allocation for measuring the rows and setting up Dear ImGui's stretch weights.
    class TableGrid {
      public:
        TableGrid(
            std::span<const TableColumn> columns,
            float width,
            float scale,
            float minWidth = 0,
            bool hasActions = false
        );

        float ColumnWidth(std::size_t index) const;
        bool NeedsHeight(float maxHeight) const;
        bool Begin(Skin& skin, float height, float maxHeight = 0, bool fillHeight = false);

      private:
        float Minimum(std::size_t index) const;

        std::span<const TableColumn> m_Columns;
        float m_Width;
        float m_Scale;
        float m_MinWidth;
        bool m_HasActions;
        float m_Required = 0;
        float m_Weights = 0;
        float m_Extra;
    };

    // Draw inside an already submitted item. Returns whether the text was shortened.
    bool DrawTableCellText(
        std::string_view value,
        TableAlign align,
        bool medium,
        Rect bounds,
        const ThemeSelection& style,
        std::optional<ImVec4> textColor
    );

    void TableCellText(
        std::string_view value,
        TableAlign align,
        bool medium,
        ImVec2 size,
        const ThemeSelection& style,
        std::optional<ImVec4> textColor = {}
    );

} // namespace ImGida::Detail
