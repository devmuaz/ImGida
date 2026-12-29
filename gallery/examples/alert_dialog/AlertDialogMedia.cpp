#include <ImGida/AlertDialog.hpp>
#include <ImGida/Button.hpp>
#include <Lucide/ImGui/CircleFadingPlus.hpp>

bool AlertDialogMedia() {
    using namespace ImGida;
    static bool open = false;
    if (Button("show", "Share Project", {.variant = ButtonVariant::Outline}))
        open = true;
    return AlertDialog(
               "confirm", "Share this project?",
               "Anyone with the link will be able to view and edit this project.", open,
               {.confirm = "Share", .icon = Lucide::ImGui::CircleFadingPlus}
           ) == DialogResult::Confirm;
}
