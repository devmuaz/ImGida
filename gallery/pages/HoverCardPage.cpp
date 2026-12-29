#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::HoverCardOverview},
            {"Basic", "", Samples::HoverCardBasic},
            {"Sides", "", Samples::HoverCardSides, 0, 352},
        };
        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identifier for this preview."},
            {"preview", "Content", "Required", "Draw the card contents while open."},
            {"width", "float", "256", "Width including padding, in logical pixels."},
            {"side", "HoverCardSide", "Bottom", "Top, Right, Bottom or Left. Flips near viewport edges."},
            {"sideOffset", "float", "4", "Gap between the trigger and card."},
            {"alignOffset", "float", "4", "Shift from center along the trigger edge, right or down."},
            {"openDelay", "float", "0.35",
             "Seconds of hover before opening. Keyboard focus opens immediately."},
            {"closeDelay", "float", "0.18", "Seconds to move between the trigger and card."},
        };
    } // namespace

    void DrawHoverCardPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Hover Card",
            "Preview the content behind a link on hover or keyboard focus.",
            examples,
            "namespace ImGida {\n"
            "    void HoverCard(std::string_view id, const Content& preview, float width = 256);\n"
            "    void HoverCard(std::string_view id, const Content& preview, "
            "const HoverCardOptions& options);\n"
            "    void HoverCardContent(std::string_view title, std::string_view description, "
            "std::string_view caption = {});\n"
            "}",
            "Call HoverCard immediately after the trigger each frame. Move into the card to keep it open "
            "or press Escape to dismiss it. Use HoverCardContent for a title, description and optional "
            "caption.",
            parameters,
            320};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
