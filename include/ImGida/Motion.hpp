#pragma once

#include <ImGida/Types.hpp>
#include <chrono>

namespace ImGida {
    /// Map elapsed time to the fraction of a transition covered so far.
    enum class Easing {
        /// Move at constant speed.
        Linear,

        /// Accelerate from rest along a quadratic curve.
        EaseIn,

        /// Decelerate to rest along a quadratic curve.
        EaseOut,

        /// Accelerate for the first half and decelerate symmetrically for the second half.
        EaseInOut
    };

    /// Timing settings for the active theme. Customize Theme::motion before entering a ThemeScope.
    struct Motion {
        /// Set to false to skip transitions, including calls with an explicit duration.
        bool enabled = true;

        /// Short interactions such as button highlights and switch thumb movement.
        std::chrono::milliseconds fast{120};

        /// Default duration for Animate when the caller omits the timing arguments.
        std::chrono::milliseconds normal{180};

        /// Controls the speed of the Skeleton pulse. A nonpositive value stops the pulse.
        std::chrono::milliseconds slow{300};

        /// Default curve for Animate and themed control transitions.
        Easing easing = Easing::EaseOut;
    };

    /// Clamp normalized time to [0, 1] and return the corresponding fraction of the transition.
    /// This calculation is independent of the current theme and requires no Dear ImGui context.
    float Ease(float t, Easing curve) noexcept;

    /// Move a scalar toward a target. Call every frame in the same window and ID scope.
    /// A new target starts from the current interpolated value. Progress advances at most once
    /// per frame using Dear ImGui's DeltaTime.
    ///
    /// @param id Stable ID unique to this transition in the current scope.
    /// @param target Desired value, in the same units as the result.
    /// @param duration Time to reach a new target. Zero or negative durations snap immediately.
    /// @param curve Easing function applied to elapsed time.
    /// @return The current value, or the target on first use, after a skipped frame or with motion disabled.
    float Animate(std::string_view id, float target, std::chrono::milliseconds duration, Easing curve);

    /// Animate a scalar using the active theme's Motion::normal duration and Motion::easing curve.
    float Animate(std::string_view id, float target);

    /// Animate the red, green, blue and alpha channels independently in straight-alpha sRGB.
    /// Use a stable ID each frame. Each channel follows the scalar overload's timing and snap rules.
    ///
    /// @return The current color, with unchanged channels continuing their existing transitions.
    Color Animate(std::string_view id, Color target, std::chrono::milliseconds duration, Easing curve);

    /// Animate a color using the active theme's Motion::normal duration and Motion::easing curve.
    Color Animate(std::string_view id, Color target);
} // namespace ImGida
