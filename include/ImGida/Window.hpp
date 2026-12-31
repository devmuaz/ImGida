#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

#include <optional>

namespace ImGida {
    struct WindowOptions {
        /// The caption defaults to the stable window ID. Changing the caption preserves saved geometry.
        std::string_view title{};

        /// Requested first-use size in logical pixels. A zero axis lets the host choose the size.
        Vec2 size{};
        std::optional<Vec2> position{};

        /// Optional application-owned visibility flag. A close action clears this flag.
        bool* open = nullptr;
        bool titleBar = true;
        bool resizable = true;
        bool movable = true;
        bool collapsible = true;
        bool saveState = true;
        Style style{};
    };

    /// Submit a top-level window during the host's frame. Its content runs only when visible.
    void Window(std::string_view id, const Content& content, const WindowOptions& options = {});

    struct ChildWindowOptions {
        /// Logical size. Zero fills the remaining space on that axis.
        Vec2 size{};
        bool border = false;
        bool horizontalScroll = false;
        Style style{};
    };

    /// A clipped, independently scrollable child in the current window.
    void ChildWindow(std::string_view id, const Content& content, const ChildWindowOptions& options = {});
} // namespace ImGida
