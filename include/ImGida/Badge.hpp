#pragma once

#include <ImGida/Button.hpp>

namespace ImGida {

    /// Measure a status badge using the current badge style without submitting an item.
    ///
    /// @param text UTF-8 label. Leave empty to measure just the dot.
    /// @return Preferred width in logical pixels before clipping, including the gap for a nonempty label.
    [[nodiscard]] float StatusBadgeWidth(std::string_view text);

    /// Display a passive status dot and a single-line label without a pill background.
    ///
    /// @param text UTF-8 label. Leave empty for a dot alone. Hover shortened text to read it in full.
    /// @param dotColor Fill color of the dot.
    /// @param tintText Use the dot color for the label when true, otherwise the theme's muted text.
    ///     An explicit foreground style takes precedence.
    void StatusBadge(std::string_view text, Color dotColor, bool tintText = true);

    /// Measure a pill using the current badge style without submitting an item or calling the icon renderer.
    ///
    /// @param text UTF-8 text to measure.
    /// @param icon Optional glyph. Leading and trailing positions reserve the same space.
    /// @return Preferred width in logical pixels before clipping, including padding and the optional glyph.
    [[nodiscard]] float BadgeWidth(std::string_view text, Icon icon = nullptr);

    /// Draw a non-interactive pill with a minimum height of 20 logical pixels. The optional icon leads the
    /// text.
    ///
    /// @param text Literal UTF-8 text. Hover a shortened label to read it in full.
    /// @param variant Color and border treatment for the pill.
    /// @param icon Optional leading glyph sized to 12 logical pixels.
    void Badge(std::string_view text, ButtonVariant variant = ButtonVariant::Primary, Icon icon = nullptr);

    /// Draw a non-interactive pill with a minimum height of 20 logical pixels. The icon and text are
    /// separated by 4 logical pixels. Insets are 7 logical pixels on the icon side and 9 on the text side.
    ///
    /// @param text Literal UTF-8 text. Hover a shortened label to read it in full.
    /// @param variant Color and border treatment for the pill.
    /// @param icon Optional glyph sized to 12 logical pixels.
    /// @param position Side of the text on which to draw the icon.
    void Badge(std::string_view text, ButtonVariant variant, Icon icon, IconPosition position);

    /// Draw a focusable pill that acts as a button. The optional icon leads the text.
    ///
    /// @param id Stable ID for the badge, unique in the current ImGui ID scope.
    /// @param label Literal UTF-8 label. Changing the label preserves the badge ID.
    /// @param variant Color and border treatment for the pill.
    /// @param icon Optional leading glyph sized to 12 logical pixels.
    /// @return True in the frame a pointer or keyboard action activates the control.
    [[nodiscard]] bool Badge(
        std::string_view id,
        std::string_view label,
        ButtonVariant variant = ButtonVariant::Primary,
        Icon icon = nullptr
    );

    /// Draw a focusable pill that acts as a button. The icon and text are separated by 4 logical pixels.
    ///
    /// @param id Stable ID for the badge, unique in the current ImGui ID scope.
    /// @param label Literal UTF-8 label. Changing the label preserves the badge ID.
    /// @param variant Color and border treatment for the pill.
    /// @param icon Optional glyph sized to 12 logical pixels.
    /// @param position Side of the text on which to draw the icon.
    /// @return True in the frame a pointer or keyboard action activates the control.
    [[nodiscard]] bool Badge(
        std::string_view id,
        std::string_view label,
        ButtonVariant variant,
        Icon icon,
        IconPosition position
    );

} // namespace ImGida
