#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

#include <optional>

namespace ImGida {
    /// Initial geometry, title bar and host-managed state of a top-level window.
    struct WindowOptions {
        /// The caption defaults to the stable window ID. Changing the caption preserves saved geometry.
        std::string_view title{};

        /// Logical size applied on first use, or every frame when resizing is disabled.
        /// A zero axis lets Dear ImGui choose the size.
        Vec2 size{};

        /// Offset from the main viewport's work origin in logical pixels. Applied on first use,
        /// or every frame when moving is disabled. Leave empty for Dear ImGui placement.
        std::optional<Vec2> position{};

        /// Optional application-owned visibility flag. False skips submission. A close action
        /// clears the flag. Leave null to omit the close button.
        bool* open = nullptr;

        /// Show the caption and title-bar controls.
        bool titleBar = true;

        /// Allow the user to resize the window.
        bool resizable = true;

        /// Allow the user to drag the window.
        bool movable = true;

        /// Allow the title bar to collapse the window and hide its contents.
        bool collapsible = true;

        /// Let Dear ImGui persist the window's geometry and collapsed state in its settings.
        bool saveState = true;

        /// Override the window's size, padding, spacing and appearance.
        Style style{};

        /// Leave the caption and its controls to Dear ImGui when a host uses dock tabs.
        /// This preserves the native tab geometry and avoids painting a second heading.
        bool nativeTitleBar = false;
    };

    /// Submit a top-level window during the host's frame. Use a stable ID unique among windows.
    /// The callback runs only when the body is visible.
    void Window(std::string_view id, const Content& content, const WindowOptions& options = {});

    /// Return true on the first frame the current window is submitted or when it reopens.
    /// Call inside the content callback that owns the initial focus or scroll position.
    /// Nested windows, including dialog bodies and scroll areas, report their own appearance.
    [[nodiscard]] bool IsWindowAppearing();

    /// A borderless top-level surface that tracks the main viewport's work area.
    /// No padding, rounding, scrolling, or saved geometry. Place scrollable regions inside.
    void Workspace(std::string_view id, const Content& content, const Style& style = {});

    /// Return true when the global shortcut activates. Popups, text input and a held left mouse
    /// button suppress it. Call inside Workspace, before submitting its children.
    [[nodiscard]] bool WorkspaceShortcut(ImGuiKeyChord chord);

    /// Size and presentation of a scrollable child within its parent.
    struct ChildWindowOptions {
        /// Logical size. Zero fills the remaining space on that axis.
        Vec2 size{};

        /// Show an outline. A positive style border width also enables the outline.
        bool border = false;

        /// Allow a horizontal scrollbar for content wider than the child.
        bool horizontalScroll = false;

        /// Override the child's size, padding, spacing and appearance.
        Style style{};
    };

    /// A clipped, independently scrollable child in the current window. Give each sibling a
    /// stable ID. Content is submitted only when the child is visible.
    void ChildWindow(std::string_view id, const Content& content, const ChildWindowOptions& options = {});
} // namespace ImGida
