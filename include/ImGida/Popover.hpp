#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Open a panel from an outline button. Escape or a click outside dismisses it. A final ButtonGroup slot
    /// aligns the panel to the right edge of the trigger.
    ///
    /// @param id Stable ID for the popover, unique in the current ImGui ID scope.
    /// @param label Trigger text. Leave empty with an icon for an icon-only button.
    /// @param items Draw interactive panel content synchronously while open.
    /// @param width Requested panel width in logical pixels, limited by the viewport.
    /// @param icon Optional leading icon for the trigger.
    void Popover(
        std::string_view id,
        std::string_view label,
        const Content& items,
        float width = 288,
        Icon icon = nullptr
    );

    /// Horizontal alignment of a panel and its trigger before applying offsets.
    enum class PopoverAlign {
        /// Align the left edges.
        Start,

        /// Align the horizontal centers.
        Center,

        /// Align the right edges.
        End
    };

    /// Panel geometry and placement relative to an anchor.
    struct PopoverOptions {
        /// Requested panel width in logical pixels, limited by the viewport. Dropdown menus use it as a
        /// minimum.
        float width = 288;

        /// Horizontal alignment relative to the trigger.
        PopoverAlign align = PopoverAlign::Center;

        /// Horizontal shift in logical pixels. Positive values move the panel right.
        float alignOffset = 0;

        /// Gap in logical pixels below the trigger, or above it when the panel flips.
        float sideOffset = 4;

        /// Corner radius in logical pixels. Negative values produce square corners.
        float radius = 10;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Draw a configurable button and its anchored panel. The button stays highlighted while the panel is
    /// open.
    ///
    /// @param id Stable ID for the popover, unique in the current ImGui ID scope.
    /// @param label Trigger text. Leave empty with an icon for an icon-only button.
    /// @param items Draw interactive panel content synchronously while open.
    /// @param placement Panel width, alignment, offsets and corner radius.
    /// @param trigger Appearance and interaction settings for the built-in trigger button.
    void Popover(
        std::string_view id,
        std::string_view label,
        const Content& items,
        const PopoverOptions& placement,
        const ButtonOptions& trigger = {.variant = ButtonVariant::Outline}
    );

    /// Center a panel on the preceding item. Call every frame immediately after the anchor, even when it was
    /// not activated.
    ///
    /// @param id Stable ID for the popover, unique in the current ImGui ID scope.
    /// @param activated True in the frame the preceding item was activated.
    /// @param items Draw interactive panel content synchronously while open.
    /// @param width Requested panel width in logical pixels, limited by the viewport.
    void PopoverAtLastItem(std::string_view id, bool activated, const Content& items, float width = 288);

    /// Anchor a panel to the preceding item with custom placement. Submit both the anchor and this call every
    /// frame.
    ///
    /// @param id Stable ID for the popover, unique in the current ImGui ID scope.
    /// @param activated True in the frame the preceding item was activated.
    /// @param items Draw interactive panel content synchronously while open.
    /// @param options Panel width, alignment, offsets and corner radius.
    void PopoverAtLastItem(
        std::string_view id,
        bool activated,
        const Content& items,
        const PopoverOptions& options
    );

    /// Draw a medium title and optional muted description in the current popover.
    ///
    /// @param title Heading text.
    /// @param description Supporting text that wraps to the panel width.
    void PopoverHeader(std::string_view title, std::string_view description = {});

} // namespace ImGida
