#pragma once

#include <ImGida/Types.hpp>
#include <functional>
#include <span>

namespace ImGida {
    /// Immediate drawing in screen coordinates. Thicknesses, radii and bounds are in screen pixels.
    class Draw {
      public:
        Draw();

        explicit Draw(ImDrawList& draw) : m_List(&draw) {
        }

        ImDrawList& Native() const {
            return *m_List;
        }

        void Line(Vec2 a, Vec2 b, Color color, float thickness = 1) const;
        void RoundedRect(Rect rect, Color fill, float radius = 0) const;
        void Outline(Rect rect, Color color, float radius = 0, float thickness = 1) const;
        void Circle(Vec2 center, float radius, Color fill) const;
        void Ring(Vec2 center, float radius, Color color, float thickness = 1) const;
        void Triangle(Vec2 a, Vec2 b, Vec2 c, Color fill) const;
        void Gradient(Rect rect, Color from, Color to, bool vertical = false) const;
        void Polyline(
            std::span<const Vec2> points,
            Color color,
            float thickness = 1,
            bool closed = false
        ) const;
        void Text(Vec2 position, std::string_view text, Color color) const;
        void TextCentered(Rect bounds, std::string_view text, Color color) const;
        void Image(ImTextureRef texture, Rect bounds, Color tint = {1, 1, 1, 1}) const;
        void Clip(Rect rect, const std::function<void()>& content) const;

      private:
        ImDrawList* m_List;
    };
} // namespace ImGida
