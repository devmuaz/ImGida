#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::AlertDialogOverview},
            {"Basic", "A confirmation with a title, description, and Cancel and Continue buttons.",
             Samples::AlertDialogBasic},
            {"Small", "Use AlertDialogSize::Small for a compact, centered confirmation.",
             Samples::AlertDialogSmall},
            {"Media", "Add an icon or image beside the title and description.", Samples::AlertDialogMedia},
            {"Small with Media", "In a small dialog, the media appears above the title.",
             Samples::AlertDialogSmallWithMedia},
            {"Destructive", "Set destructive to tint the icon and confirmation button.",
             Samples::AlertDialogDestructive},
        };
        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable identity for this alert dialog."},
            {"title", "std::string_view", "Required", "The decision to make."},
            {"description", "std::string_view", "Required", "Wrapping explanation of the consequences."},
            {"open", "bool&", "Required", "Set to true to open. A decision or Escape clears it."},
            {"size", "AlertDialogSize", "Default",
             "Default is 384 px wide. Small is 320 px with equal buttons."},
            {"confirm", "const char*", "Continue", "Label for the confirmation button."},
            {"cancel", "const char*", "Cancel", "Label for the initially focused button."},
            {"destructive", "bool", "false", "Apply destructive colors to the icon and confirm action."},
            {"icon", "Icon", "nullptr", "A 24 px glyph in a 40 px tile."},
            {"image", "ImTextureRef", "{}", "Optional square image in place of the icon."},
            {"link", "std::string_view", "Empty", "A phrase to underline across lines in the description."},
            {"onLink", "Content", "{}", "Called when the link is activated. The dialog stays open."},
            {"closeOnConfirm", "bool", "true",
             "Set false to keep the prompt open while the host processes confirmation."},
            {"busy", "bool", "false",
             "Block actions and Escape while the confirmation button shows progress."},
            {"busyLabel", "const char*", "nullptr", "Optional confirmation label while busy."},
            {"feedback", "Content", "{}", "Show a status or error message above the actions."},
        };
    } // namespace

    void DrawAlertDialogPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Alert Dialog",
            "Ask for a decision before continuing with an important action.",
            examples,
            "DialogResult AlertDialog(std::string_view id, std::string_view title, "
            "std::string_view description, bool& open, "
            "const char* confirm = \"Continue\", const char* cancel = \"Cancel\");\n"
            "DialogResult AlertDialog(std::string_view id, std::string_view title, "
            "std::string_view description, bool& open, "
            "const AlertDialogOptions& options);",
            "Returns Confirm or Cancel once when dismissed, otherwise None. Escape cancels. "
            "Clicking outside leaves the dialog open. The examples count confirmations locally.",
            parameters,
            224};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
