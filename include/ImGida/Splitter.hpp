#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

namespace ImGida {
    struct SplitterOptions {
        /// Horizontal arranges panes left to right. Vertical arranges them top to bottom.
        Orientation orientation = Orientation::Horizontal;
        float width = 0;
        float height = 0;
        float minFirst = 64;
        float minSecond = 64;
        float thickness = 8;
        float keyboardStep = 8;
        /// Double-click the divider to restore this first pane size in logical pixels.
        std::optional<float> resetSize{};
        /// Lock the divider without disabling controls inside the panes.
        bool disabled = false;
        /// Replace the divider's painting. Its hit target keeps the configured thickness.
        Renderer render{};
        Style style{};
    };

    /// Place two independently scrolling panes around a draggable and focusable divider.
    /// All dimensions are logical. Only a drag, directional key or configured reset changes firstSize.
    /// Temporary space constraints reduce the two minima proportionally without changing the
    /// caller's preferred size. Zero width or height fills the corresponding available axis.
    [[nodiscard]] bool Splitter(
        std::string_view id,
        float& firstSize,
        const Content& first,
        const Content& second,
        const SplitterOptions& options = {}
    );
} // namespace ImGida
