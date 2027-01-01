#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::DialogOverview},
            {"Custom Close Button", "Add a custom Close action to the footer.",
             Samples::DialogCustomCloseButton},
            {"No Close Button",
             "Hide the corner button. Press Escape or click outside to dismiss the dialog.",
             Samples::DialogNoCloseButton},
            {"Sticky Footer",
             "Drag the header to move the dialog. The footer stays visible while the body scrolls.",
             Samples::DialogStickyFooter},
            {"Scrollable Content",
             "Fit the body to its content up to a height limit, then scroll below the header.",
             Samples::DialogScrollableContent},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identity for this dialog."},
            {"title", "std::string_view", "Required", "Heading at the top of the panel."},
            {"description", "std::string_view", "Required", "Wrapping text below the title."},
            {"open", "bool&", "Required", "Set to true to open. Clear it to dismiss."},
            {"body", "Content", "Required", "Draw controls or text here. Pass {} for a header only."},
            {"width", "float", "384", "Panel width in logical pixels, limited by the viewport."},
            {"showCloseButton", "bool", "true", "Show the close button in the top-right corner."},
            {"scrollHeight", "float", "0",
             "Positive values give the body a scroll region in logical pixels."},
            {"footer", "Content", "{}", "Draw actions below the body, outside the scroll region."},
            {"footerAlign", "DialogFooterAlign", "End", "Use Start for left-aligned actions."},
            {"height", "float", "0",
             "Set the total height, including the header and footer. Overrides scrollHeight."},
            {"movable", "bool", "false", "Drag the header within the viewport."},
            {"dismissOnBackdrop", "bool", "true", "Allow an outside click to close the dialog."},
            {"bodyPadding", "Padding", "{16, 16}", "Use zero for edge-to-edge content."},
            {"showHeaderSeparator", "bool", "false", "Draw a divider below the header."},
            {"dismissOnEscape", "bool", "true", "Allow Escape to close the topmost dialog."},
            {"showBodyScrollbar", "bool", "false", "Show a scrollbar when the body overflows vertically."},
            {"resetScroll", "bool", "false", "Return the scrolling body to the top this frame."},
            {"maxBodyHeight", "float", "0",
             "Fit the body up to this limit. Explicit height and scrollHeight take priority."},
            {"horizontalBodyScroll", "bool", "false",
             "Allow wide content to scroll horizontally. Show either scrollbar as needed in a scrolling "
             "body."},
        };
    } // namespace

    void DrawDialogPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Dialog",
            "Open a window that blocks interaction with the content underneath.",
            examples,
            "void Dialog(std::string_view id, std::string_view title, std::string_view description, "
            "bool& open, const Content& body, float width = 384);\n"
            "void Dialog(std::string_view id, std::string_view title, std::string_view description, "
            "bool& open, const Content& body, const DialogOptions& options);\n"
            "void DialogParagraph(std::string_view text);\n"
            "void DialogFooter(const Content& actions);",
            "Submit Dialog every frame. By default, Escape, the corner button and backdrop clicks clear "
            "open. "
            "Use DialogFooter at the end of a simple body or set DialogOptions::footer to keep actions "
            "outside a scrolling body.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
