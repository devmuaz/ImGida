#pragma once

#include <imgui.h>

namespace ImGida {

    /// Matching sRGB fill and text colors with straight alpha.
    struct ColorPair {
        /// Fill behind the content.
        ImVec4 background;

        /// Text and glyph color on that fill.
        ImVec4 foreground;
    };

    /// Colors for a control at rest, on hover and while pressed.
    struct InteractiveColors {
        /// Default fill and foreground.
        ColorPair resting;

        /// Replacement fill while the pointer is over the control.
        ImVec4 hovered;

        /// Replacement fill while the control is held down.
        ImVec4 pressed;
    };

    /// Control size and insets in logical pixels.
    struct ControlMetrics {
        /// Minimum height. A large font can require more room.
        float height;

        /// Horizontal inset on each side of the content.
        float paddingX;

        /// Minimum vertical inset above and below the content.
        float paddingY;
    };

    /// Shared dimensions in logical pixels. Supply unscaled values. Components apply the active ThemeScope
    /// scale.
    struct ThemeMetrics {
        /// Space between a glyph and its label.
        float gap = 6.0f;

        /// Base corner radius for controls.
        float radius = 10.0f;

        /// Thickness of control outlines.
        float borderWidth = 1.0f;

        /// Diameter of the busy or disabled indicator on a button without a custom icon.
        float indicatorSize = 11.0f;

        /// Height and insets for Size::Compact.
        ControlMetrics compact{28.0f, 9.0f, 4.0f};

        /// Height and insets for Size::Standard.
        ControlMetrics standard{32.0f, 10.0f, 5.0f};

        /// Height and insets for Size::Comfortable.
        ControlMetrics comfortable{40.0f, 16.0f, 7.0f};

        /// Side length of a standard checkbox indicator.
        float checkboxSize = 16.0f;

        /// Corner radius of a standard checkbox indicator.
        float checkboxRadius = 4.0f;

        /// Width of the standard switch track.
        float switchWidth = 32.0f;

        /// Height of the standard switch track.
        float switchHeight = 18.4f;

        /// Inset between the thumb and the edge of the standard track.
        float switchInset = 1.2f;

        /// Height and insets for Size::ExtraSmall.
        ControlMetrics extraSmall{24, 8, 3};

        /// Height and insets for Size::Large.
        ControlMetrics large{36, 10, 6};

        /// Space between a checkbox and its label.
        float checkboxGap = 8.0f;

        /// Space between a switch track and its label.
        float switchGap = 8.0f;

        /// Padding above and below a stacked field label. Dialog bodies use zero for a compact layout.
        float fieldLabelPaddingY = 2.5f;
    };

    /// Semantic sRGB colors with straight alpha, layout metrics and an optional font. Copy LightTheme() or
    /// DarkTheme() to customize. Defaults derived from other fields are copied at initialization.
    struct Theme {
        /// Background for the host canvas.
        ImVec4 canvas;

        /// Fill for raised panels and popups.
        ImVec4 surface;

        /// Primary text and glyph color.
        ImVec4 text;

        /// Secondary text, descriptions and hints.
        ImVec4 mutedText;

        /// Dividers and panel outlines.
        ImVec4 border;

        /// General keyboard focus color.
        ImVec4 focus;

        /// Palette for primary actions and active indicators.
        InteractiveColors accent;

        /// Palette for secondary actions and subtle highlights.
        InteractiveColors neutral;

        /// Fill and foreground for inactive controls.
        ColorPair disabled;

        /// Control dimensions in logical pixels.
        ThemeMetrics metrics;

        /// Border of resting fields and outlined controls.
        ImVec4 inputBorder = border;

        /// Track and thumb palette for an unchecked switch.
        InteractiveColors switchOff = neutral;

        /// Error messages, validation indicators and destructive actions.
        ImVec4 destructive{0.73f, 0.12f, 0.12f, 1.0f};

        /// Fill for text fields and outline buttons.
        ImVec4 inputFill = surface;

        /// Resting fill opacity for destructive actions, expressed as a fraction.
        float destructiveOpacity = 0.10f;

        /// Background of a hovered or keyboard-highlighted menu row.
        ImVec4 menuHighlight = neutral.resting.background;

        /// Optional borrowed medium-weight font for labels and actions. Keep it valid while in use. A null
        /// pointer uses the current font.
        ImFont* mediumFont = nullptr;

        /// Border of focused editors and selection fields. Invalid editors use the destructive color.
        ImVec4 inputFocusBorder = focus;

        /// Bubble fill and text colors for explicit hints and shortened labels.
        ColorPair tooltip{text, canvas};
    };

    /// Access the built-in palette for light backgrounds.
    ///
    /// @return An immutable theme with static lifetime. Copy it before customizing.
    [[nodiscard]] const Theme& LightTheme() noexcept;

    /// Access the default palette for controls without an active theme scope.
    ///
    /// @return An immutable dark theme with static lifetime. Copy it before customizing.
    [[nodiscard]] const Theme& DarkTheme() noexcept;

    /// Implementation details used by the component library.
    namespace Detail {

        /// Internal lookup of the active theme and scale for a context.
        struct ThemeSelection;
    } // namespace Detail

    /// Select a borrowed theme and scale for the current Dear ImGui context. Scopes may nest. Destroy them in
    /// reverse construction order on the same thread. With no matching scope, components use DarkTheme() at
    /// scale one.
    class ThemeScope {
      public:
        /// Activate a theme. An ImGui context must be current.
        ///
        /// @param theme Theme to use until destruction. It must outlive this scope.
        /// @param scale Logical-to-screen scale factor. A nonpositive or nonfinite value falls back to one.
        explicit ThemeScope(const Theme& theme, float scale = 1.0f) noexcept;

        /// Deleted to prevent a dangling reference to a temporary theme.
        ///
        /// @param theme Temporary theme that would expire before the scope ends.
        /// @param scale Requested scale factor.
        ThemeScope(const Theme&& theme, float scale = 1.0f) = delete;

        /// Restore the previous theme and scale for this context.
        ~ThemeScope();

        /// Copy construction is disabled because each scope occupies one position in the stack.
        ///
        /// @param other Scope that would be copied.
        ThemeScope(const ThemeScope& other) = delete;

        /// Copy assignment is disabled to preserve the nesting order.
        ///
        /// @param other Scope that would replace this one.
        ThemeScope& operator=(const ThemeScope& other) = delete;

      private:
        friend struct Detail::ThemeSelection;

        /// Theme borrowed from the caller.
        const Theme& m_Theme;

        /// Validated scale factor for this scope.
        float m_Scale;

        /// Context that was current at construction.
        ImGuiContext* m_Context;

        /// Previous scope on this thread, possibly for a different context.
        const ThemeScope* m_Previous;
    };

} // namespace ImGida
