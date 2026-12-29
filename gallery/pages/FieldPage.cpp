#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Payment Method", "", Samples::FieldPayment, 448, 832},
            {"Input", "", Samples::FieldInput, 320},
            {"Textarea", "", Samples::FieldTextarea, 320},
            {"Select", "", Samples::FieldSelect, 320},
            {"Slider", "Drag either handle or use the arrow keys to adjust the range.", Samples::FieldSlider,
             320},
            {"Fieldset", "Use a legend and a description for related fields.", Samples::FieldAddress, 384},
            {"Checkbox", "", Samples::FieldCheckbox, 320, 512},
            {"Radio", "", Samples::FieldRadio, 336},
            {"Switch", "", Samples::FieldSwitch, 228},
            {"Choice Card", "Select an environment by clicking anywhere on a card or using the arrow keys.",
             Samples::FieldChoiceCard, 320},
            {"Field Group", "Stack related controls with FieldGroup and divide sections with Separator.",
             Samples::FieldNotifications, 320, 384},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable scope for the label and controls."},
            {"label", "std::string_view", "Required",
             "Click to focus the first control. Empty omits the label."},
            {"control", "Content", "Required", "Draw the editor here. Your application owns its data."},
            {"description", "std::string_view", "Empty", "Muted helper text that wraps to fit."},
            {"error", "std::string_view", "Empty", "Validation message below the field."},
            {"disabled", "bool", "false", "Disable the label and controls together."},
            {"orientation", "Orientation", "Vertical", "Horizontal places the control beside the label."},
            {"required", "bool", "false", "Mark the label with an asterisk."},
            {"invalid", "bool", "false", "Highlight the label. Set invalid on the input for its border."},
            {"descriptionAbove", "bool", "false", "Place the description above a stacked editor."},
            {"gap", "float", "20 / 16", "Logical pixels between items in FieldGroup or FieldRow."},
            {"minWidth", "float", "96", "Stack a FieldRow when each column cannot fit this width."},
        };
    } // namespace

    void DrawFieldPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Field",
            "Combine labels, controls and helper text into forms and groups.",
            examples,
            "namespace ImGida {\n"
            "    void Field(std::string_view id, std::string_view label, const Content& control, "
            "const FieldOptions& options = {});\n"
            "    void FieldDescription(std::string_view text, float width = 0);\n"
            "    void FieldGroup(std::string_view id, const Content& fields, float gap = 20);\n"
            "    void FieldRow(std::string_view id, std::initializer_list<FieldColumn> fields, "
            "float gap = 16, float minWidth = 96);\n"
            "    void FieldSet(std::string_view id, std::string_view legend, const Content& fields, "
            "std::string_view description = {});\n"
            "}",
            "Include <ImGida/Field.hpp>. The callbacks run in the current frame. "
            "Read changes from the controls and handle validation in your application.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
