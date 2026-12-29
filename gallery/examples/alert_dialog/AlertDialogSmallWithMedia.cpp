#include <ImGida/AlertDialog.hpp>
#include <ImGida/Button.hpp>
#include <Lucide/ImGui/Bluetooth.hpp>

bool AlertDialogSmallWithMedia() {
    using namespace ImGida;
    static bool open = false;
    if (Button("show", "Show Dialog", {.variant = ButtonVariant::Outline}))
        open = true;
    return AlertDialog(
               "confirm", "Allow accessory to connect?",
               "Do you want to allow the USB accessory to connect to this device?", open,
               {.size = AlertDialogSize::Small,
                .confirm = "Allow",
                .cancel = "Don't allow",
                .icon = Lucide::ImGui::Bluetooth}
           ) == DialogResult::Confirm;
}
