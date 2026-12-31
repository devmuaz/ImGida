#pragma once

#include <ImGida/Types.hpp>
#include <chrono>

namespace ImGida {
    enum class Easing { Linear, EaseIn, EaseOut, EaseInOut };

    struct Motion {
        bool enabled = true;
        std::chrono::milliseconds fast{120}, normal{180}, slow{300};
        Easing easing = Easing::EaseOut;
    };

    /// Clamp to [0,1] and evaluate an easing curve.
    float Ease(float t, Easing curve) noexcept;

    /// Tween a value in the current window and ID scope. The initial frame and reduced motion snap to target.
    float Animate(std::string_view id, float target, std::chrono::milliseconds duration, Easing curve);
    float Animate(std::string_view id, float target);
    Color Animate(std::string_view id, Color target, std::chrono::milliseconds duration, Easing curve);
    Color Animate(std::string_view id, Color target);
} // namespace ImGida
