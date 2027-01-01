#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

namespace ImGida {
    /// Insets, background and optional scroll reset for one pane.
    struct SplitterPaneOptions {
        /// Insets in logical pixels. Negative axes inherit the splitter's padding.
        Padding padding{-1, -1};

        /// Fill the pane up to the center of the divider. Transparent by default.
        Color background{};

        /// Background corner radius in logical pixels.
        float radius = 0;

        /// Dear ImGui corner flags selecting which corners to round.
        ImDrawFlags corners = ImDrawFlags_RoundCornersAll;

        /// Evaluated just before this pane opens. Return true to reset both scroll axes.
        /// The second pane can react to a selection made in the first pane this frame.
        std::function<bool()> resetScroll{};
    };

    /// Solo panes keep the same child IDs and scroll state as the full split.
    enum class SplitterView {
        /// Show both panes and the divider.
        Both,

        /// Fill the splitter with the first pane and skip the second callback.
        First,

        /// Fill the splitter with the second pane and skip the first callback.
        Second
    };

    /// Layout and interaction of a split view. All dimensions are in logical pixels.
    struct SplitterOptions {
        /// Horizontal arranges panes left to right. Vertical arranges them top to bottom.
        Orientation orientation = Orientation::Horizontal;

        /// Width of the entire splitter. Zero fills the remaining width.
        float width = 0;

        /// Height of the entire splitter. Zero fills the remaining height.
        float height = 0;

        /// Minimum size of the left or upper pane along the split axis.
        float minFirst = 64;

        /// Minimum size of the right or lower pane along the split axis.
        float minSecond = 64;

        /// Space between panes occupied by the divider's drag target.
        float thickness = 8;

        /// Distance the focused divider moves per arrow-key step.
        float keyboardStep = 8;

        /// Double-click the divider to restore the anchored pane size in logical pixels.
        std::optional<float> resetSize{};

        /// Lock the divider without disabling controls inside the panes.
        bool disabled = false;

        /// Replace the divider's painting. Its hit target keeps the configured thickness.
        Renderer render{};

        /// Override overall dimensions, pane padding and divider appearance.
        Style style{};

        /// Settings for the left or upper pane.
        SplitterPaneOptions first{};

        /// Settings for the right or lower pane.
        SplitterPaneOptions second{};

        /// Anchor the right or lower pane across host resizes. Applies to paneSize and resetSize.
        bool anchorSecond = false;

        /// Switch between both panes and a single full-size pane without changing paneSize.
        SplitterView view = SplitterView::Both;
    };

    /// Place two independently scrolling panes around a draggable and focusable divider.
    /// Temporary space constraints reduce the two minima proportionally without changing paneSize.
    ///
    /// @param id Stable ID for the splitter and its two child windows.
    /// @param[in,out] paneSize Preferred logical size of the anchored pane, excluding the divider.
    ///     A nonfinite value requests an even split.
    /// @param first Draw the left or upper pane when visible.
    /// @param second Draw the right or lower pane when visible.
    /// @param options Layout, divider interaction and pane appearance.
    /// @return True when dragging, an arrow key or a double-click reset changes paneSize.
    [[nodiscard]] bool Splitter(
        std::string_view id,
        float& paneSize,
        const Content& first,
        const Content& second,
        const SplitterOptions& options = {}
    );
} // namespace ImGida
