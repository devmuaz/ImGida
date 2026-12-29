#include <ImGida/ContextMenu.hpp>
#include <Lucide/ImGui/ClipboardPaste.hpp>
#include <Lucide/ImGui/Copy.hpp>
#include <Lucide/ImGui/Scissors.hpp>
#include <Lucide/ImGui/Trash2.hpp>

bool ContextMenuIcons() {
    using namespace ImGida;
    bool activated = false;
    ContextMenuArea(
        "clipboard", "Right click here",
        [&] {
            activated |= MenuItem("Copy", nullptr, true, nullptr, {.icon = Lucide::ImGui::Copy});
            activated |= MenuItem("Cut", nullptr, true, nullptr, {.icon = Lucide::ImGui::Scissors});
            activated |= MenuItem("Paste", nullptr, true, nullptr, {.icon = Lucide::ImGui::ClipboardPaste});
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
