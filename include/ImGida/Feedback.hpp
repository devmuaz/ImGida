#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

#include <chrono>

namespace ImGida {
    struct ToastOptions {
        /// Positive durations count visible time. Hovering or focusing the toast pauses the timer.
        std::chrono::milliseconds duration{3500};
        float width = 336;
        bool showCloseButton = true;
        /// Reserve space in the current layout instead of floating above the viewport.
        bool inlineNotice = false;
        Content action{};
        Style style{};
    };

    /// Show an overlay at the lower right of the main work area. Toasts submitted in the same
    /// ID scope stack upward. Submit each frame, including when closed, to reset the timer.
    /// The host requests visibility. Dismissal or expiration sets visible to false.
    void Toast(
        std::string_view id,
        bool& visible,
        std::string_view title,
        std::string_view description = {},
        const ToastOptions& options = {}
    );

    /// Passive placeholder in logical pixels. Zero width fills the row. A theme with
    /// motion turned off renders a static shape. No keyboard or pointer target is created.
    void Skeleton(std::string_view id, Vec2 size, const Style& style = {});
} // namespace ImGida
