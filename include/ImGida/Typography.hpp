#pragma once

#include <ImGida/Theme.hpp>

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

    /// Display literal UTF-8 text. None of the display functions parse formatting or ID markers.
    void Text(std::string_view text, const TypographyOptions& options = {});
    void Heading(std::string_view text, const TypographyOptions& options = {});
    void Paragraph(std::string_view text, const TypographyOptions& options = {});
    void Caption(std::string_view text, const TypographyOptions& options = {});

    /// Use the theme's code face and a tinted background. Supply a monospace font for fixed-width glyphs.
    void Code(std::string_view text, const TypographyOptions& options = {});

    /// A keyboard-accessible link. The host decides what happens on activation.
    [[nodiscard]] bool Link(
        std::string_view id,
        std::string_view label,
        const TypographyOptions& options = {}
    );

} // namespace ImGida
