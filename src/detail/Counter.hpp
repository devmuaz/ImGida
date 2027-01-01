#pragma once

#include "Primitives.hpp"
#include <algorithm>

namespace ImGida::Detail {
    // Non-interactive, compact count drawn inside a parent hit target.
    inline float Counter(std::string_view text, const Rect* bounds = nullptr) {
        if (text.empty())
            return 0;
        const auto& theme = CurrentTheme();
        const auto& host = ImGui::GetStyle();
        const float s = CurrentScale();
        FontScope font(theme.mediumFont, 11 * s / std::max(.001f, host.FontScaleDpi * host.FontScaleMain));
        const float height = std::max(17 * s, ImGui::GetFontSize() + 4 * s);
        const float width = std::max(height, Label(text).Width() + 10 * s);
        if (bounds && width <= bounds->Width() && height <= bounds->Height()) {
            const float right = bounds->max.x, top = bounds->Center().y - height * .5f;
            const Rect pill{{right - width, top}, {right, top + height}};
            Draw draw;
            draw.RoundedRect(pill, theme.text.Alpha(.09f), height * .5f);
            draw.TextCentered(pill, text, theme.mutedText);
        }
        return width;
    }
} // namespace ImGida::Detail
