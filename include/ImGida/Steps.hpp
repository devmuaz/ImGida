#pragma once

#include <ImGida/Icon.hpp>
#include <ImGida/Style.hpp>

#include <span>
#include <string_view>

namespace ImGida {

    /// Appearance of a passive horizontal step indicator.
    struct StepsOptions {
        /// Replace the check mark on completed steps.
        Icon completedIcon = nullptr;

        /// The row fills the available width by default. Height requests a marker diameter in
        /// logical pixels (default 22). Markers can shrink in compact mode to fit the row.
        Style style{};
    };

    /// Show a passive sequence of steps. The host owns navigation. Labels move into tooltips
    /// when the row is too narrow to display every label beside its marker.
    ///
    /// @param id Stable identity for this sequence.
    /// @param labels Borrowed single-line names in display order. An empty sequence takes no space.
    /// @param current Zero-based active step. Negative values select the first step. An index at or
    ///     beyond the end marks every step complete.
    /// @param options Completion icon and styling for the row.
    void Steps(
        std::string_view id,
        std::span<const std::string_view> labels,
        int current,
        const StepsOptions& options = {}
    );

} // namespace ImGida
