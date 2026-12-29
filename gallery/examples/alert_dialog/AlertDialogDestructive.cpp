#include <ImGida/AlertDialog.hpp>
#include <ImGida/Button.hpp>
#include <Lucide/ImGui/Trash2.hpp>

bool AlertDialogDestructive() {
    using namespace ImGida;
    static bool open = false, details = false;
    if (Button("show", "Delete Chat", {.variant = ButtonVariant::Destructive})) {
        details = false;
        open = true;
    }
    const char* message =
        details ? "To remove saved memories, open Settings and choose Manage memories. Back"
                : "This will permanently delete this chat conversation. View Settings to delete "
                  "any memories saved during this chat.";
    return AlertDialog(
               "delete", "Delete chat?", message, open,
               {
                   .size = AlertDialogSize::Small,
                   .confirm = "Delete",
                   .destructive = true,
                   .icon = Lucide::ImGui::Trash2,
                   .link = details ? "Back" : "Settings",
                   .onLink = [] { details = !details; },
               }
           ) == DialogResult::Confirm;
}
