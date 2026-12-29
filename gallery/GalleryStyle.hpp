#pragma once

#include <imgui.h>

namespace Gallery {
    // Colors used only by the browser. Samples keep the library's unmodified light or dark palette.
    struct Palette {
        ImU32 sidebar;
        ImU32 text;
        ImU32 muted;
        ImU32 rule;
        ImU32 accent;
        ImU32 selected;
        ImU32 hover;
        ImU32 dots;
        ImU32 editor;
    };

    constexpr Palette Colors(bool dark) {
        if (dark)
            return {IM_COL32(23, 25, 32, 255), IM_COL32(235, 237, 245, 255), IM_COL32(164, 172, 190, 255),
                    IM_COL32(48, 52, 65, 255), IM_COL32(145, 175, 255, 255), IM_COL32(37, 51, 85, 255),
                    IM_COL32(34, 38, 48, 255), IM_COL32(41, 44, 54, 255),    IM_COL32(17, 19, 25, 255)};
        return {IM_COL32(246, 248, 252, 255), IM_COL32(27, 34, 52, 255),    IM_COL32(96, 107, 129, 255),
                IM_COL32(223, 228, 238, 255), IM_COL32(46, 85, 204, 255),   IM_COL32(226, 234, 255, 255),
                IM_COL32(235, 239, 247, 255), IM_COL32(225, 230, 240, 255), IM_COL32(249, 250, 253, 255)};
    }

    inline void Rule(ImVec2 start, float width, ImU32 color, float scale) {
        ImGui::GetWindowDrawList()->AddRectFilled(start, {start.x + width, start.y + scale}, color);
    }
} // namespace Gallery
