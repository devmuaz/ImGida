#pragma once

#include <ImGida/Types.hpp>
#include <functional>
#include <span>

namespace ImGida {
    /// Append primitives to a borrowed Dear ImGui draw list without advancing layout or handling input.
    /// Use screen coordinates and screen pixels for all lengths. Colors include the current style alpha.
    class Draw {
      public:
        /// Use the current window's draw list for this frame.
        Draw();

        /// Borrow a specific list, such as the foreground draw list, for the duration of drawing.
        explicit Draw(ImDrawList& draw) : m_List(&draw) {
        }

        /// Access the same list for native drawing commands. Ownership stays with the caller or Dear ImGui.
        ImDrawList& Native() const {
            return *m_List;
        }

        /// Stroke the segment from a to b. Nonpositive thickness skips the stroke.
        void Line(Vec2 a, Vec2 b, Color color, float thickness = 1) const;

        /// Fill a rectangle. A nonpositive corner radius gives square corners.
        void RoundedRect(Rect rect, Color fill, float radius = 0) const;

        /// Stroke the perimeter of a rectangle, leaving the interior transparent.
        void Outline(Rect rect, Color color, float radius = 0, float thickness = 1) const;

        /// Fill a disk of positive radius around center.
        void Circle(Vec2 center, float radius, Color fill) const;

        /// Stroke a circle of positive radius using the given line thickness.
        void Ring(Vec2 center, float radius, Color color, float thickness = 1) const;

        /// Fill the triangle formed by three vertices in clockwise screen order.
        void Triangle(Vec2 a, Vec2 b, Vec2 c, Color fill) const;

        /// Fill from left to right, or from top to bottom when vertical is true.
        void Gradient(Rect rect, Color from, Color to, bool vertical = false) const;

        /// Connect at least two points in order. Set closed to join the last point back to the first.
        /// This strokes and clears the native list's current path. Finish any pending path first.
        void Polyline(
            std::span<const Vec2> points,
            Color color,
            float thickness = 1,
            bool closed = false
        ) const;

        /// Draw UTF-8 text at its top-left position with the current font and no automatic wrapping.
        void Text(Vec2 position, std::string_view text, Color color) const;

        /// Center UTF-8 text on both axes and clip it to the supplied bounds.
        void TextCentered(Rect bounds, std::string_view text, Color color) const;

        /// Map the entire texture to bounds and multiply by tint. The default white preserves its colors.
        /// Keep the texture alive until the renderer consumes this frame.
        void Image(ImTextureRef texture, Rect bounds, Color tint = {1, 1, 1, 1}) const;

        /// Intersect this list's clip rectangle with rect for the synchronous callback, then restore it.
        /// Skip the callback if rect has nonpositive width or height. Input and layout are unaffected.
        void Clip(Rect rect, const std::function<void()>& content) const;

      private:
        ImDrawList* m_List;
    };
} // namespace ImGida
