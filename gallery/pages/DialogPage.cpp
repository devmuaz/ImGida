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
            {"Sticky Footer", "Keep actions visible while the content scrolls.", Samples::DialogStickyFooter},
            {"Scrollable Content", "Scroll long content while the header stays in view.",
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
            "Submit Dialog every frame. Escape, the corner button and backdrop clicks clear open. "
            "Use DialogFooter at the end of a simple body or set DialogOptions::footer to keep actions "
            "outside a scrolling body.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
