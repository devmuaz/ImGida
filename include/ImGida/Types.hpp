#pragma once

#include <imgui.h>
#include <optional>
#include <string_view>

namespace ImGida {
    /// Logical point or size. Native coordinates can be passed in either direction.
    struct Vec2 : ImVec2 {
        using ImVec2::ImVec2;

        constexpr Vec2(ImVec2 value) : ImVec2(value) {
        }
    };

    struct Rect {
        Vec2 min{}, max{};

        constexpr float Width() const {
            return max.x - min.x;
        }

        constexpr float Height() const {
            return max.y - min.y;
        }

        constexpr Vec2 Center() const {
            return {(min.x + max.x) * .5f, (min.y + max.y) * .5f};
        }

        constexpr bool Contains(Vec2 point) const {
            return point.x >= min.x && point.y >= min.y && point.x < max.x && point.y < max.y;
        }

        constexpr Rect Inset(float amount) const {
            return {{min.x + amount, min.y + amount}, {max.x - amount, max.y - amount}};
        }
    };

    struct Padding {
        float x = 0, y = 0;
    };

    struct Spacing {
        float small = 4, medium = 8, large = 16;
    };

    enum class Alignment { Start, Center, End, Stretch };

    /// Straight-alpha sRGB. The components x, y, z, w are red, green, blue and alpha in [0, 1].
    struct Color : ImVec4 {
        using ImVec4::ImVec4;

        constexpr Color(ImVec4 value) : ImVec4(value) {
        }

        constexpr Color Alpha(float alpha) const {
            return {x, y, z, alpha};
        }

        constexpr Color Mix(Color other, float t) const {
            return {x + (other.x - x) * t, y + (other.y - y) * t, z + (other.z - z) * t,
                    w + (other.w - w) * t};
        }

        /// Convert 0xRRGGBB and an optional straight alpha. Safe with the Windows SDK's RGB macro.
        static constexpr Color FromRGB(unsigned rgb, float alpha = 1) {
            return {((rgb >> 16) & 255) / 255.f, ((rgb >> 8) & 255) / 255.f, (rgb & 255) / 255.f, alpha};
        }

        // Parentheses preserve the original spelling without expanding a function-like RGB macro.
        static constexpr Color(RGB)(unsigned rgb, float alpha = 1) {
            return FromRGB(rgb, alpha);
        }

        /// Accept #RGB, #RGBA, #RRGGBB and #RRGGBBAA, with or without the hash.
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
