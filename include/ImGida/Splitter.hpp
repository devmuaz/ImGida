#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

namespace ImGida {
    struct SplitterPaneOptions {
        /// Negative axes inherit the splitter's padding.
        Padding padding{-1, -1};
        /// Fill the pane up to the center of the divider, behind its hit target.
        Color background{};
        /// Background corner radius in logical pixels and the corners it applies to.
        float radius = 0;
        ImDrawFlags corners = ImDrawFlags_RoundCornersAll;
        /// Evaluated just before this pane opens. Return true to reset both scroll axes.
        /// The second pane can react to a selection made in the first pane this frame.
        std::function<bool()> resetScroll{};
    };

    /// Solo panes keep the same child IDs and scroll state as the full split.
    enum class SplitterView { Both, First, Second };

    struct SplitterOptions {
        /// Horizontal arranges panes left to right. Vertical arranges them top to bottom.
        Orientation orientation = Orientation::Horizontal;
        float width = 0;
        float height = 0;
        float minFirst = 64;
        float minSecond = 64;
        float thickness = 8;
        float keyboardStep = 8;
        /// Double-click the divider to restore the anchored pane size in logical pixels.
        std::optional<float> resetSize{};
        /// Lock the divider without disabling controls inside the panes.
        bool disabled = false;
        /// Replace the divider's painting. Its hit target keeps the configured thickness.
        Renderer render{};
        Style style{};
        SplitterPaneOptions first{}, second{};
        /// Anchor the right or lower pane across host resizes. Applies to size and resetSize.
        bool anchorSecond = false;
        /// Show one pane at full size, skipping both the divider and the other callback.
        SplitterView view = SplitterView::Both;
    };

    /// Place two independently scrolling panes around a draggable and focusable divider.
    /// All dimensions are logical. Only a drag, directional key or configured reset changes paneSize.
    /// Temporary space constraints reduce the two minima proportionally without changing the
    /// caller's preferred size. Zero width or height fills the corresponding available axis.
    [[nodiscard]] bool Splitter(
        std::string_view id,
        float& paneSize,
        const Content& first,
        const Content& second,
        const SplitterOptions& options = {}
    );
} // namespace ImGida
