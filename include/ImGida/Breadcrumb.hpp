#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Presentation and navigation of a breadcrumb path.
    struct BreadcrumbOptions {
        /// Maximum visible items, including the ellipsis. A collapsed path keeps the first item and
        /// the last visibleItems - 2 items. Values below three disable collapsing.
        int visibleItems = 0;

        /// Allow the ellipsis to open a menu of hidden ancestors. Clear for a passive ellipsis.
        bool overflowMenu = true;

        /// Optional symbol between items. The default is a right chevron.
        Icon separator = nullptr;

        /// Draw a visible ancestor in its own ID and disabled scope. The callback receives that ancestor and
        /// returns true on activation. The current page, ellipsis and overflow items keep their built-in
        /// rendering.
        std::function<bool(const Option&)> renderLink;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Draw a muted, keyboard-accessible ancestor link.
    ///
    /// @param id Stable ID for the link, unique in the current ImGui ID scope.
    /// @param label Text to display for this ancestor.
    /// @param trailingIcon Optional symbol after the text, for example a menu indicator.
    /// @return True in the frame a pointer or keyboard action activates the control.
    [[nodiscard]] bool BreadcrumbLink(
        std::string_view id,
        std::string_view label,
        Icon trailingIcon = nullptr
    );

    /// Draw a path with a passive current page. The host performs navigation after the call.
    ///
    /// @param id Stable ID for the breadcrumb, unique in the current ImGui ID scope.
    /// @param path Ordered ancestors followed by the current page. Keep all items alive for this call.
    /// @param options Collapse policy, separator and optional custom link renderer.
    /// @return Original index of the activated ancestor, including selections from overflow, or -1 otherwise.
    [[nodiscard]] int Breadcrumb(std::string_view id, Options path, const BreadcrumbOptions& options);

    /// Draw a path with default links and a menu for any collapsed ancestors.
    ///
    /// @param id Stable ID for the breadcrumb, unique in the current ImGui ID scope.
    /// @param path Ordered ancestors followed by the current page. Keep all items alive for this call.
    /// @param visibleItems Maximum visible items, including the ellipsis. Values below three disable
    ///     collapsing.
    /// @return Original index of the activated ancestor, including selections from overflow, or -1 otherwise.
    [[nodiscard]] int Breadcrumb(std::string_view id, Options path, int visibleItems = 0);

} // namespace ImGida
