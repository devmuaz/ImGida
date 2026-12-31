#include <ImGida/Icon.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Icon.hpp"
#include "detail/ThemeSelection.hpp"
#include <cmath>
#include <numbers>

namespace ImGida {
    namespace Detail {
        void Spin(Icon icon, ImDrawList& draw, ImVec2 center, float diameter, ImU32 color) {
            const int first = draw.VtxBuffer.Size;
            icon(draw, center, diameter, color);
            if (!CurrentTheme().motion.enabled)
                return;
            const float angle =
                static_cast<float>(std::fmod(ImGui::GetTime(), 1.0)) * 2 * std::numbers::pi_v<float>;
            const float sine = std::sin(angle), cosine = std::cos(angle);
            for (int i = first; i < draw.VtxBuffer.Size; ++i) {
                auto& p = draw.VtxBuffer[i].pos;
                const float x = p.x - center.x, y = p.y - center.y;
                p = {center.x + cosine * x - sine * y, center.y + sine * x + cosine * y};
            }
        }

        void SubmitIcon(Icon icon, float diameter, std::optional<ImVec4> foreground, bool rotate) {
            const auto [t, s] = Detail::ThemeSelection::Current();
            const float size = CurrentStyle().iconSize.value_or(diameter) * s;
            if (!icon || !(size > 0) || !std::isfinite(size))
                return;
            ImGui::Dummy({size, size});
            if (ImGui::IsItemVisible()) {
                const auto p = ImGui::GetItemRectMin();
                const ImVec2 center{p.x + size / 2, p.y + size / 2};
                const ImU32 color = ImGui::GetColorU32(foreground.value_or(t.text));
                auto& draw = *ImGui::GetWindowDrawList();
                if (rotate)
                    Spin(icon, draw, center, size, color);
                else
                    icon(draw, center, size, color);
            }
        }
    } // namespace Detail

    void DrawIcon(Icon icon, float diameter, std::optional<ImVec4> foreground) {
        ComponentScope componentScope(Component::Icon);
        Detail::SubmitIcon(icon, diameter, foreground, false);
    }
} // namespace ImGida
