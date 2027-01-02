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

        /// First matching phrase in the description to make interactive, including wrapped lines.
        /// Provide onLink to enable the link.
        std::string_view link{};

        /// Optional action invoked on link activation. The link leaves the decision pending.
        Content onLink{};

        /// Override the active theme and enclosing style scopes for this instance.
        /// A non-null style.font takes precedence over the theme's heading font for the title.
        Style style{};

        /// Clear open on confirmation. Set false to handle Confirm while the prompt stays open, for
        /// example to start an asynchronous task and set busy on subsequent frames.
        bool closeOnConfirm = true;

        /// Show progress on the confirmation button and block actions, links and Escape.
        /// Set open to false when the operation finishes.
        bool busy = false;

        /// Optional confirmation label during busy frames. Null preserves the normal label.
        const char* busyLabel = nullptr;

        /// Optional status or error message below the description and above the actions.
        Content feedback{};
    };

    /// Submit the prompt every frame. Cancel receives initial keyboard focus. Escape cancels and backdrop
    /// clicks leave the prompt open.
    ///
    /// @param id Stable ID for the confirmation prompt, unique in the current ImGui ID scope.
    /// @param title Decision to present. By default it uses the heading font at the dialog's title size.
    /// @param description Wrapping explanation of the action and its consequences.
    /// @param[in,out] open Set true to present the dialog. Dismissal sets it to false.
    /// @param confirm Non-null, null-terminated UTF-8 confirmation label.
    /// @param cancel Non-null, null-terminated UTF-8 cancellation label.
    /// @return Confirm on activation, Cancel on dismissal by the user, otherwise None.
    [[nodiscard]] DialogResult AlertDialog(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const char* confirm = "Continue",
        const char* cancel = "Cancel"
    );

    /// Submit a confirmation prompt each frame with optional media and a description link. Escape
    /// cancels unless busy. Backdrop clicks leave the prompt open.
    ///
    /// @param id Stable ID for the confirmation prompt, unique in the current ImGui ID scope.
    /// @param title Decision to present. By default it uses the heading font at the dialog's title size.
    /// @param description Wrapping explanation of the action and its consequences.
    /// @param[in,out] open Set true to present the prompt. Cancellation clears it. Confirmation clears
    ///     it only when closeOnConfirm is true.
    /// @param options Panel size, action labels, destructive styling, media and link behavior.
    /// @return Confirm on activation even if the prompt stays open, Cancel on dismissal, otherwise None.
    [[nodiscard]] DialogResult AlertDialog(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const AlertDialogOptions& options
    );

} // namespace ImGida
