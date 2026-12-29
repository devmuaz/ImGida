#include <ImGida/AlertDialog.hpp>
#include <ImGida/Button.hpp>

bool AlertDialogOverview() {
    using namespace ImGida;
    static bool open = false;
    if (Button("show", "Show Dialog", {.variant = ButtonVariant::Outline}))
        open = true;
    return AlertDialog(
               "confirm", "Are you absolutely sure?",
               "This action cannot be undone. This will permanently delete your account from "
               "our servers.",
               open
           ) == DialogResult::Confirm;
}
