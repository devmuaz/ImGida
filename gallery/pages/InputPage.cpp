#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"API Key", "", Samples::InputApiKey, 320},
            {"Basic", "", Samples::InputBasic, 320},
            {"Field", "Pair an input with a label and a description.", Samples::InputField, 320},
            {"Field Group", "Use FieldSet to group related fields and actions.", Samples::InputFieldGroup,
             320},
            {"Disabled", "Disable the field and its editor while keeping the description readable.",
             Samples::InputDisabled, 320},
            {"Invalid", "Enter a value to clear the validation error.", Samples::InputInvalid, 320},
            {"File", "Choose a local picture. This example displays its name without uploading it.",
             Samples::InputFile, 320},
            {"Inline", "Place a search action beside the input.", Samples::InputInline, 320},
            {"Grid", "Place two inputs side by side in equal columns.", Samples::InputGrid, 384},
            {"Required", "Mark a required field with an asterisk and validate it on blur.",
             Samples::InputRequired, 320},
            {"Badge", "Add a badge to the label to highlight a new field.", Samples::InputBadge, 320},
            {"Input Group", "Place a prefix and an information icon inside the input.", Samples::InputAddons,
             320},
            {"Button Group", "Join the search button to the input with a shared border.",
             Samples::InputButtonGroup, 320},
            {"Form", "Combine text inputs, a country selector and actions in one form.", Samples::InputForm,
             384, 512},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID within the current ImGui scope."},
            {"value", "std::string&", "Required", "Caller-owned UTF-8 text."},
            {"placeholder", "const char*", "Empty", "Hint shown when the editor is empty."},
            {"width", "float", "0", "Logical pixels. Zero fills the available width."},
            {"disabled", "bool", "false", "Prevent editing and keyboard focus."},
            {"readOnly", "bool", "false", "Allow selection and copying without editing."},
            {"invalid", "bool", "false", "Use the validation border even while focused."},
            {"password", "bool", "false", "Mask the displayed text. The string stays in memory."},
            {"filename", "std::string_view", "Required",
             "Display name for FileInput. Empty shows its placeholder."},
            {"buttonText", "std::string_view", "Choose File", "Label for the file chooser action."},
            {"File placeholder", "std::string_view", "No file chosen",
             "FileInputOptions::placeholder when empty."},
            {"onSubmit", "Content", "{}", "Handle Enter separately from edits to the text."},
        };
    } // namespace

    void DrawInputPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Input",
            "Single-line text entry for forms and search.",
            examples,
            "namespace ImGida {\n"
            "    bool Input(std::string_view id, std::string& value, const InputOptions& options = {});\n"
            "    bool FileInput(std::string_view id, std::string_view filename, "
            "const FileInputOptions& options = {});\n"
            "}",
            "Input returns true when the text changes. FileInput returns true when activated. "
            "Your application owns the picker, the selected file and validation.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
