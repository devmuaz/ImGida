#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Text Roles", "Combine a heading, body text and caption in one stack.", Samples::TypographyRoles,
             340},
            {"Alignment", "Place text at the start, center or end of the available line.",
             Samples::TypographyAlignment, 340},
            {"Code", "Pass a monospace font to display source text on a tinted background.",
             Samples::TypographyCode, 320},
            {"Link", "Use the link to show or hide details. Tab and Space work too.", Samples::TypographyLink,
             320},
        };

        constexpr Parameter parameters[] = {
            {"text", "std::string_view", "Required", "Literal UTF-8 text, including any ## markers."},
            {"id", "std::string_view", "Required for Link",
             "Stable identifier independent of the visible label."},
            {"width", "float", "0",
             "Natural width for start alignment. Other alignments fill the available line."},
            {"align", "Alignment", "Start",
             "Position each line independently. Stretch fills the block and starts text on the left."},
            {"wrap", "bool", "true", "Wrap to the width. Disable to clip long lines."},
            {"lineHeight", "float", "0", "Baseline spacing in logical pixels. Zero follows the font."},
            {"style", "Style", "{}", "Customize the font, size, colors, padding and border."},
            {"render", "Renderer", "{}", "Replace painting for a visible text block."},
            {"stacked", "bool", "false",
             "Always put the property value below the label. By default it stacks when needed."},
        };
    } // namespace

    void DrawTypographyPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Typography",
            "Display readable text, code and keyboard-accessible links.",
            examples,
            "namespace ImGida {\n"
            "    void Text(std::string_view text, const TypographyOptions& options = {});\n"
            "    void Heading(std::string_view text, const TypographyOptions& options = {});\n"
            "    void Paragraph(std::string_view text, const TypographyOptions& options = {});\n"
            "    void Caption(std::string_view text, const TypographyOptions& options = {});\n"
            "    void Code(std::string_view text, const TypographyOptions& options = {});\n"
            "    bool Link(std::string_view id, std::string_view text, const TypographyOptions& options = "
            "{});\n"
            "    float TextWidth(std::string_view text, const TypographyOptions& options = {});\n"
            "    void Property(std::string_view label, std::string_view value, const PropertyOptions& "
            "options = {});\n"
            "}",
            "Link returns true on activation. The application chooses the action.",
            parameters,
            224};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
