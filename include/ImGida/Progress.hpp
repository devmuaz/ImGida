#pragma once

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

} // namespace ImGida
