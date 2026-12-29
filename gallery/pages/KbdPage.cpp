#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::KbdOverview},
            {"Group", "Use KbdGroup to display several keys or shortcuts together.",
             Samples::KbdGroupExample},
            {"Button", "Add a key to a button with ButtonOptions::keys.", Samples::KbdButton},
            {"Tooltip", "Hover or focus Save and Print to see their keyboard shortcuts.",
             Samples::KbdTooltip},
            {"Input Group", "Press Command+K on macOS or Ctrl+K elsewhere to focus search.",
             Samples::KbdInputGroup, 320},
        };
        constexpr Parameter parameters[] = {
            {"key", "std::string_view", "Required", "A key name or symbol, such as Ctrl, ⌘ or ↵."},
            {"keys", "std::span<const std::string_view>", "Required", "One keycap per nonempty label."},
            {"gap", "float", "4", "Logical pixels between caps or on either side of the separator."},
            {"separator", "std::string_view", "{}", "Optional text between keys, such as +."},
            {"colors", "optional<ColorPair>", "Theme", "Override the neutral background and muted text."},
        };
    } // namespace

    void DrawKbdPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Kbd",
            "Display keyboard keys and shortcuts.",
            examples,
            "namespace ImGida {\n"
            "    void Kbd(std::string_view key);\n"
            "    float KbdWidth(std::string_view key);\n"
            "    float KbdGroupWidth(std::span<const std::string_view> keys, "
            "const KbdGroupOptions& options = {});\n"
            "    void KbdGroup(std::initializer_list<std::string_view> keys, "
            "const KbdGroupOptions& options = {});\n"
            "    void KbdGroup(std::span<const std::string_view> keys, "
            "const KbdGroupOptions& options = {});\n"
            "}",
            "Keycaps are display hints. Bind shortcuts in the host. KbdWidth returns a logical width for "
            "layout. "
            "ButtonOptions and TooltipOptions accept an array of labels in keys.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
