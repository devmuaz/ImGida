#pragma once

#include <ImGida/Button.hpp>

namespace ImGida {

    /// Natural width of a status dot and its label, in logical pixels. Does not submit an item.
    [[nodiscard]] float StatusBadgeWidth(std::string_view text);

    /// Display a small dot followed by a single-line label, without a pill background.
    /// Use tintText for an active status or turn it off for a muted label.
    void StatusBadge(std::string_view text, Color dotColor, bool tintText = true);

    /// Preferred width in logical pixels before clipping, using the current badge style.
    /// Does not submit an item or call the icon renderer.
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
