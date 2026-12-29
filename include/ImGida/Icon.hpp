#pragma once

#include <imgui.h>
#include <optional>

namespace ImGida {

    /// Draw a glyph inside the square supplied by a component. The component handles clipping, layout and hit
    /// testing. Emit geometry only.
    ///
    /// - `draw` receives the glyph geometry.
    /// - `center` is the square center in ImGui screen coordinates.
    /// - `diameter` is the side length in screen pixels, already scaled.
    /// - `foreground` is the packed ImGui color including tint and alpha.
    using Icon = void (*)(ImDrawList& draw, ImVec2 center, float diameter, ImU32 foreground);

    /// Reserve a non-interactive square and draw an icon in the current window.
    ///
    /// @param icon Drawing callback. A null callback submits no item.
    /// @param diameter Square side in logical pixels. Nonpositive or nonfinite sizes take no space.
    /// @param foreground Optional RGBA color. The default is the active theme text color.
    void DrawIcon(Icon icon, float diameter = 16.0f, std::optional<ImVec4> foreground = {});

} // namespace ImGida
