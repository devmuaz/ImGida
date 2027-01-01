#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Badge.hpp>
#include <ImGida/Button.hpp>
#include <ImGida/Icon.hpp>
#include <ImGida/Spinner.hpp>

#include <algorithm>
#include <cmath>

namespace ImGida::Tests {
    void BadgeInteractions(float scale) {
        Host host;
        static ImVec2 glyph;
        static float glyphSize;
        static constexpr Icon probe = [](ImDrawList&, ImVec2 center, float diameter, ImU32) {
            glyph = center;
            glyphSize = diameter;
        };
        ImGuiID id = 0;
        ImVec2 center;
        int actions = 0;
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            // The link style has no fill. The only vertices here belong to the capital H.
            auto& draw = *ImGui::GetWindowDrawList();
            const int first = draw.VtxBuffer.Size;
            Badge("H", ButtonVariant::Link, probe);
            Check(draw.VtxBuffer.Size > first, "badge draws its label");
            float top = draw.VtxBuffer[first].pos.y, bottom = top;
            for (int i = first; i < draw.VtxBuffer.Size; ++i) {
                top = std::min(top, draw.VtxBuffer[i].pos.y);
                bottom = std::max(bottom, draw.VtxBuffer[i].pos.y);
            }
            Check(std::abs((top + bottom) / 2 - glyph.y) < 1, "badge cap height aligns with icon");

            const ImVec2 cursor = ImGui::GetCursorScreenPos();
            glyphSize = 0;
            const float measured = BadgeWidth("Save", probe);
            Check(
                glyphSize == 0 && ImGui::GetCursorScreenPos().y == cursor.y, "badge measurement is passive"
            );
            Badge("Save", ButtonVariant::Outline, probe);
            const auto size = ImGui::GetItemRectSize();
            Check(std::abs(measured * scale - size.x) <= .01f, "badge width includes the glyph insets");
            Check(size.y == 20 * scale && glyphSize == 12 * scale, "badge and icon scale once");
            Check(
                glyph.x - glyphSize / 2 - ImGui::GetItemRectMin().x == 7 * scale,
                "badge applies the smaller inset on the leading icon side"
            );

            Badge("Save", ButtonVariant::Outline, probe, IconPosition::Trailing);
            Check(
                ImGui::GetItemRectSize().x == size.x &&
                    ImGui::GetItemRectMax().x - glyph.x - glyphSize / 2 == 7 * scale,
                "trailing icon mirrors the inset and preserves badge width"
            );

            Badge("Save");
            Check(
                std::abs(BadgeWidth("Save") * scale - ImGui::GetItemRectSize().x) <= .01f,
                "plain badge agrees with measurement"
            );
            Check(
                size.x - ImGui::GetItemRectSize().x == 14 * scale,
                "adding a 12px icon and 4px gap reduces padding by 2px"
            );

            if (Badge(
                    "bookmark", actions ? "Saved" : "Save", ButtonVariant::Outline, probe,
                    IconPosition::Trailing
                ))
                ++actions;
            center = ImGui::GetItemRectMin();
            center.x += ImGui::GetItemRectSize().x / 2;
            center.y += ImGui::GetItemRectSize().y / 2;
            Check(glyph.x > center.x && glyph.y == center.y, "clickable badge centers trailing icon");
            if (!id)
                id = ImGui::GetItemID();
            Check(id && id == ImGui::GetItemID(), "badge keeps ID across label changes");

            const int before = draw.VtxBuffer.Size;
            SpinnerIcon(draw, {400, 100}, 12 * scale, IM_COL32_WHITE);
            Check(
                draw.VtxBuffer.Size > before && ImGui::GetItemID() == id,
                "spinner callback draws without submitting a new item"
            );
        };
        host.Frame(body);
        host.Click(center, body);
        Check(actions == 1, "badge activates once on click");
        host.Key(ImGuiKey_Tab, body);
        Check(host.io.NavVisible, "Tab enables keyboard navigation for the badge");
        host.Key(ImGuiKey_Space, body);
        Check(actions == 2, "badge activates once on Space");
        host.Key(ImGuiKey_Enter, body);
        Check(actions == 3, "badge activates once on Enter");

        host.Frame([&] {
            ThemeScope scope(DarkTheme(), scale);
            const auto dot = Color::Hex("#71BA2C");
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const auto first = vertices.Size;
            const float width = StatusBadgeWidth("Running");
            Check(vertices.Size == first, "measuring a status badge is passive");
            StatusBadge("Running", dot, false);
            Check(
                std::abs(ImGui::GetItemRectSize().x - width * scale) < .01f,
                "measured status width includes dot and gap"
            );
            bool colored = false, muted = false;
            for (int i = first; i < vertices.Size; ++i) {
                colored |= vertices[i].col == ImGui::GetColorU32(dot);
                muted |= vertices[i].col == ImGui::GetColorU32(CurrentTheme().mutedText);
            }
            Check(colored && muted, "status dot and label support different colors");
        });
    }

    void BadgeLink(float scale) {
        Host host;
        static ImVec2 glyph;
        static constexpr Icon probe = [](ImDrawList&, ImVec2 center, float, ImU32) {
            glyph = center;
        };
        ImVec2 center{};
        int clicks = 0;
        int vertices = 0;
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            const auto& buffer = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = buffer.Size;
            clicks += Badge("docs", "Documentation", ButtonVariant::Link, probe);
            vertices = buffer.Size - first;
            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            center = {(a.x + b.x) / 2, (a.y + b.y) / 2};
            Check(glyph.x > a.x && glyph.x < center.x, "clickable badge defaults to a leading icon");
        };
        host.Frame(body);
        const int resting = vertices;
        host.io.AddMousePosEvent(center.x, center.y);
        host.Frame(body);
        Check(vertices > resting && clicks == 0, "a hovered link draws an underline without activating");
        host.Click(center, body);
        Check(clicks == 1, "a link badge activates once on click");
    }
} // namespace ImGida::Tests
