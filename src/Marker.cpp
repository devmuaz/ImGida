#include <ImGida/Marker.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include <algorithm>
#include <cmath>

namespace ImGida {
    static bool DrawMarker(
        std::string_view text,
        const MarkerOptions& options,
        bool interactive,
        const Content& slot = {}
    ) {
        const auto [t, s] = Detail::ThemeSelection::Current();
        const float room = ImGui::GetContentRegionAvail().x;
        if (room <= 0)
            return false;
        const bool separated = options.variant == MarkerVariant::Separator;
        const bool bordered = options.variant == MarkerVariant::Border;
        const bool stacked = options.orientation == Orientation::Vertical;
        const bool centered = stacked || separated;
        const float line = std::max(20 * s, ImGui::GetFontSize());
        const float icon = options.icon || slot ? 16 * s : 0;
        const float media = icon + (icon > 0 && !text.empty() ? 8 * s : 0);
        const float indent = stacked ? 0 : media;
        const float available = std::max(1.f, room - indent);
        const auto label = Detail::TextBlock(text, available, line, true);
        const float width = stacked ? std::max(icon, label.x) : indent + label.x;
        const float height = stacked ? media + label.y : std::max(icon, label.y);
        const ImVec2 size{centered || bordered ? room : std::min(room, width),
                          std::ceil(height + (bordered ? 9 * s : 0))};
        if (size.x <= 0 || size.y <= 0)
            return false;

        if (slot)
            ImGui::BeginGroup();
        bool pressed = false;
        if (interactive)
            pressed = ImGui::InvisibleButton("##marker", size, ImGuiButtonFlags_EnableNav);
        else
            ImGui::Dummy(size);
        const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        const float left = a.x + (centered ? std::max(0.f, (size.x - width) / 2) : 0);
        const ImVec2 center{stacked ? a.x + size.x / 2 : left + icon / 2,
                            a.y + (stacked ? icon : height) / 2};
        if (ImGui::IsItemVisible()) {
            auto& draw = *ImGui::GetWindowDrawList();
            const bool hovered = interactive && ImGui::IsItemHovered();
            const bool focused = interactive && Detail::KeyboardFocusVisible();
            if (hovered)
                ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            if (focused)
                Detail::FocusBorder(
                    {a.x - 3 * s, a.y - 2 * s}, {b.x + 3 * s, b.y + 2 * s}, 5 * s, t.focus, s
                );
            const auto ink = ImGui::GetColorU32(hovered || focused ? t.text : t.mutedText);
            const auto rule = ImGui::GetColorU32(t.border);
            if (bordered)
                draw.AddRectFilled({a.x, b.y - s}, b, rule);
            if (separated && left > a.x + 12 * s) {
                const float y = a.y + std::floor((height - s) / 2);
                draw.AddRectFilled({a.x, y}, {left - 12 * s, y + s}, rule);
                draw.AddRectFilled({left + width + 12 * s, y}, {b.x, y + s}, rule);
            }
            draw.PushClipRect(a, b, true);
            if (options.icon)
                options.icon(draw, center, icon, ink);
            const ImVec2 pos{a.x + indent, a.y + (stacked ? media : 0)};
            const int start = draw.VtxBuffer.Size;
            Detail::TextBlock(text, available, line, true, pos, ink, centered, options.underline ? s : 0);
            if (options.shimmer)
                Detail::Shimmer(draw, start, left + indent, label.x, s);
            draw.PopClipRect();
        }
        if (slot) {
            ImGui::SetCursorScreenPos({center.x - icon / 2, center.y - icon / 2});
            slot();
            ImGui::EndGroup();
        }
        return pressed;
    }

    void Marker(std::string_view text, MarkerVariant variant, const Content& icon) {
        ComponentScope componentScope(Component::Marker);
        DrawMarker(text, {.variant = variant}, false, icon);
    }

    void Marker(std::string_view text, const MarkerOptions& options) {
        ComponentScope componentScope(Component::Marker, options.style);
        DrawMarker(text, options, false);
    }

    bool MarkerButton(std::string_view id, std::string_view text, const MarkerOptions& options) {
        ComponentScope componentScope(Component::Marker, options.style);
        const Detail::ControlScope scope(id, 0, {}, false);
        return DrawMarker(text, options, true);
    }
} // namespace ImGida
