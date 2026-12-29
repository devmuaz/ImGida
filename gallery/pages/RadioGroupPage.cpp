#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "", Samples::RadioGroupBasic},
            {"Description", "Add a description below each label to explain the choices.",
             Samples::RadioGroupDescription},
            {"Choice Card", "Use RadioCards to make the entire card clickable.",
             Samples::RadioGroupChoiceCard, 384},
            {"Fieldset", "Use FieldSet to give the group a legend and a description.",
             Samples::RadioGroupFieldset, 336},
            {"Disabled", "Disable one option or set disabled on the group to disable all choices.",
             Samples::RadioGroupDisabled},
            {"Invalid", "Choose another notification preference to clear the validation error.",
             Samples::RadioGroupInvalid, 320},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID for the group."},
            {"choices", "Options", "Required", "Options with unique IDs, labels and optional descriptions."},
            {"selected", "int&", "Required", "Selected index, or -1 when no option is selected."},
            {"orientation", "Orientation", "Vertical",
             "Arrange rows vertically or horizontally. Cards stack vertically."},
            {"disabled", "bool", "false", "Disable every item. Use Option::disabled for a single choice."},
            {"invalid", "bool", "false", "Mark enabled options with the error color."},
            {"spacing", "float", "-1",
             "Gap in logical pixels. Defaults to 11 vertically, 4 horizontally and 8 for cards."},
            {"labelGap", "float", "8", "Space between the leading indicator and label in plain rows."},
        };
    } // namespace

    void DrawRadioGroupPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Radio Group",
            "Choose at most one option from a set of radio buttons.",
            examples,
            "namespace ImGida {\n"
            "    bool RadioGroup(std::string_view id, Options choices, int& selected, "
            "Orientation orientation = Orientation::Vertical, "
            "const RadioGroupOptions& options = {});\n"
            "    bool RadioCards(std::string_view id, Options choices, int& selected, "
            "const RadioGroupOptions& options = {});\n"
            "}",
            "Returns true when the selection changes. Click an option or use the arrow keys to move "
            "between enabled choices. Home and End select the first and last enabled options.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
