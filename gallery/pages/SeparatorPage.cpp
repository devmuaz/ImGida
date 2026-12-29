#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "", Samples::SeparatorBasic, 384},
            {"Vertical", "Use Orientation::Vertical to separate items on the same line.",
             Samples::SeparatorVertical},
            {"Menu", "Set the divider height to span both the menu title and its description.",
             Samples::SeparatorMenu},
            {"List", "Draw a horizontal separator between rows, leaving the last row open.",
             Samples::SeparatorList, 384},
        };

        constexpr Parameter parameters[] = {
            {"orientation", "Orientation", "Horizontal",
             "Horizontal divides rows. Vertical divides adjacent items."},
            {"length", "float", "0",
             "Logical pixels. Zero uses the remaining width or one text line of height."},
        };
    } // namespace

    void DrawSeparatorPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{"Separator",
                                      "Visually separate related sections of content.",
                                      examples,
                                      "namespace ImGida {\n"
                                      "    void Separator(Orientation orientation = Orientation::Horizontal, "
                                      "float length = 0.0f);\n"
                                      "}",
                                      "The divider uses the theme border color and is one logical pixel "
                                      "thick. It takes no keyboard focus.",
                                      parameters,
                                      288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
