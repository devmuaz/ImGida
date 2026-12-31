#include <ImGida/Progress.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace ImGida {
    namespace {
        void Track(float value, std::string_view label, float width) {
            Detail::Skin skin("progress");
            const auto& [t, s] = skin.style;
            value = std::isfinite(value) ? std::clamp(value, 0.0f, 1.0f) : 0.0f;
            const float w = skin.Width(width);
            const float line = std::max(20 * s, ImGui::GetFontSize());
            const float caption = label.empty() ? 0 : line + 12 * s;
            ImGui::Dummy({w, caption + std::max(1.f, CurrentStyle().height.value_or(4.f) * s)});
            if (!ImGui::IsItemVisible())
                return;

            auto a = ImGui::GetItemRectMin();
            const auto b = ImGui::GetItemRectMax();
            auto& draw = *ImGui::GetWindowDrawList();
            if (!label.empty()) {
                char percent[12];
                std::snprintf(percent, sizeof(percent), "%.0f%%", value * 100);
                const float right = b.x - ImGui::CalcTextSize(percent).x;
                const float y = a.y + (line - ImGui::GetFontSize()) / 2;
                const ImVec4 clip{a.x, a.y, b.x, a.y + line};
                draw.AddText(
                    ImGui::GetFont(), ImGui::GetFontSize(), {std::max(a.x, right), y},
                    ImGui::GetColorU32(t.mutedText), percent, nullptr, 0, &clip
                );

                Detail::FontScope medium(t.mediumFont);
                const Detail::Label title(label);
                const auto text = title.Fit(std::max(0.f, right - a.x - 8 * s));
                text.Draw({a.x, y}, {a.x, a.y, a.x + text.width, a.y + line}, ImGui::GetColorU32(t.text));
                if (text.truncated)
                    title.ShowTooltip();
                a.y += caption;
            }

            // Clip the full rounded shape so a partial fill ends at a straight edge.
            if (value < 1)
                Detail::Pill(draw, a, b, ImGui::GetColorU32(t.neutral.resting.background));
            if (value > 0) {
                draw.PushClipRect(a, {a.x + w * value, b.y}, true);
                Detail::Pill(
                    draw, a, b,
                    ImGui::GetColorU32(
                        CurrentStyle().Resolve({}).foreground.value_or(t.accent.resting.background)
                    )
                );
                draw.PopClipRect();
            }
        }
    } // namespace

    void Progress(float value, std::string_view label, float width) {
        ComponentScope scope(Component::Progress);
        Track(value, label, width);
    }

    void Progress(std::string_view id, float value, std::string_view label, float width) {
        ComponentScope scope(Component::Progress);
        value = std::isfinite(value) ? std::clamp(value, 0.f, 1.f) : 0.f;
        Track(Animate(id, value), label, width);
    }
} // namespace ImGida
