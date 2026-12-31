#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Outcome of a confirmation prompt for the current frame.
    enum class DialogResult {
        /// The prompt is closed or still awaiting a decision.
        None,

        /// The user cancelled or dismissed the prompt with Escape.
        Cancel,

        /// The user activated the confirmation button.
        Confirm
    };

    /// Preferred confirmation panel layout, constrained by the viewport.
    enum class AlertDialogSize {
        /// Request 384 logical pixels of width. Place media beside the text or above it in narrow panels.
        Default,

        /// Request 320 logical pixels, center the heading and split the footer equally.
        Small
    };

    /// Layout, actions and optional media for a confirmation prompt.
    struct AlertDialogOptions {
        /// Choose the panel width and arrangement of the heading, media and footer.
        AlertDialogSize size = AlertDialogSize::Default;

        /// Non-null, null-terminated UTF-8 label for the action that returns Confirm.
        const char* confirm = "Continue";

        /// Non-null, null-terminated UTF-8 label for the action that returns Cancel.
        const char* cancel = "Cancel";

        /// Tint the confirmation button and optional icon to signal a destructive action.
        bool destructive = false;

        /// Optional glyph in a square of up to 40 logical pixels per side when no image is supplied.
        Icon icon = nullptr;

        /// Borrowed texture for the square media tile. Takes precedence over the icon.
        ImTextureRef image{};

        /// Short, single-line phrase in the description to make interactive when onLink is set.
        std::string_view link{};

        /// Optional action invoked on link activation. The link leaves the decision pending.
        Content onLink{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Submit the prompt every frame. Cancel receives initial keyboard focus. Escape cancels and backdrop
    /// clicks leave the prompt open.
    ///
    /// @param id Stable ID for the confirmation prompt, unique in the current ImGui ID scope.
    /// @param title Heading describing the decision.
    /// @param description Wrapping explanation of the action and its consequences.
    /// @param[in,out] open Set true to present the dialog. Dismissal sets it to false.
    /// @param confirm Non-null, null-terminated UTF-8 confirmation label.
    /// @param cancel Non-null, null-terminated UTF-8 cancellation label.
    /// @return Confirm or Cancel in the dismissal frame, otherwise None. The host performs the action.
    [[nodiscard]] DialogResult AlertDialog(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const char* confirm = "Continue",
        const char* cancel = "Cancel"
    );

    /// Submit a confirmation prompt with optional media and a description link. Escape cancels and backdrop
    /// clicks leave the prompt open.
    ///
    /// @param id Stable ID for the confirmation prompt, unique in the current ImGui ID scope.
    /// @param title Heading describing the decision.
    /// @param description Wrapping explanation of the action and its consequences.
    /// @param[in,out] open Set true to present the dialog. Dismissal sets it to false.
    /// @param options Panel size, action labels, destructive styling, media and link behavior.
    /// @return Confirm or Cancel in the dismissal frame, otherwise None. The host performs the action.
    [[nodiscard]] DialogResult AlertDialog(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const AlertDialogOptions& options
    );

} // namespace ImGida
