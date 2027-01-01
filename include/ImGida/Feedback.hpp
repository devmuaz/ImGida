#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

#include <chrono>

namespace ImGida {
    /// Lifetime, placement and available actions for one notification.
    struct ToastOptions {
        /// Visible time before automatic dismissal. Hover or focus pauses the timer.
        /// A nonpositive duration keeps the toast open until explicitly dismissed.
        std::chrono::milliseconds duration{3500};

        /// Requested width in logical pixels, limited by the viewport and its margins.
        float width = 336;

        /// Show a dismiss button in the upper-right corner.
        bool showCloseButton = true;

        /// Reserve space in the current layout instead of floating above the viewport.
        bool inlineNotice = false;

        /// Draw optional controls below the message. Clear visible in the callback to dismiss.
        Content action{};

        /// Override the toast's width, insets, spacing and appearance.
        Style style{};
    };

    /// Show an overlay at the lower right of the main work area. Toasts submitted in the same
    /// ID scope stack upward. Submit on consecutive frames to keep the timer running.
    /// Skipping a frame restarts the timer on the next visible submission.
    ///
    /// @param id Stable identifier for this notification and its timer.
    /// @param[in,out] visible Set true to display the toast. Dismissal or expiration clears this flag.
    /// @param title Primary message. Leave empty to omit the heading.
    /// @param description Optional supporting text below the title.
    /// @param options Lifetime, presentation and optional action controls.
    void Toast(
        std::string_view id,
        bool& visible,
        std::string_view title,
        std::string_view description = {},
        const ToastOptions& options = {}
    );

    /// Reserve a passive placeholder. A theme with motion turned off renders a static shape.
    ///
    /// @param id Stable ID for the placeholder in its enclosing scope.
    /// @param size Logical width and height. Zero width fills the available row. Zero height uses
    ///     the current control height.
    /// @param style Override the size, corner radius and animation of this instance.
    void Skeleton(std::string_view id, Vec2 size, const Style& style = {});
} // namespace ImGida
