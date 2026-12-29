#include <ImGida/DropdownMenu.hpp>

void DropdownMenuCheckboxes() {
    using namespace ImGida;
    static bool status = true, activity = false, panel = true;
    DropdownMenu("appearance", "Open", [&] {
        MenuLabel("Appearance");
        (void)MenuItem("Status Bar", nullptr, true, &status);
        (void)MenuItem("Activity Bar", nullptr, false, &activity);
        (void)MenuItem("Panel", nullptr, true, &panel);
    });
}
