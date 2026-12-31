#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::TabsOverview, 400, 384},
            {"Line", "Use TabVariant::Line to underline the selected tab.", Samples::TabsLine},
            {"Vertical", "Use Orientation::Vertical to stack the tabs.", Samples::TabsVertical},
            {"Disabled", "", Samples::TabsDisabled},
            {"Icons", "", Samples::TabsIcons},
        };
        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identity for this tab list."},
            {"choices", "Options", "Required",
             "Tabs in display order with unique IDs, labels and optional icons."},
            {"selected", "int&", "Required", "Zero-based tab index, or -1 for no selection."},
            {"orientation", "Orientation", "Horizontal", "Arrange tabs in a row or a column."},
            {"variant", "TabVariant", "Default", "Use a muted track or a line under the active tab."},
            {"fillWidth", "bool", "false",
             "Use TabsOptions to evenly distribute tabs across the available width."},
            {"item", "Renderer", "{}", "Paint each visible option using its final bounds and state."},
            {"style", "Style", "{}",
             "Override inherited properties for this instance, including supported interaction states."},
        };
    } // namespace

    void DrawTabsPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Tabs",
            "Switch between related panels of content, one at a time.",
            examples,
            "bool Tabs(std::string_view id, Options choices, int& selected, "
            "Orientation orientation = Orientation::Horizontal, "
            "TabVariant variant = TabVariant::Default);\n"
            "bool Tabs(std::string_view id, Options choices, int& selected, const TabsOptions& options);",
            "Returns true when the selection changes. Draw the selected panel after Tabs. "
            "Arrow keys, Home and End skip disabled tabs.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
