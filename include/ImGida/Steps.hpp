#pragma once

#include <ImGida/Icon.hpp>
#include <ImGida/Style.hpp>

#include <span>
#include <string_view>

namespace ImGida {

    struct StepsOptions {
        /// Replace the check mark on completed steps.
        Icon completedIcon = nullptr;

        /// The row fills the available width. Height sets the marker diameter in logical pixels.
        Style style{};
    };

    /// Show a passive sequence of steps. The host owns navigation. Labels move into tooltips
    /// when the row is too narrow to display every label beside its marker.
    ///
    /// @param id Stable identity for this sequence.
    /// @param labels Single-line step names in display order. An empty sequence occupies no space.
    /// @param current Zero-based active step, clamped to [0, labels.size()]. The upper bound marks all complete.
    void Steps(
        std::string_view id,
        std::span<const std::string_view> labels,
        int current,
        const StepsOptions& options = {}
    );

} // namespace ImGida
