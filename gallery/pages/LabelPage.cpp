#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"With Input", "Click the label to focus the email field, then start typing.",
             Samples::LabelInput, 320},
            {"With Checkbox",
             "Click the label or the checkbox to change the setting. The description stays passive.",
             Samples::LabelCheckbox, 320},
            {"Required",
             "Mark a required field with an asterisk. Clear the name to see the validation message.",
             Samples::LabelRequired, 320},
            {"Optional", "Keep the optional hint separate from the clickable label.", Samples::LabelOptional,
             320},
            {"Disabled", "Turn on the switch to enable both the label and its input.", Samples::LabelDisabled,
             320},
            {"Long Label",
             "The question wraps to the available width. Click any line to focus the text area.",
             Samples::LabelWrapped, 320},
        };

        constexpr Parameter parameters[] = {
            {"text", "std::string_view", "Required", "Literal UTF-8 text. Empty text takes no space."},
            {"disabled", "bool", "false",
             "Mute the label and ignore clicks. Set the control's state separately."},
        };
    } // namespace

    void DrawLabelPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Label",
            "Name a control and choose what happens when its label is clicked.",
            examples,
            "bool ImGida::Label(std::string_view text, bool disabled = false);",
            "Returns true on a left press. Tab skips the label. Use ImGui::PushID for repeated labels.",
            parameters,
            224};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
