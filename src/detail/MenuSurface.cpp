#include "MenuSurface.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

namespace ImGida::Detail {
    void MenuSurface(Skin& skin) {
        skin.Surface();
        auto& [t, s] = skin.style;
        skin.Color(ImGuiCol_Border, t.border);
        skin.Var(ImGuiStyleVar_WindowPadding, {4 * s, 4 * s});
        skin.Var(ImGuiStyleVar_ItemSpacing, {0, 0});
        skin.Var(ImGuiStyleVar_PopupRounding, t.metrics.popupRadius * s);
        skin.Var(ImGuiStyleVar_PopupBorderSize, t.metrics.borderWidth * s);
    }

    void MenuContents(const Content& items, MenuKind kind, bool submenu) {
        Skin content("content");
        MenuSurface(content);
        MenuBody(items, kind, submenu);
    }

    void MenuShadow(bool large) {
        MenuShadow(ImGui::GetWindowPos(), ImGui::GetWindowSize(), large);
    }

    void MenuShadow(ImVec2 a, ImVec2 size, bool large) {
        const auto [theme, scale] = ThemeSelection::Current();
        const ImVec2 b{a.x + size.x, a.y + size.y};
        const float radius = std::min({ImGui::GetStyle().PopupRounding, size.x / 2, size.y / 2});
        auto& draw = *ImGui::GetWindowDrawList();
        auto* viewport = ImGui::GetMainViewport();
        draw.PushClipRect(
            viewport->Pos, {viewport->Pos.x + viewport->Size.x, viewport->Pos.y + viewport->Size.y}, false
        );

        // Distances are logical pixels. Side and bottom opacities are in 8-bit alpha units.
        struct Stop {
            float distance, sideAlpha, bottomAlpha;
        };

        // Medium combines 6/4 px blurs at 4/2 px offsets. Large uses 15/6 at 10/4.
        static constexpr Stop medium[] = {{0, 12, 34}, {1, 8, 27}, {2, 4, 21}, {3, 2, 15},
                                          {5, 0, 6},   {7, 0, 2},  {10, 0, 0}};
        static constexpr Stop elevated[] = {{0, 11, 33}, {2, 7, 25}, {4, 5, 19}, {8, 2, 11},
                                            {12, 1, 6},  {18, 0, 2}, {24, 0, 0}};
        const auto& stops = large ? elevated : medium;
        constexpr unsigned segments = 8;
        constexpr unsigned perimeter = 4 * (segments + 1);
        static const auto normals = [] {
            std::array<ImVec2, perimeter> result{};
            for (unsigned i = 0; i < perimeter; ++i) {
                const unsigned corner = i / (segments + 1);
                const float fraction = float(i % (segments + 1)) / segments;
                const float angle = (corner + fraction - 1) * std::numbers::pi_v<float> / 2;
                result[i] = {std::cos(angle), std::sin(angle)};
            }
            return result;
        }();
        const ImVec2 centers[] = {{b.x - radius, a.y + radius},
                                  {b.x - radius, b.y - radius},
                                  {a.x + radius, b.y - radius},
                                  {a.x + radius, a.y + radius}};
        // A separate outer ring covers the first logical pixel. Only its edge smoothing
        // depends on framebuffer density, keeping the stroke crisp on Retina displays.
        ImVec4 ring = theme.text;
        ring.w *= .10f;
        const auto ink = ImGui::GetColorU32(ring);
        const auto density = ImGui::GetIO().DisplayFramebufferScale;
        const float fringe = std::min(scale / 2, .5f / std::max({1.f, density.x, density.y}));
        constexpr unsigned stride = std::size(medium) + 3;
        const auto uv = ImGui::GetFontTexUvWhitePixel();
        const unsigned first = draw.VtxBuffer.Size;
        draw.PrimReserve(perimeter * (stride - 2) * 6, perimeter * stride);
        const unsigned base = first - draw.CmdBuffer.back().VtxOffset;
        for (unsigned i = 0; i < perimeter; ++i) {
            const auto center = centers[i / (segments + 1)];
            const auto normal = normals[i];
            const auto vertex = [&](float distance, ImU32 color) {
                const float r = radius + distance;
                draw.PrimWriteVtx({center.x + r * normal.x, center.y + r * normal.y}, uv, color);
            };
            for (const auto& stop : stops) {
                const float alpha = normal.y < 0 ? stop.sideAlpha * (1 + normal.y)
                                                 : std::lerp(stop.sideAlpha, stop.bottomAlpha, normal.y);
                vertex(stop.distance * scale, ImGui::GetColorU32(ImVec4{0, 0, 0, alpha / 255}));
            }
            vertex(0, ink);
            vertex(scale - fringe, ink);
            vertex(scale + fringe, ink & ~IM_COL32_A_MASK);

            // Connect adjacent cross sections, leaving the shadow and ring as separate strips.
            const unsigned next = (i + 1) % perimeter;
            for (unsigned j = 0; j + 1 < stride; ++j) {
                if (j + 1 == std::size(stops))
                    continue;
                const unsigned u = base + i * stride + j, v = base + next * stride + j;
                for (unsigned index : {u, u + 1, v, v, u + 1, v + 1})
                    draw.PrimWriteIdx(static_cast<ImDrawIdx>(index));
            }
        }
        draw.PopClipRect();
    }

    void HideNativeMenu(Skin& skin) {
        skin.Color(ImGuiCol_Text, {});
        skin.Color(ImGuiCol_HeaderHovered, {});
        skin.Color(ImGuiCol_Header, {});
        skin.Color(ImGuiCol_HeaderActive, {});
        skin.Color(ImGuiCol_NavCursor, {});
    }

    std::string_view VisibleMenuLabel(const char* label) {
        std::string_view text(label);
        return text.substr(0, text.find("##"));
    }
} // namespace ImGida::Detail
