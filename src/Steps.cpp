#include <ImGida/Steps.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Tooltip.hpp>
#include "detail/Icons.hpp"
#include "detail/Primitives.hpp"
#include <algorithm>
#include <string>

namespace ImGida {
    void Steps(
        std::string_view id,
        std::span<const std::string_view> labels,
        int current,
        const StepsOptions& options
    ) {
        if (labels.empty())
            return;

        const ComponentScope scope(Component::Steps, options.style);
        Detail::Skin skin(id);
        const auto& [t, s] = skin.style;
        const auto& style = scope.GetStyle();
        Detail::FontScope medium(t.mediumFont, Detail::RoleSize({nullptr, 13}));
        const float width = skin.Width(0);
        const float height = std::max(style.height.value_or(22.f) * s, ImGui::GetFontSize() + 6 * s);
        const auto start = ImGui::GetCursorScreenPos();
        if (!ImGui::IsRectVisible({width, height})) {
            ImGui::Dummy({width, height});
            return;
        }

        // Keep connector lengths equal even when localized step names differ greatly in width.
        const float count = static_cast<float>(labels.size());
        const float gap = std::max(0.f, style.gap.value_or(7.f)) * s;
        float occupied = count * height;
        for (auto text : labels)
            if (!text.empty())
                occupied += gap + Detail::Label(text).Width();
        const bool compact = occupied + (count - 1) * 28 * s > width;
        const float diameter = compact ? std::min(height, width / (count + (count - 1) * .4f)) : height;
        const float remaining = width - (compact ? diameter * count : occupied);
        const float connector = count > 1 ? remaining / (count - 1) : 0;
        const float inset = std::min(10 * s, connector * .22f);
        const float y = start.y + height / 2;
        const float textY = y - ImGui::GetFontSize() / 2;
        const auto active = static_cast<std::size_t>(std::max(0, current));
        const auto check = options.completedIcon ? options.completedIcon : Detail::Icons::Selected;
        const float icon = std::clamp(style.iconSize.value_or(14.f) * s, 0.f, diameter);
        const ImVec4 clip{start.x, start.y, start.x + width, start.y + height};

        ImGui::BeginGroup();
        auto& draw = *ImGui::GetWindowDrawList();
        draw.PushClipRect(start, {clip.z, clip.w}, true);
        float x = start.x + (count == 1 ? remaining / 2 : 0);
        for (std::size_t i = 0; i < labels.size(); ++i) {
            const ImVec2 center{x + diameter / 2, y};
            if (i < active) {
                draw.AddCircleFilled(center, diameter / 2, ImGui::GetColorU32(t.neutral.resting.background));
                check(draw, center, icon, ImGui::GetColorU32(t.neutral.resting.foreground));
            } else {
                const auto& accent = t.accent.resting;
                if (i == active)
                    draw.AddCircleFilled(center, diameter / 2, ImGui::GetColorU32(accent.background));
                else
                    draw.AddCircle(
                        center, (diameter - s) / 2, ImGui::GetColorU32(t.border.Mix(t.mutedText, .2f)), 0, s
                    );
                const auto number = std::to_string(i + 1);
                const float size = ImGui::CalcTextSize(number.c_str()).x;
                if (std::max(size, ImGui::GetFontSize()) + 2 * s <= diameter)
                    draw.AddText(
                        {center.x - size / 2, textY},
                        ImGui::GetColorU32(i == active ? accent.foreground : t.mutedText), number.c_str()
                    );
            }

            if (compact) {
                ImGui::SetCursorScreenPos({x, start.y});
                ImGui::Dummy({diameter, height});
                Tooltip(labels[i]);
            }
            x += diameter;
            if (!compact && !labels[i].empty()) {
                const Detail::Label label(labels[i]);
                label.Fit(label.Width())
                    .Draw({x + gap, textY}, clip, ImGui::GetColorU32(i == active ? t.text : t.mutedText));
                x += gap + label.Width();
            }
            if (i + 1 < labels.size()) {
                draw.AddLine({x + inset, y}, {x + connector - inset, y}, ImGui::GetColorU32(t.border), s);
                x += connector;
            }
        }
        draw.PopClipRect();
        ImGui::SetCursorScreenPos(start);
        ImGui::Dummy({width, height});
        ImGui::EndGroup();
    }
} // namespace ImGida
