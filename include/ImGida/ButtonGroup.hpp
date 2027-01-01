#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Button.hpp>
#include <ImGida/Composition.hpp>
#include <initializer_list>
#include <optional>

namespace ImGida {

    /// Join buttons with square inner edges and rounded outer corners.
    ///
    /// @param id Stable ID for the button group, unique in the current ImGui ID scope.
    /// @param actions Borrowed actions in display order. Disabled actions retain their indices.
    /// @param orientation Arrange actions in a row or a column.
    /// @param variant Visual treatment shared by the buttons.
    /// @return Zero-based index of the activated action, or -1 if none was activated.
    [[nodiscard]] int ButtonGroup(
        std::string_view id,
        Options actions,
        Orientation orientation = Orientation::Horizontal,
        ButtonVariant variant = ButtonVariant::Outline
    );

    /// Append an ellipsis button to a horizontal outline group. Its menu aligns with the right edge.
    ///
    /// @param id Stable ID for the button group, unique in the current ImGui ID scope.
    /// @param actions Borrowed actions in display order. Disabled actions retain their indices.
    /// @param more Draw the open menu and handle its selections inside this callback.
    /// @return Index of an activated ordinary action, or -1, including when the menu opens.
    [[nodiscard]] int ButtonGroup(std::string_view id, Options actions, const Content& more);

    /// Layout and appearance shared by the actions in a button group.
    struct ButtonGroupOptions {
        /// Override Theme::controlSize for the entire group.
        std::optional<Size> size{};

        /// Visual treatment shared by all buttons.
        ButtonVariant variant = ButtonVariant::Outline;

        /// Arrange actions in a row or a column.
        Orientation orientation = Orientation::Horizontal;

        /// Draw dividers between filled buttons. Outline buttons already have borders.
        bool separator = false;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Draw joined actions. Click or press Space or Enter on a focused action. Hover a shortened label to
    /// read its full text.
    ///
    /// @param id Stable ID for the button group, unique in the current ImGui ID scope.
    /// @param actions Borrowed actions in display order. Disabled actions retain their indices.
    /// @param options Shared sizing, appearance and layout for the group.
    /// @return Zero-based index of the activated action, or -1 if none was activated.
    [[nodiscard]] int ButtonGroup(std::string_view id, Options actions, const ButtonGroupOptions& options);

    /// Join controls in a row. Use matching heights and give each control before the last a width
    /// that leaves room for its neighbors. Each control retains its own ID and keyboard behavior.
    ///
    /// @param id Stable ID for the button group, unique in the current ImGui ID scope.
    /// @param controls One callback per Button, Input, Select, DropdownMenu or Popover. Handle each result in
    ///     its callback.
    void ButtonGroup(std::string_view id, std::initializer_list<Content> controls);

} // namespace ImGida
