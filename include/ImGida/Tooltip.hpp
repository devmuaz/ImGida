#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Theme.hpp>
#include <optional>
#include <span>
#include <string_view>

namespace ImGida {

    /// Preferred placement of the tooltip relative to its anchor.
    enum class TooltipSide {
        /// Place it above the anchor.
        Top,

        /// Place it to the right of the anchor.
        Right,

        /// Place it below the anchor.
        Bottom,

        /// Place it to the left of the anchor.
        Left
    };

    /// Placement, appearance and shortcut hints for a tooltip. The host handles shortcut bindings.
    struct TooltipOptions {
        /// Preferred side of the trigger. The tooltip can flip near viewport edges.
        TooltipSide side = TooltipSide::Top;

        /// Gap in logical pixels from the trigger to the arrow tip or bubble edge.
        float sideOffset = 4;

        /// Pointer hover time in seconds before display. Visible keyboard focus bypasses the delay.
        float delay = .35f;

        /// Maximum bubble width in logical pixels, including padding.
        float maxWidth = 256;

        /// Horizontal and vertical text insets in logical pixels.
        ImVec2 padding{10, 5};

        /// Corner radius in logical pixels.
        float radius = 7;

        /// Draw a pointer toward the center of the trigger.
        bool arrow = true;

        /// Optional fill and text colors that override Theme::tooltip.
        std::optional<ColorPair> colors{};

        /// Optional plain shortcut hint after the text.
        std::string_view shortcut{};

        /// Borrowed keycap labels. Nonempty keycaps take precedence over the plain shortcut. The hint is
        /// omitted if space is tight.
        std::span<const std::string_view> keys{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Call immediately after the trigger each frame. Hover, including over disabled items, or keyboard focus
    /// shows the hint. Escape dismisses it until hover or focus ends. The hint consumes no layout space or
    /// input.
    ///
    /// @param text Literal UTF-8 text that wraps inside the bubble. Empty text suppresses the tooltip.
    /// @param options Placement, delay, appearance and optional shortcut hints.
    /// @return True while the tooltip is displayed.
    bool Tooltip(std::string_view text, const TooltipOptions& options = {});

} // namespace ImGida
