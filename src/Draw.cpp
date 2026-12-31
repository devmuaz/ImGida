#include <ImGida/Draw.hpp>
#include <algorithm>

namespace ImGida {
    Draw::Draw() : Draw(*ImGui::GetWindowDrawList()) {
    }

    void Draw::Line(Vec2 a, Vec2 b, Color color, float thickness) const {
        if (thickness > 0)
            Native().AddLine(a, b, ImGui::GetColorU32(color), thickness);
    }

    void Draw::RoundedRect(Rect rect, Color fill, float radius) const {
        if (rect.Width() > 0 && rect.Height() > 0)
            Native().AddRectFilled(rect.min, rect.max, ImGui::GetColorU32(fill), std::max(0.f, radius));
    }

    void Draw::Outline(Rect rect, Color color, float radius, float thickness) const {
        if (rect.Width() > 0 && rect.Height() > 0 && thickness > 0)
            Native().AddRect(
                rect.min, rect.max, ImGui::GetColorU32(color), std::max(0.f, radius), 0, thickness
            );
    }

    void Draw::Circle(Vec2 center, float radius, Color fill) const {
        if (radius > 0)
            Native().AddCircleFilled(center, radius, ImGui::GetColorU32(fill));
    }

    void Draw::Ring(Vec2 center, float radius, Color color, float thickness) const {
        if (radius > 0 && thickness > 0)
            Native().AddCircle(center, radius, ImGui::GetColorU32(color), 0, thickness);
    }

    void Draw::Triangle(Vec2 a, Vec2 b, Vec2 c, Color fill) const {
        Native().AddTriangleFilled(a, b, c, ImGui::GetColorU32(fill));
    }

    void Draw::Gradient(Rect rect, Color from, Color to, bool vertical) const {
        const auto a = ImGui::GetColorU32(from), b = ImGui::GetColorU32(to);
        Native().AddRectFilledMultiColor(rect.min, rect.max, a, vertical ? a : b, b, vertical ? b : a);
    }

    void Draw::Polyline(std::span<const Vec2> points, Color color, float thickness, bool closed) const {
        if (points.size() < 2 || thickness <= 0)
            return;
        for (const auto& p : points)
            Native().PathLineTo(p);
        Native().PathStroke(
            ImGui::GetColorU32(color), closed ? ImDrawFlags_Closed : ImDrawFlags_None, thickness
        );
    }

    void Draw::Text(Vec2 position, std::string_view text, Color color) const {
        if (!text.empty())
            Native().AddText(position, ImGui::GetColorU32(color), text.data(), text.data() + text.size());
    }

    void Draw::TextCentered(Rect bounds, std::string_view text, Color color) const {
        if (text.empty())
            return;
        const auto size = ImGui::CalcTextSize(text.data(), text.data() + text.size());
        const auto center = bounds.Center();
        Clip(bounds, [&] { Text({center.x - size.x * .5f, center.y - size.y * .5f}, text, color); });
    }

    void Draw::Image(ImTextureRef texture, Rect bounds, Color tint) const {
        Native().AddImage(texture, bounds.min, bounds.max, {0, 0}, {1, 1}, ImGui::GetColorU32(tint));
    }

    void Draw::Clip(Rect rect, const std::function<void()>& content) const {
        if (!content || rect.Width() <= 0 || rect.Height() <= 0)
            return;
        Native().PushClipRect(rect.min, rect.max, true);

        struct Restore {
            ImDrawList& draw;

            ~Restore() {
                draw.PopClipRect();
            }
        } restore{Native()};

        content();
    }
} // namespace ImGida
