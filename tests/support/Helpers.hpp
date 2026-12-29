#pragma once

#include "Check.hpp"

#include <ImGida/Composition.hpp>
#include <imgui.h>
#include <algorithm>

namespace ImGida::Tests {
    inline constexpr Option choices[] = {{"a", "Alpha"},
                                         {"ab", "Alpine", true},
                                         {"b", "Beta"},
                                         {"g", "Gamma"}};

    inline void TestIcon(ImDrawList& draw, ImVec2 center, float size, ImU32 tint) {
        const float half = size * .5f;
        draw.AddRectFilled({center.x - half, center.y - half}, {center.x + half, center.y + half}, tint);
    }

    // Approximate edge normalization on x86 can push antialiased vertices just past the fringe.
    inline float BorderFringe(float scale) {
        return std::max(1.f, scale) + .01f;
    }

    // Inspect only geometry emitted by the submitted item.
    inline bool FocusBorder(const Content& submit, ImVec4 color) {
        auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
        const int start = vertices.Size;
        submit();
        const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        const auto ink = ImGui::GetColorU32(color);
        bool border = false;
        const float fringe = BorderFringe(ImGui::GetStyle().FontScaleDpi);
        for (int i = start; i < vertices.Size; ++i) {
            const auto& v = vertices[i];
            if (!(v.col & IM_COL32_A_MASK))
                continue;
            Check(
                v.pos.x >= a.x - fringe && v.pos.x <= b.x + fringe && v.pos.y >= a.y - fringe &&
                    v.pos.y <= b.y + fringe,
                "focus does not draw a shadow outside the item"
            );
            border |= v.col == ink;
        }
        return border;
    }
} // namespace ImGida::Tests
