#include <ImGida/Avatar.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace ImGida {
    namespace {
        void DrawAvatar(
            const AvatarSource& source,
            ImVec2 center,
            float radius,
            const Theme& theme,
            float scale,
            bool overflow = false,
            Icon icon = nullptr
        ) {
            auto& draw = *ImGui::GetWindowDrawList();
            if (source.image.GetTexID()) {
                // AddImageRounded clamps its radius below half the side. Map the texture
                // onto the same antialiased circle used by the fallback and group rings.
                draw.PushTexture(source.image);
                const int start = draw.VtxBuffer.Size;
                draw.AddCircleFilled(
                    center, radius, ImGui::GetColorU32(ImVec4{1, 1, 1, 1}), Detail::CircleSegments
                );
                for (int i = start; i < draw.VtxBuffer.Size; ++i) {
                    auto& v = draw.VtxBuffer[i];
                    const float u = std::clamp(.5f + (v.pos.x - center.x) / (2 * radius), 0.f, 1.f);
                    const float vCoord = std::clamp(.5f + (v.pos.y - center.y) / (2 * radius), 0.f, 1.f);
                    v.uv = {std::lerp(source.uvMin.x, source.uvMax.x, u),
                            std::lerp(source.uvMin.y, source.uvMax.y, vCoord)};
                }
                draw.PopTexture();
                return;
            }
            draw.AddCircleFilled(
                center, radius, ImGui::GetColorU32(theme.neutral.resting.background), Detail::CircleSegments
            );
            const auto ink = ImGui::GetColorU32(overflow ? theme.mutedText : theme.text);
            if (icon) {
                icon(draw, center, radius, ink);
                return;
            }
            const float fontSize = ImGui::GetStyle().FontSizeBase;
            Detail::FontScope face(nullptr, radius < 14 * scale ? fontSize * 12 / 14 : fontSize);
            const auto label = Detail::Label(source.initials).Fit(std::max(0.f, 2 * radius - 4 * scale));
            label.Draw(
                {center.x - label.width / 2, center.y - ImGui::GetFontSize() / 2},
                {center.x - radius, center.y - radius, center.x + radius, center.y + radius}, ink
            );
        }
    } // namespace

    void Avatar(std::string_view initials, ImTextureRef image, float diameter, ImVec2 uvMin, ImVec2 uvMax) {
        ComponentScope componentScope(Component::Avatar);
        const auto [t, s] = Detail::ThemeSelection::Current();
        const float d = std::max(1.f, diameter * s);
        ImGui::Dummy({d, d});
        if (ImGui::IsItemVisible()) {
            const auto a = ImGui::GetItemRectMin();
            DrawAvatar({initials, image, uvMin, uvMax}, {a.x + d / 2, a.y + d / 2}, d / 2, t, s);
        }
    }

    bool AvatarButton(std::string_view id, const AvatarSource& source, float diameter) {
        ComponentScope componentScope(Component::Avatar);
        Detail::Skin skin(id);
        const auto& [t, s] = skin.style;
        const float d = std::max(1.f, diameter * s);
        skin.Color(ImGuiCol_NavCursor, {});
        const bool activated = ImGui::InvisibleButton("avatar", {d, d}, ImGuiButtonFlags_EnableNav);
        if (ImGui::IsItemVisible()) {
            const auto a = ImGui::GetItemRectMin();
            const ImVec2 center{a.x + d / 2, a.y + d / 2};
            DrawAvatar(source, center, d / 2, t, s);
            if (Detail::KeyboardFocusVisible())
                ImGui::GetWindowDrawList()->AddCircle(
                    center, d / 2 + 2 * s, ImGui::GetColorU32(t.focus), Detail::CircleSegments, s
                );
        }
        return activated;
    }

    void AvatarBadge(ImVec4 color, Icon icon) {
        ComponentScope componentScope(Component::Avatar, {}, false);
        if (!ImGui::IsItemVisible())
            return;
        const auto [t, s] = Detail::ThemeSelection::Current();
        const auto b = ImGui::GetItemRectMax();
        const float r = ImGui::GetItemRectSize().y * (5.f / 32);
        const ImVec2 c{b.x - r, b.y - r};
        auto& draw = *ImGui::GetWindowDrawList();
        draw.AddCircleFilled(c, r + 2 * s, ImGui::GetColorU32(t.canvas), Detail::CircleSegments);
        draw.AddCircleFilled(c, r, ImGui::GetColorU32(color), Detail::CircleSegments);
        if (icon)
            icon(draw, c, r * 1.6f, ImGui::GetColorU32(t.accent.resting.foreground));
    }

    void AvatarGroup(
        std::span<const AvatarSource> people,
        int additional,
        float diameter,
        Icon trailingIcon,
        std::optional<float> overlap
    ) {
        ComponentScope componentScope(Component::Avatar);
        const bool overflow = additional > 0 || trailingIcon;
        const auto count = people.size() + overflow;
        if (!count)
            return;
        const auto [t, s] = Detail::ThemeSelection::Current();
        const float d = std::max(1.f, diameter * s);
        const float step = overlap ? d - std::clamp(*overlap * s, 0.f, d) : d * .75f;
        ImGui::Dummy({d + step * (count - 1), d});
        if (!ImGui::IsItemVisible())
            return;
        const auto start = ImGui::GetItemRectMin();
        ImVec2 center{start.x + d / 2, start.y + d / 2};
        auto circle = [&](const AvatarSource& source, bool last) {
            ImGui::GetWindowDrawList()->AddCircleFilled(
                center, d / 2 + 2 * s, ImGui::GetColorU32(t.canvas), Detail::CircleSegments
            );
            DrawAvatar(source, center, d / 2, t, s, last, last ? trailingIcon : nullptr);
            center.x += step;
        };
        for (const auto& person : people)
            circle(person, false);
        if (overflow) {
            char text[16];
            std::snprintf(text, sizeof(text), "+%d", additional);
            circle({text}, true);
        }
    }
} // namespace ImGida
