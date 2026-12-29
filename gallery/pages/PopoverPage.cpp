#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::PopoverOverview},
            {"Basic", "A simple popover with a title and description.", Samples::PopoverBasic},
            {"Align", "Use PopoverOptions::align to align the panel with the trigger.",
             Samples::PopoverAlignExample},
            {"With Form", "Edit the width and height inside the popover.", Samples::PopoverWithForm},
        };
        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identifier for the trigger and panel."},
            {"label", "std::string_view", "Required", "Text for the built-in button."},
            {"items", "Content", "Required", "Draw the panel contents while open."},
            {"width", "float", "288", "Panel width including padding, in logical pixels."},
            {"align", "PopoverAlign", "Center", "Start, Center or End relative to the trigger."},
            {"alignOffset", "float", "0", "Horizontal shift. Positive values move right."},
            {"sideOffset", "float", "4", "Gap between the trigger and panel."},
            {"radius", "float", "10", "Panel corner radius."},
            {"trigger", "ButtonOptions", "Outline", "Customize the button size, variant or icon."},
        };
    } // namespace

    void DrawPopoverPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Popover",
            "Open a floating panel with text, form fields or other controls.",
            examples,
            "namespace ImGida {\n"
            "    void Popover(std::string_view id, std::string_view label, const Content& items, "
            "float width = 288, Icon icon = nullptr);\n"
            "    void Popover(std::string_view id, std::string_view label, const Content& items, "
            "const PopoverOptions& placement, "
            "const ButtonOptions& trigger = {.variant = ButtonVariant::Outline});\n"
            "    void PopoverAtLastItem(std::string_view id, bool activated, const Content& items, "
            "const PopoverOptions& options);\n"
            "    void PopoverHeader(std::string_view title, std::string_view description = {});\n"
            "}",
            "Call Popover each frame or use PopoverAtLastItem immediately after a custom trigger. "
            "Keep form values in the caller. Press Escape or click outside to close the panel.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
