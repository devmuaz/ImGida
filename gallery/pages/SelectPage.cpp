#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "", Samples::SelectBasic, 192},
            {"Align Item With Trigger",
             "Turn alignment on to place the selected row over the trigger. "
             "Turn it off to open the list below or above the trigger.",
             Samples::SelectAlignment, 320},
            {"Groups", "Set each option's group and enable groupSeparators to divide sections.",
             Samples::SelectGroups, 192},
            {"Scrollable", "Scroll with the wheel, hover an edge arrow or type a time zone to jump to it.",
             Samples::SelectScrollable, 256},
            {"Disabled", "", Samples::SelectDisabled, 192},
            {"Invalid", "Set invalid on both Field and Select. Choose a fruit to clear the error.",
             Samples::SelectInvalid, 192},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID for the trigger and popup."},
            {"choices", "Options", "Required", "Borrowed options with unique IDs in display order."},
            {"selected", "int&", "Required", "Caller-owned index. Use -1 for no selection."},
            {"placeholder", "const char*", "Select an option", "Hint shown when nothing is selected."},
            {"width", "float", "0", "Trigger width in logical pixels. Zero fills the row."},
            {"alignSelected", "bool", "true", "Align the selected row with the trigger when space permits."},
            {"clearable", "bool", "false",
             "Include the placeholder as a choice that resets the index to -1."},
            {"popupWidth", "float", "0", "List width in logical pixels. Zero matches the trigger."},
            {"disabled", "bool", "false", "Dim the trigger and prevent interaction."},
            {"invalid", "bool", "false", "Apply the error border without changing the selection."},
            {"groupSeparators", "bool", "false", "Draw a rule between consecutive groups."},
            {"maxPopupHeight", "float", "320", "Height limit in logical pixels. Zero uses the viewport."},
            {"fitContent", "bool", "false", "Size the trigger to the current value when no width is given."},
            {"fitPopup", "bool", "false", "Size the popup to its longest option when popupWidth is zero."},
            {"trigger", "Renderer", "{}", "Paint the trigger using the selected label or placeholder."},
            {"item", "Renderer", "{}", "Paint each visible option using its final bounds and state."},
            {"footer", "Content", "{}", "Submit extra controls below the list."},
            {"footerHeight", "float", "36", "Reserve logical pixels for the footer."},
            {"popupStyle", "Style", "{}", "Style the popup independently of its trigger."},
            {"style", "Style", "{}",
             "Override inherited properties for this instance, including supported interaction states."},
        };
    } // namespace

    void DrawSelectPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Select",
            "Choose one option from a list opened by a button.",
            examples,
            "namespace ImGida {\n"
            "    bool Select(std::string_view id, Options choices, int& selected, "
            "const char* placeholder = \"Select an option\", float width = 0, "
            "const SelectOptions& options = {});\n"
            "    float SelectTriggerWidth(Options choices, int selected, const char* placeholder = \"Select "
            "an option\", const SelectOptions& options = {});\n"
            "    bool SelectField(std::string_view id, std::string_view title, Options choices, int& "
            "selected, const SelectFieldOptions& options = {});\n"
            "}",
            "SelectField places a content-sized Select beside a label. Both return true when the index "
            "changes. Press Space, Enter or Down to open. "
            "Use the arrow keys or type a prefix, then press Enter to choose or Escape to cancel.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
