#pragma once

#include <ImGida/Theme.hpp>

#include <optional>
#include <string_view>

namespace ImGida {

    /// Shared layout and rendering for Text, Heading, Paragraph, Caption, Code and Link.
    struct TypographyOptions {
        /// Width in logical pixels, limited to the available space. Zero uses the text's natural
        /// width with Start alignment and fills the available space for other alignments.
        float width = 0;

        /// Horizontal alignment of each line. Stretch fills the row and aligns text to its start.
        Alignment align = Alignment::Start;

        /// Wrap long lines to fit the available width. When false, overflow is clipped.
        bool wrap = true;

        /// Distance between baselines in logical pixels, clamped to the font height. Zero uses the default.
        float lineHeight = 0;

        /// Override the text role's font, colors, padding and bounds.
        Style style{};

        /// Replace painting while preserving measurement and link activation.
        Renderer render{};
    };

    /// Measure the preferred width of Text in logical pixels before wrapping or clipping.
    /// Includes horizontal padding, respects an explicit width, and never runs render callbacks.
    [[nodiscard]] float TextWidth(std::string_view text, const TypographyOptions& options = {});

    /// Display literal UTF-8 text. None of the display functions parse formatting or ID markers.
    void Text(std::string_view text, const TypographyOptions& options = {});

    /// Draw a heading using Theme::typography.heading. A null heading font falls back to
    /// Theme::mediumFont. The component style can override the font and size independently.
    void Heading(std::string_view text, const TypographyOptions& options = {});

    /// Draw a block of text using the theme's paragraph style. Long lines wrap by default.
    void Paragraph(std::string_view text, const TypographyOptions& options = {});

    /// Draw supporting text in the theme's caption style and muted color.
    void Caption(std::string_view text, const TypographyOptions& options = {});

    /// Layout and colors for a label and its value.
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

    /// Draw an underlined link with a stable ID independent of its label. The host handles
    /// navigation. Returns true in the frame a pointer or keyboard action activates the link.
    [[nodiscard]] bool Link(
        std::string_view id,
        std::string_view label,
        const TypographyOptions& options = {}
    );

} // namespace ImGida
