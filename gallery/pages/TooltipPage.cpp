#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "Hover or focus the button with Tab. Press Escape to dismiss the tooltip.",
             Samples::TooltipOverview},
            {"Side", "Choose a preferred side. The tooltip flips when space runs out.",
             Samples::TooltipSides},
            {"With Keyboard Shortcut", "Show a shortcut beside the label. This button copies ImGida.",
             Samples::TooltipShortcut},
            {"Disabled Button", "Explain why a disabled control is unavailable.", Samples::TooltipDisabled},
            {"Custom", "Change the color, delay, padding, corners and arrow for a single hint.",
             Samples::TooltipCustom},
        };
        constexpr Parameter parameters[] = {
            {"text", "std::string_view", "Required", "Literal UTF-8 text. An empty hint stays hidden."},
            {"side", "TooltipSide", "Top", "Top, Right, Bottom or Left relative to the trigger."},
            {"sideOffset", "float", "4", "Gap from the trigger to the arrow tip or bubble."},
            {"delay", "float", "0.35", "Seconds of pointer hover. Keyboard focus is immediate."},
            {"maxWidth", "float", "256", "Wrap long text within this width, including padding."},
            {"padding", "ImVec2", "{10, 5}", "Horizontal and vertical insets."},
            {"radius", "float", "7", "Corner radius."},
            {"arrow", "bool", "true", "Show a pointer toward the trigger."},
            {"colors", "optional<ColorPair>", "Theme::tooltip", "Override the background and foreground."},
            {"shortcut", "std::string_view", "{}", "Display a keyboard hint. Bind the command separately."},
        };
    } // namespace

    void DrawTooltipPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Tooltip",
            "Show a short hint when a control is hovered or focused.",
            examples,
            "namespace ImGida {\n"
            "    bool Tooltip(std::string_view text, const TooltipOptions& options = {});\n"
            "}",
            "Call Tooltip directly after its trigger each frame. It returns true while visible. "
            "Dimensions use logical pixels.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
