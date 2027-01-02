#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Horizontal placement for the pinned footer actions.
    enum class DialogFooterAlign {
        /// Align actions to the left.
        Start,

        /// Align actions to the right.
        End
    };

    /// Layout and controls for a modal dialog.
    struct DialogOptions {
        /// Requested panel width in logical pixels, limited by the viewport.
        float width = 384;

        /// Show the close button in the upper-right corner.
        bool showCloseButton = true;

        /// A positive height in logical pixels gives the body a scroll region limited by the available space.
        /// Zero fits the body to its content, subject to maxBodyHeight.
        float scrollHeight = 0;

        /// Draw actions pinned below the body, outside its scroll region. Use Row to group buttons.
        Content footer{};

        /// Align the pinned actions within the footer.
        DialogFooterAlign footerAlign = DialogFooterAlign::End;

        /// Override the active theme and enclosing style scopes for this instance.
        /// A non-null style.font takes precedence over the theme's heading font for the title.
        Style style{};

        /// Total height in logical pixels, limited to the viewport. A positive value takes priority
        /// over scrollHeight and lets the body scroll between the header and footer.
        float height = 0;

        /// Drag the header within the viewport work area. Reopening centers the dialog.
        bool movable = false;

        /// Allow a click on the backdrop to dismiss the dialog.
        bool dismissOnBackdrop = true;

        /// Horizontal and vertical body insets in logical pixels. Zero allows edge-to-edge content.
        Padding bodyPadding{16, 16};

        /// Separate the header from the body with a horizontal rule.
        bool showHeaderSeparator = false;

        /// Allow Escape to dismiss this dialog independently of its close button and backdrop.
        bool dismissOnEscape = true;

        /// Show a vertical scrollbar when the scrolling body overflows. Hiding the bar still allows
        /// scrolling with the mouse wheel.
        bool showBodyScrollbar = false;

        /// Reset both scroll axes this frame, for example to reveal validation feedback. The scroll
        /// position also resets when the dialog opens.
        bool resetScroll = false;

        /// Fit the body to its content up to this many logical pixels or the available viewport height,
        /// whichever is smaller. Zero disables the cap. Explicit height and scrollHeight take priority.
        float maxBodyHeight = 0;

        /// Allow wide content to scroll horizontally in a scrolling body. Both scrollbars are shown
        /// as needed, independently of showBodyScrollbar.
        bool horizontalBodyScroll = false;
    };

    /// Submit this modal every frame. Opening requests focus for the first focusable control in the body.
    /// Escape, the corner button or a click on the backdrop dismisses it.
    ///
    /// @param id Stable ID for the dialog, unique in the current ImGui ID scope.
    /// @param title Wrapping title. By default it uses the heading font at the dialog's title size.
    /// @param description Muted text below the heading. Leave empty to omit it.
    /// @param[in,out] open Set true to present the dialog. Dismissal sets it to false.
    /// @param body Submit controls while open. The callback may set open to false to dismiss the dialog.
    /// @param width Requested panel width in logical pixels, limited by the viewport.
    void Dialog(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const Content& body,
        float width = 384.0f
    );

    /// Submit a modal with optional scrolling and a pinned footer every frame. By default, Escape
    /// dismisses the topmost dialog even when the corner button is hidden. Set dismissOnEscape to
    /// false to suppress this. A disabled dialog defers opening until enabled.
    ///
    /// @param id Stable ID for the dialog, unique in the current ImGui ID scope.
    /// @param title Wrapping title. By default it uses the heading font at the dialog's title size.
    /// @param description Muted text below the heading. Leave empty to omit it.
    /// @param[in,out] open Set true to present the dialog. Dismissal sets it to false.
    /// @param body Submit controls while open. The callback may set open to false to dismiss the dialog.
    /// @param options Geometry, header, dismissal, scroll region and footer settings.
    void Dialog(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const Content& body,
        const DialogOptions& options
    );

    /// Draw a wrapping paragraph using the dialog body line spacing.
    ///
    /// @param text Literal UTF-8 paragraph. Empty text takes no space.
    void DialogParagraph(std::string_view text);

    /// Draw a right-aligned tinted footer at the end of a non-scrolling body. Use DialogOptions::footer to
    /// pin actions below a scrolling body.
    ///
    /// @param actions Draw the action buttons. Use ImGui::SameLine() between adjacent buttons.
    void DialogFooter(const Content& actions);

} // namespace ImGida
