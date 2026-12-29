#include <ImGida/ContextMenu.hpp>
#include <Lucide/ImGui/Pencil.hpp>
#include <Lucide/ImGui/Share.hpp>
#include <Lucide/ImGui/Trash2.hpp>

bool ContextMenuDestructive() {
    using namespace ImGida;
    bool activated = false;
    ContextMenuArea(
        "project", "Right click here",
        [&] {
            activated |= MenuItem("Edit", nullptr, true, nullptr, {.icon = Lucide::ImGui::Pencil});
            activated |= MenuItem("Share", nullptr, true, nullptr, {.icon = Lucide::ImGui::Share});
            MenuSeparator();
            activated |= MenuItem(
                "Delete", nullptr, true, nullptr,
                {.icon = Lucide::ImGui::Trash2, .variant = MenuVariant::Destructive}
            );
        },
        {320, 180}, 144
    );
    return activated;
}
