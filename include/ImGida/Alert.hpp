#pragma once

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Color treatment for an inline message.
    enum class AlertVariant {
        /// Use the theme text color for the title and muted text for the description.
        Default,

        /// Emphasize the title, description and leading icon with the destructive color.
        Destructive
    };

    /// Draw a bordered inline message. When space is tight the action moves below the message.
    ///
    /// @param id Stable ID for the alert, unique in the current ImGui ID scope.
    /// @param title Heading above the description.
    /// @param description Wrapping text explaining the message.
    /// @param variant Color treatment for the message and icon.
    /// @param action Optional callback that draws the action and handles its activation.
    /// @param icon Optional callback that draws leading content, such as DrawIcon or Spinner.
    void Alert(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        AlertVariant variant = AlertVariant::Default,
        const Content& action = {},
        const Content& icon = {}
    );

} // namespace ImGida
