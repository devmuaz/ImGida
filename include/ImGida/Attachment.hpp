#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>
#include <imgui.h>

namespace ImGida {

    /// File status supplied by the caller. The application owns the transfer and reports progress in the
    /// description.
    enum class AttachmentState {
        /// Show a dashed outline for a pending file.
        Idle,

        /// Show the transfer indicator while the file uploads.
        Uploading,

        /// Keep the transfer indicator visible during subsequent processing.
        Processing,

        /// Use error colors and allow a retry action when configured.
        Error,

        /// Show the completed preview with a solid outline.
        Done
    };

    /// Presentation and available actions for a file preview.
    struct AttachmentOptions {
        /// Choose the border, transfer indicator and error treatment.
        AttachmentState state = AttachmentState::Done;

        /// Place media beside the text horizontally or above it vertically.
        Orientation orientation = Orientation::Horizontal;

        /// Optional square preview. Keep the texture alive until the renderer has drawn the frame.
        /// An empty texture uses the file glyph or transfer indicator.
        ImTextureRef image{};

        /// Offer a separate Remove action.
        bool removable = false;

        /// Logical card width. Zero requests 384 pixels horizontally or 120 vertically.
        float width = 0;

        /// Compact and ExtraSmall shrink horizontal previews. Vertical previews use the card width.
        Size size = Size::Standard;

        /// Optional replacement for the file glyph or transfer spinner. Active transfers draw it over the
        /// preview.
        Icon icon = nullptr;

        /// Allow activation of the card to request Open. The separate action buttons work independently.
        bool trigger = true;

        /// Offer a separate Copy action.
        bool copyable = false;

        /// Offer Retry when the state is Error.
        bool retryable = false;

        /// Mute the filename and, when motion is enabled, animate a highlight across it in any state.
        bool shimmer = false;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Request for the host to handle after submitting an attachment.
    enum class AttachmentAction {
        /// No action was activated this frame.
        None,

        /// The user activated the card.
        Open,

        /// The user requested removal of the attachment.
        Remove,

        /// The user requested a copy of the attachment.
        Copy,

        /// The user requested another attempt after an error.
        Retry
    };

    /// Draw a file preview with optional action buttons. Separate actions take precedence over the card
    /// trigger.
    ///
    /// @param id Stable ID for the file preview, unique in the current ImGui ID scope.
    /// @param filename Single-line display name, shortened to fit the card.
    /// @param description Optional single line for size, type or progress, shortened to fit the card.
    /// @param options State, layout, preview media and actions available for this file.
    /// @return The requested action this frame, or AttachmentAction::None.
    [[nodiscard]] AttachmentAction Attachment(
        std::string_view id,
        std::string_view filename,
        std::string_view description = {},
        const AttachmentOptions& options = {}
    );

    /// Borrowed data for one card in an attachment strip.
    struct AttachmentEntry {
        /// Stable ID, unique within the strip.
        std::string_view id;

        /// Display name shown on the card.
        std::string_view filename;

        /// Optional second line of file metadata or transfer progress.
        std::string_view description{};

        /// Presentation and action settings for this card.
        AttachmentOptions options{};
    };

    /// The action reported by a strip of attachments for one frame.
    struct AttachmentEvent {
        /// Zero-based position in the supplied entries, or -1 when idle.
        int index = -1;

        /// Requested operation, or AttachmentAction::None when idle.
        AttachmentAction action = AttachmentAction::None;
    };

    /// Draw a horizontal strip of cards. The strip snaps to card boundaries after horizontal wheel input
    /// stops.
    ///
    /// @param id Stable ID for the scrolling strip, unique in the current ImGui ID scope.
    /// @param entries Cards in display order. Keep their data valid through the call and apply removals
    ///     afterward.
    /// @return The activated entry and action, or an event with index -1 and action None.
    [[nodiscard]] AttachmentEvent AttachmentGroup(
        std::string_view id,
        std::span<const AttachmentEntry> entries
    );

} // namespace ImGida
