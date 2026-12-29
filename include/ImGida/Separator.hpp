#pragma once

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Draw a passive rule one logical pixel thick in the theme border color. Use ImGui::SameLine() on both
    /// sides of a vertical rule to separate adjacent items.
    ///
    /// @param orientation Direction of the rule.
    /// @param length Extent in logical pixels. A nonpositive value uses the remaining width for a horizontal
    ///     rule or the current text line height for a vertical rule.
    void Separator(Orientation orientation = Orientation::Horizontal, float length = 0.0f);

} // namespace ImGida
