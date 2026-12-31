#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Presets", "Change the theme of the same workspace without changing its controls.",
             Samples::CustomPresets, 364},
            {"Style scopes", "Hover and press the buttons to compare inherited and local styles.",
             Samples::CustomStyles, 310},
            {"Custom renderer", "Keep the button's input and focus handling while replacing its appearance.",
             Samples::CustomRenderer, 184},
            {"Picker slots", "Open the priority picker to see its custom rows and footer.",
             Samples::CustomPicker, 148},
            {"Headless switch", "Toggle the switch with a click or Space. All the visuals come from Draw.",
             Samples::CustomBehavior, 216},
            {"Motion", "Advance the transfer, then disable animation and reset it.", Samples::CustomMotion,
             300},
        };
        constexpr Parameter parameters[] = {
            {"theme", "Theme", "DarkTheme()",
             "Shared palette, dimensions, typography, motion and component defaults."},
            {"style", "Style", "{}", "Sparse overrides for individual properties and states."},
            {"render", "Renderer", "{}",
             "Paint an existing control using its final bounds and interaction state."},
        };
    } // namespace

    void DrawCustomizationPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Customization",
            "Adapt a component or draw a new one with the same input behavior.",
            examples,
            "ImGida::Styled(Component target, const Style& style, Fn&& content);",
            "Styles are scoped to the current context. Render callbacks use screen pixels.",
            parameters,
            320};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
