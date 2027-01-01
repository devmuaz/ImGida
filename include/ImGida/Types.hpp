#pragma once

#include <imgui.h>
#include <optional>
#include <string_view>

namespace ImGida {
    /// A point or size compatible with ImVec2. Layout APIs take logical units, while Draw and
    /// Interaction::bounds use screen coordinates. Converting between vector types preserves the units.
    struct Vec2 : ImVec2 {
        /// Construct a zero vector or supply x and y.
        using ImVec2::ImVec2;

        /// Copy both coordinates from a native Dear ImGui vector.
        constexpr Vec2(ImVec2 value) : ImVec2(value) {
        }
    };

    /// Axis-aligned rectangle. All operations use the same units as the two supplied corners.
    struct Rect {
        /// Top-left corner, included in the rectangle.
        Vec2 min{};

        /// Bottom-right corner, excluded by Contains.
        Vec2 max{};

        /// Horizontal extent. Inverted horizontal bounds give a negative width.
        constexpr float Width() const {
            return max.x - min.x;
        }

        /// Vertical extent. Inverted vertical bounds give a negative height.
        constexpr float Height() const {
            return max.y - min.y;
        }

        /// Midpoint between the two corners.
        constexpr Vec2 Center() const {
            return {(min.x + max.x) * .5f, (min.y + max.y) * .5f};
        }

        /// Test a point, including the left and top edges and excluding the right and bottom edges.
        constexpr bool Contains(Vec2 point) const {
            return point.x >= min.x && point.y >= min.y && point.x < max.x && point.y < max.y;
        }

        /// Return a copy with all edges moved inward by amount. Negative values expand the rectangle.
        /// The result can have inverted bounds when the inset exceeds half an extent.
        constexpr Rect Inset(float amount) const {
            return {{min.x + amount, min.y + amount}, {max.x - amount, max.y - amount}};
        }
    };

    /// Symmetric insets in logical pixels.
    struct Padding {
        /// Inset on each of the left and right sides.
        float x = 0;

        /// Inset on each of the top and bottom sides.
        float y = 0;
    };

    /// Default gaps and insets shared by layouts, in logical pixels.
    struct Spacing {
        /// Tight spacing within a group, such as a navigation section.
        float small = 4;

        /// Default gap between adjacent controls in a row or stack.
        float medium = 8;

        /// Larger inset or gap, such as the padding inside a card.
        float large = 16;
    };

    /// Horizontal placement within the available width.
    enum class Alignment {
        /// Align left and use the natural text width unless an explicit width is set.
        Start,

        /// Center each line within the allocated width.
        Center,

        /// Align each line to the right edge.
        End,

        /// Fill the available width and keep the text left-aligned.
        Stretch
    };

    /// Straight-alpha sRGB. The components x, y, z, w are red, green, blue and alpha in [0, 1].
    struct Color : ImVec4 {
        /// Construct transparent black or supply red, green, blue and alpha.
        using ImVec4::ImVec4;

        /// Copy the native RGBA channels without color conversion.
        constexpr Color(ImVec4 value) : ImVec4(value) {
        }

        /// Return a copy with the alpha channel replaced by the supplied value.
        constexpr Color Alpha(float alpha) const {
            return {x, y, z, alpha};
        }

        /// Interpolate all four channels from this color at t = 0 to other at t = 1.
        /// Values outside that range extrapolate without clamping.
        constexpr Color Mix(Color other, float t) const {
            return {x + (other.x - x) * t, y + (other.y - y) * t, z + (other.z - z) * t,
                    w + (other.w - w) * t};
        }

        /// Convert 0xRRGGBB and an optional straight alpha. Safe with the Windows SDK's RGB macro.
        static constexpr Color FromRGB(unsigned rgb, float alpha = 1) {
            return {((rgb >> 16) & 255) / 255.f, ((rgb >> 8) & 255) / 255.f, (rgb & 255) / 255.f, alpha};
        }

        /// Alias for FromRGB. Prefer FromRGB in code that may include the Windows RGB macro.
        static constexpr Color(RGB)(unsigned rgb, float alpha = 1) {
            return FromRGB(rgb, alpha);
        }

        /// Parse RGB, RGBA, RRGGBB or RRGGBBAA hex digits with an optional leading hash.
        /// Missing alpha means fully opaque. Invalid digits or lengths return std::nullopt.
        static constexpr std::optional<Color> TryHex(std::string_view text);

        /// Invalid strings yield transparent black. Use TryHex for editable input.
        static constexpr Color Hex(std::string_view text);
    };

    constexpr std::optional<Color> Color::TryHex(std::string_view text) {
        if (text.starts_with('#'))
            text.remove_prefix(1);
        const auto n = text.size();
        if (n != 3 && n != 4 && n != 6 && n != 8)
            return std::nullopt;
        unsigned value = 0;
        for (char ch : text) {
            unsigned digit;
            if (ch >= '0' && ch <= '9')
                digit = ch - '0';
            else if (ch >= 'a' && ch <= 'f')
                digit = ch - 'a' + 10;
            else if (ch >= 'A' && ch <= 'F')
                digit = ch - 'A' + 10;
            else
                return std::nullopt;
            value = n <= 4 ? (value << 8) | (digit * 17) : (value << 4) | digit;
        }
        if (n == 3 || n == 6)
            return FromRGB(value);
        return FromRGB(value >> 8, (value & 255) / 255.f);
    }

    constexpr Color Color::Hex(std::string_view text) {
        return TryHex(text).value_or(Color{});
    }
} // namespace ImGida
