#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::CommandOverview, 384, 392},
            {"Basic", "A simple command menu in a dialog.", Samples::CommandBasic},
            {"Shortcuts", "", Samples::CommandShortcuts},
            {"Groups", "A command menu with groups, icons and separators.", Samples::CommandGroups},
            {"Scrollable", "Scroll through commands while the search field stays in place.",
             Samples::CommandScrollable},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identity for this palette."},
            {"commands", "Options", "Required",
             "Rows with optional groups, icons, shortcut hints and disabled states."},
            {"query", "std::string&", "Required",
             "Caller-owned search text. Clear it to start a fresh search."},
            {"open", "bool&", "Dialog",
             "Set to true to open. Selection, Escape or a backdrop click closes it."},
            {"placeholder", "const char*", "Built-in", "Hint shown while the filter is empty."},
            {"height", "float", "200", "Inline results height. Zero fits all unfiltered rows."},
            {"maxHeight", "float", "280", "Maximum dialog results height before scrolling."},
            {"width", "float", "384", "Dialog width in logical pixels, constrained to the viewport."},
        };
    } // namespace

    void DrawCommandPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Command",
            "Command menu for search and quick actions.",
            examples,
            "namespace ImGida {\n"
            "    int Command(std::string_view id, Options commands, std::string& query, "
            "const char* placeholder = \"Type a command...\", float height = 200);\n"
            "    int CommandDialog(std::string_view id, Options commands, std::string& query, "
            "bool& open, const char* placeholder = \"Type a command or search...\", "
            "float maxHeight = 280, float width = 384);\n"
            "}",
            "Type to filter, move with the arrow keys and press Enter to choose. Both functions return "
            "the original command index or -1. The host handles actions and shortcut bindings.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
