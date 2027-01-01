#pragma once

#include <ImGida/Style.hpp>

#include <functional>
#include <optional>
#include <span>
#include <string>
#include <string_view>

namespace ImGida {

    /// Draw a passive progress track four logical pixels high. A caption and rounded percentage appear above
    /// the track when a label is supplied. Style::gap sets the space between the caption and track
    /// in logical pixels (default 12). A track without a label ignores the gap.
    ///
    /// @param value Completion fraction clamped to [0, 1]. Nonfinite values display as zero.
    /// @param label Optional caption. Leave empty to draw just the track.
    /// @param width Width in logical pixels. Zero fills the available row.
    void Progress(float value, std::string_view label = {}, float width = 0.0f);

    /// Animate the same completion fraction and label percentage on consecutive frames.
    /// Give each track a stable ID. The first frame and reduced motion show the target immediately.
    void Progress(std::string_view id, float value, std::string_view label = {}, float width = 0.0f);

    /// One colored portion of a SegmentedProgress track.
    struct ProgressSegment {
        /// Weight relative to the other segments. Raw counts and fractions are both supported.
        double value;

        /// Fill for this segment, including its opacity.
        Color color;
    };

    /// Show parts of a total on a single track in input order. Only finite positive values contribute.
    /// An empty total shows the neutral track, overridable with background. Inherits Progress styles
    /// and defaults to the available width and four logical pixels in height.
    void SegmentedProgress(std::span<const ProgressSegment> segments, const Style& style = {});

    /// Vertical range, stroke, fill and hover feedback for a sample history.
    struct SparklineOptions {
        /// Lower bound. Omit or use a nonfinite value to follow the lowest finite sample.
        std::optional<float> minimum{};

        /// Upper bound. Omit or use a nonfinite value to follow the highest finite sample.
        std::optional<float> maximum{};

        /// Stroke width in logical pixels. A nonpositive or nonfinite width hides the plot.
        float thickness = 1.5f;

        /// Highlight the nearest sample and show its value on hover. Gaps have no tooltip.
        bool showTooltip = true;

        /// Format the hovered sample. The default shows up to four significant digits.
        std::function<std::string(float)> format{};

        /// Set the line color with foreground. The chart fills its row and is 56 logical pixels tall.
        Style style{};

        /// Multiply the line's alpha by this fraction before fading to transparent at the bottom.
        /// Values above one clamp to one. Nonpositive or nonfinite values disable the fill.
        float fillOpacity = 0;
    };

    /// Plot a borrowed history from left to right. Nonfinite samples leave gaps. Values outside
    /// the specified bounds clamp to their edges. A constant series with automatic bounds sits
    /// at the center.
    void Sparkline(std::span<const float> samples, const SparklineOptions& options = {});

} // namespace ImGida
