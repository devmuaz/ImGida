#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "Choose a graphics renderer.", Samples::ComboboxBasic, 216},
            {"Multiple", "Choose several renderers. Click a chip to remove it.", Samples::ComboboxMultiple,
             320},
            {"Clear Button", "Set showClear to replace the arrow with a clear button after selection.",
             Samples::ComboboxClear, 216},
            {"Groups", "Group time zones by region and separate the groups with a rule.",
             Samples::ComboboxGroups, 216},
            {"Custom Items", "Add a description below each country name.", Samples::ComboboxCustomItems, 216},
            {"Invalid", "Choose a renderer to clear the error border.", Samples::ComboboxInvalid, 216},
            {"Disabled", "Disable the combobox to prevent editing and selection.", Samples::ComboboxDisabled,
             216},
            {"Auto Highlight", "Set autoHighlight to highlight the first match as you type.",
             Samples::ComboboxAutoHighlight, 216},
            {"Popup", "Open the search field and country list from a button.", Samples::ComboboxPopup, 256},
            {"Input Group", "Add a globe icon before the time zone search field.",
             Samples::ComboboxInputGroup, 236},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID for the editor and suggestions."},
            {"choices", "Options", "Required",
             "Options with unique IDs and optional groups and descriptions."},
            {"selected", "int&", "Required", "Selected index or -1 for no selection."},
            {"selected", "std::span<std::uint8_t>", "Required",
             "For multiple selection, one zero or one per choice."},
            {"query", "std::string&", "Required", "Temporary search text. Keep it across frames."},
            {"placeholder", "const char*", "Choose an option",
             "Empty field hint. Defaults to Choose options for chips."},
            {"width", "float", "0", "Width in logical pixels. Zero fills the available row."},
            {"disabled", "bool", "false", "Prevent interaction with the entire control."},
            {"invalid", "bool", "false", "Use the error border from Input."},
            {"showClear", "bool", "false", "Let the user clear a single selection."},
            {"autoHighlight", "bool", "false", "Highlight the first enabled match when filtering."},
            {"groupSeparators", "bool", "false", "Add a divider between groups."},
            {"leadingIcon", "Icon", "nullptr", "Draw a muted icon before the inline editor."},
            {"popup", "bool", "false", "Use a button with search inside the popup for a single selection."},
            {"popupWidth", "float", "0", "Popup width in logical pixels. Zero matches the trigger."},
            {"maxListHeight", "float", "244", "Maximum height of the scrolling rows in logical pixels."},
            {"trigger", "Renderer", "{}", "Paint the button in single-selection popup mode."},
            {"item", "Renderer", "{}", "Paint each visible option using its final bounds and state."},
            {"style", "Style", "{}",
             "Override inherited properties for this instance, including supported interaction states."},
        };
    } // namespace

    void DrawComboboxPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Combobox",
            "Autocomplete input with a list of suggestions.",
            examples,
            "namespace ImGida {\n"
            "    bool Combobox(std::string_view id, Options choices, int& selected, "
            "std::string& query, const char* placeholder = \"Choose an option\", "
            "float width = 0, const ComboboxOptions& options = {});\n"
            "    bool Combobox(std::string_view id, Options choices, std::span<std::uint8_t> selected, "
            "std::string& query, const char* placeholder = \"Choose options\", "
            "float width = 0, const ComboboxOptions& options = {});\n"
            "}",
            "Returns true when the selection changes. Type to filter, use the arrow keys to navigate, "
            "then press Enter to choose or Escape to dismiss.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
