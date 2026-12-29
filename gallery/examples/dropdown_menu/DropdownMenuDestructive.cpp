#include <ImGida/DropdownMenu.hpp>
#include <Lucide/ImGui/Pencil.hpp>
#include <Lucide/ImGui/Share.hpp>
#include <Lucide/ImGui/Trash2.hpp>

bool DropdownMenuDestructive() {
    using namespace ImGida;
    bool activated = false;
    DropdownMenu(
        "project", "Actions",
        [&] {
            activated |= MenuItem("Edit", nullptr, true, nullptr, {.icon = Lucide::ImGui::Pencil});
            activated |= MenuItem("Share", nullptr, true, nullptr, {.icon = Lucide::ImGui::Share});
            MenuSeparator();
            activated |= MenuItem(
                "Delete", nullptr, true, nullptr,
                {.icon = Lucide::ImGui::Trash2, .variant = MenuVariant::Destructive}
            );
        },
        128
    );
    return activated;
}
