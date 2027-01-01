#pragma once

#include <ImGida/Theme.hpp>

#include <optional>
#include <string_view>

namespace ImGida {

    struct TypographyOptions {
        /// Zero uses the natural width up to the available space. Center and End fill that space.
        float width = 0;
        Alignment align = Alignment::Start;
        bool wrap = true;

        /// Distance between baselines in logical pixels, clamped to the font height. Zero uses the default.
        float lineHeight = 0;
        Style style{};

        /// Replace painting while preserving measurement and link activation.
        Renderer render{};
    };

    /// Measure the preferred width of Text in logical pixels before wrapping or clipping.
    /// Includes horizontal padding, respects an explicit width, and never runs render callbacks.
    [[nodiscard]] float TextWidth(std::string_view text, const TypographyOptions& options = {});

    /// Display literal UTF-8 text. None of the display functions parse formatting or ID markers.
    void Text(std::string_view text, const TypographyOptions& options = {});
    void Heading(std::string_view text, const TypographyOptions& options = {});
    void Paragraph(std::string_view text, const TypographyOptions& options = {});
    void Caption(std::string_view text, const TypographyOptions& options = {});

    struct PropertyOptions {
        /// Place the value below the label even if both would fit on one line.
        bool stacked = false;
        /// The label uses the muted text color by default.
        std::optional<Color> labelColor{};
        /// The foreground colors the value. Gap separates the label and value on one line.
        Style style{};
    };

    /// Display a label and right-aligned value as one layout item. If the pair cannot fit
    /// on one line, wrap both strings at the available width and stack them on the left.
    void Property(std::string_view label, std::string_view value, const PropertyOptions& options = {});

    /// Use the theme's code face and a tinted background. Supply a monospace font for fixed-width glyphs.
    void Code(std::string_view text, const TypographyOptions& options = {});

    /// A keyboard-accessible link. The host decides what happens on activation.
    [[nodiscard]] bool Link(
        std::string_view id,
        std::string_view label,
        const TypographyOptions& options = {}
    );

} // namespace ImGida
