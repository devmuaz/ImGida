#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Search Field", "Type to filter project names or clear the query to show all projects.",
             Samples::FormsSearchField, 300},
            {"Password Field", "Use the eye button to reveal or hide the sample password.",
             Samples::FormsPasswordField, 300},
            {"Number Input", "Type a zoom level or step through quarter increments from 0.5 to 4.",
             Samples::FormsNumberInput, 220},
            {"Responsive Rows",
             "Click a label to focus its control. Narrow the window to stack each control below its "
             "description.",
             Samples::FormsResponsive, 456},
        };
        constexpr Parameter parameters[] = {
            {"query", "std::string&", "Required", "Keep the current search text between frames."},
            {"clearable", "bool", "true", "Offer a clear action while the query has text."},
            {"buffer", "std::span<char>", "Required", "Edit a password in a null-terminated buffer."},
            {"revealed", "bool&", "Required", "Keep this false to mask the password."},
            {"showIcon, hideIcon", "Icon", "nullptr", "Supply both to replace the visibility labels."},
            {"showLabel, hideLabel", "std::string_view", "Show, Hide",
             "Use these labels as tooltips when both icons are present."},
            {"revision", "unsigned", "0", "Increment after clearing or replacing the buffer externally."},
            {"value", "int&, float&, double&", "Required", "Edit a number owned by the caller."},
            {"min, max", "std::optional<double>", "None", "Clamp edited values to this range."},
            {"step", "double", "1", "A positive value enables step buttons when they fit."},
            {"description", "std::string_view", "Empty", "Optional text under the title."},
            {"controlWidth", "float", "160", "Reserve a trailing column. Zero always stacks."},
            {"measureControl", "std::function<float()>", "Empty",
             "Measure a preferred width under the row font before placing the control."},
            {"minLabelWidth", "float", "160", "Stack the row when the label has less room."},
            {"onSubmit", "Content", "{}", "Handle Enter separately from edits to the text."},
            {"invalid", "bool", "false", "Show the validation border on a field."},
        };
    } // namespace

    void DrawFormsPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Forms",
            "Pair labels and descriptions with search, password and numeric controls.",
            examples,
            "namespace ImGida {\n"
            "    bool SearchField(std::string_view id, std::string& query, const SearchFieldOptions& options "
            "= {});\n"
            "    bool PasswordField(std::string_view id, std::span<char> buffer, bool& revealed, "
            "const PasswordFieldOptions& options = {});\n"
            "    bool NumberInput(std::string_view id, int& value, const NumberInputOptions& options = {});\n"
            "    void FormRow(std::string_view id, std::string_view title, const Content& control, const "
            "FormRowOptions& options = {});\n"
            "}",
            "SearchField, PasswordField and NumberInput return true on an edit. NumberInput also accepts "
            "float and double. "
            "FormRow runs its control exactly once.",
            parameters,
            248};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
