#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Control.hpp>
#include <ImGida/Icon.hpp>

#include <optional>
#include <span>
#include <string_view>
#include <variant>

namespace ImGida {

    /// Visual emphasis for buttons, badges and grouped actions.
    enum class ButtonVariant {
        /// Use the accent palette for the main action.
        Primary,

        /// Use a filled neutral surface.
        Secondary,

        /// Draw a border with a subtle fill on buttons.
        Outline,

        /// Keep the resting surface transparent and highlight it on hover.
        Ghost,

        /// Tint the surface and text with the destructive color.
        Destructive,

        /// Use a transparent surface and underline interactive button text on hover.
        Link
    };

    /// Availability and feedback for a button in the current frame.
    enum class ButtonState {
        /// Accept pointer and keyboard activation.
        Ready,

        /// Suppress activation and use disabled styling.
        Disabled,

        /// Keep the same layout size, dim the button and block activation. Show a spinner when space permits.
        Busy
    };

    /// Corner presets for buttons. Rounding is capped at half the shorter side.
    enum class Radius {
        /// Use the theme radius adjusted for the button size.
        Default,

        /// Use square corners.
        None,

        /// Use 55% of the theme radius.
        Small,

        /// Use 135% of the theme radius.
        Large,

        /// Round to a pill, or a circle for a square button.
        Full
    };

    /// Compatibility alias for the shared Icon drawing callback.
    using ButtonIcon = Icon;

    /// Position of a glyph relative to its label.
    enum class IconPosition {
        /// Draw the glyph to the left of the label.
        Leading,

        /// Draw the glyph to the right of the label.
        Trailing
    };

    /// Presentation and interaction settings for a single button.
    struct ButtonOptions {
        /// Override Theme::controlSize for the height, padding, font and icon sizes.
        std::optional<Size> size{};

        /// Choose the palette, border and hover treatment.
        ButtonVariant variant = ButtonVariant::Primary;

        /// Set availability for this frame. The caller controls when a busy operation ends.
        ButtonState state = ButtonState::Ready;

        /// Requested width in logical pixels, capped at the available width. Zero fits the content.
        float width = 0.0f;

        /// Corner preset or a radius in logical pixels. Negative finite values produce square corners.
        /// Nonfinite values fall back to the theme radius.
        std::variant<Radius, float> radius = Radius::Default;

        /// Optional glyph. An icon alone gives the button a square natural size.
        Icon icon = nullptr;

        /// Position of the glyph or busy spinner. The disabled indicator always leads.
        IconPosition iconPosition = IconPosition::Leading;

        /// Borrowed keycap labels displayed after the action. The host binds the shortcut.
        std::span<const std::string_view> keys{};

        /// Show a ban symbol when disabled. Set false to keep an icon-only action identifiable.
        bool showDisabledIcon = true;

        /// Replace only the contents. ImGida paints the frame, including hover and press states.
        /// Supply a width or label for sizing. The callback receives the full button bounds.
        Renderer content{};

        /// Replace the visual presentation while retaining input, focus and ID handling.
        /// When supplied, this takes precedence over content.
        Renderer render{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};

        /// Optional secondary glyph after a nonempty label, for example a menu chevron. Hidden
        /// before shortening the label. Use icon for the primary glyph or an icon-only button.
        Icon trailingIcon = nullptr;
    };

    /// Measure the requested button width in logical pixels before clipping to available space.
    /// Includes any glyph and shortcut hints. Does not submit an item or run render callbacks.
    [[nodiscard]] float ButtonWidth(std::string_view label, const ButtonOptions& options = {});

    /// Submit a button in the current ImGui window. The button drops shortcut hints before shortening the
    /// label. Hover a shortened label to see the full text. Keyboard focus alone leaves the hover
    /// styling inactive.
    ///
    /// @param id Stable ID for the button, unique in the current ImGui ID scope.
    /// @param label Literal UTF-8 text. Pass an empty label for an icon-only action.
    /// @param options Size, visual style, availability and optional icon and shortcut hints.
    /// @return True on activation while enabled and ready, otherwise false.
    [[nodiscard]] bool Button(std::string_view id, std::string_view label, const ButtonOptions& options = {});

} // namespace ImGida
