#pragma once

#include <ImGida/Icon.hpp>

namespace ImGida {

    /// Draw a passive loading arc in the theme text color. It turns clockwise once per second
    /// when motion is enabled and remains still otherwise.
    ///
    /// @param diameter Square side in logical pixels. Nonpositive or nonfinite sizes take no space.
    void Spinner(float diameter = 16.0f);

    /// Rotate a static glyph around the center of a passive square when motion is enabled.
    /// Only vertices emitted by the callback rotate.
    ///
    /// @param diameter Square side in logical pixels. Nonpositive or nonfinite sizes take no space.
    /// @param icon Glyph callback receiving the scaled diameter. A null callback takes no space.
    void Spinner(float diameter, Icon icon);

    /// Draw a loading arc as an Icon callback. This respects the theme's motion preference
    /// and emits geometry without submitting a layout item.
    ///
    /// @param draw Draw list that receives the geometry.
    /// @param center Center of the icon in ImGui screen coordinates.
    /// @param diameter Side of the icon square in screen pixels, with scaling already applied.
    /// @param foreground Packed ImGui color including the current tint and alpha.
    void SpinnerIcon(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);

} // namespace ImGida
