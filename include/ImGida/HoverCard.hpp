#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Preferred placement of the preview relative to its anchor.
    enum class HoverCardSide {
        /// Place it above the anchor.
        Top,

        /// Place it to the right of the anchor.
        Right,

        /// Place it below the anchor.
        Bottom,

        /// Place it to the left of the anchor.
        Left
    };

    /// Size, position and timing of a passive preview.
    struct HoverCardOptions {
        /// Card width in logical pixels, including padding.
        float width = 256;

        /// Preferred side of the trigger. The card can move to another side near viewport edges.
        HoverCardSide side = HoverCardSide::Bottom;

        /// Gap between the trigger and card in logical pixels.
        float sideOffset = 4;

        /// Shift from center along the trigger edge in logical pixels. Positive values move right or down.
        float alignOffset = 4;

        /// Pointer hover time in seconds before opening. Keyboard focus opens the card immediately.
        float openDelay = .35f;

        /// Grace period in seconds for crossing the gap between trigger and card.
        float closeDelay = .18f;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Attach a delayed preview to the preceding item each frame. Hovering the card keeps it visible. Pointer
    /// clicks pass through the card.
    ///
    /// @param id Stable ID for the hover card, unique in the current ImGui ID scope.
    /// @param preview Draw the passive preview while visible. Use Popover for interactive content.
    /// @param width Card width in logical pixels, including padding.
    void HoverCard(std::string_view id, const Content& preview, float width = 256.0f);

    /// Attach a preview to the preceding item each frame. Escape dismisses it until the trigger loses hover
    /// and keyboard focus.
    ///
    /// @param id Stable ID for the hover card, unique in the current ImGui ID scope.
    /// @param preview Draw the passive preview while visible. Use Popover for interactive content.
    /// @param options Card size, placement and hover timing.
    void HoverCard(std::string_view id, const Content& preview, const HoverCardOptions& options);

    /// Draw a heading, body and optional caption inside a hover card.
    ///
    /// @param title Heading in the medium font.
    /// @param description Body text that wraps to the available width.
    /// @param caption Optional smaller, muted line below the body.
    void HoverCardContent(
        std::string_view title,
        std::string_view description,
        std::string_view caption = {}
    );

} // namespace ImGida
