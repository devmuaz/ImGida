#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Horizontal", "Drag the line or use Left and Right. Double-click to reset the folder width.",
             Samples::SplitterHorizontal, 456},
            {"Vertical", "Edit a note and use the divider to give its preview more room.",
             Samples::SplitterVertical, 400},
        };
        constexpr Parameter parameters[] = {
            {"firstSize", "float&", "Required", "Preferred first pane size in logical pixels."},
            {"first, second", "Content", "Required", "Draw each pane in an independent scroll area."},
            {"orientation", "Orientation", "Horizontal", "Arrange panes left to right or top to bottom."},
            {"width, height", "float", "0", "Zero fills the remaining space on the corresponding axis."},
            {"minFirst, minSecond", "float", "64", "Minimum sizes shrink proportionally in tight layouts."},
            {"thickness", "float", "8", "Divider hit target thickness."},
            {"keyboardStep", "float", "8", "Logical pixels per arrow key press."},
            {"resetSize", "Optional float", "Empty", "Double-click to restore this first pane size."},
            {"disabled", "bool", "false", "Lock the divider and keep both panes interactive."},
            {"render", "Renderer", "Empty", "Paint the divider inside its current bounds."},
            {"options.first, options.second", "SplitterPaneOptions", "{}",
             "Set padding, background, radius, corners and a scroll reset callback for each pane."},
            {"style", "Style", "{}", "Set padding inside both panes or override the divider colors."},
        };
    } // namespace

    void DrawSplitterPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Splitter",
            "Resize two panes with the pointer or arrow keys.",
            examples,
            "namespace ImGida {\n"
            "    bool Splitter(std::string_view id, float& firstSize, const Content& first, const Content& "
            "second, const SplitterOptions& options = {});\n"
            "}",
            "Returns true when a drag, arrow key or double-click changes the preferred size. Resizing the "
            "host window preserves that preference.",
            parameters,
            296};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
