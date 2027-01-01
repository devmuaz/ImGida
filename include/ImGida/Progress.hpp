#pragma once

#include <ImGida/Style.hpp>

#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace ImGida {

    /// Draw a passive progress track four logical pixels high. A caption and rounded percentage appear above
    /// the track when a label is supplied.
    ///
    /// @param value Completion fraction clamped to [0, 1]. Nonfinite values display as zero.
    /// @param label Optional caption. Leave empty to draw just the track.
    /// @param width Width in logical pixels. Zero fills the available row.
    void Progress(float value, std::string_view label = {}, float width = 0.0f);

    /// Animate progress changes using a stable ID. Honors the theme's motion preference.
    void Progress(std::string_view id, float value, std::string_view label = {}, float width = 0.0f);

    struct SparklineOptions {
        /// Omitted bounds follow the finite samples. Values outside the range are clipped to its edges.
        std::optional<float> minimum{}, maximum{};
        /// Width of the line in logical pixels.
        float thickness = 1.5f;
        /// Display the sample under the pointer, with an optional formatter for units.
        bool showTooltip = true;
        std::function<std::string(float)> format{};
        /// Set the line color with foreground. The chart fills its row and is 56 logical pixels tall.
        Style style{};
        /// Fade the line color down to transparent at the bottom of the plot.
        /// Zero (the default) omits the fill. Non-finite values disable it.
        float fillOpacity = 0;
    };

    /// Plot a history from left to right. Nonfinite samples leave gaps. A constant series
    /// with automatic bounds sits at the center. The host retains ownership of the samples.
    void Sparkline(std::span<const float> samples, const SparklineOptions& options = {});

} // namespace ImGida
