#pragma once

#include "SplitterStyle.hpp"

namespace Gallery {
    struct Palette {
        SplitterStyle split;
        ImU32 sidebar = ImGui::ColorConvertFloat4ToU32(split.sidebar);
        ImU32 rule = ImGui::ColorConvertFloat4ToU32(split.rule);
        ImU32 accent = ImGui::ColorConvertFloat4ToU32(split.accent);
        ImU32 text;
        ImU32 muted;
        ImU32 dots;
        ImU32 editor;
    };

    inline Palette Colors(bool dark) {
        return {.split = {dark},
                .text = dark ? IM_COL32(235, 237, 245, 255) : IM_COL32(27, 34, 52, 255),
                .muted = dark ? IM_COL32(164, 172, 190, 255) : IM_COL32(96, 107, 129, 255),
                .dots = dark ? IM_COL32(41, 44, 54, 255) : IM_COL32(225, 230, 240, 255),
                .editor = dark ? IM_COL32(17, 19, 25, 255) : IM_COL32(249, 250, 253, 255)};
    }

    inline void Rule(ImVec2 start, float width, ImU32 color, float scale) {
        ImGui::GetWindowDrawList()->AddRectFilled(start, {start.x + width, start.y + scale}, color);
    }
} // namespace Gallery
