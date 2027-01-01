#include <Lucide/ImGui/CircleHelp.hpp>
#include <Lucide/ImGui/File.hpp>
#include <Lucide/ImGui/Folder.hpp>
#include <Lucide/ImGui/Save.hpp>
#include <Lucide/ImGui/Settings.hpp>
#include <Lucide/ImGui/Trash2.hpp>
#include <ImGida/Menubar.hpp>

bool MenubarWithIcons() {
    using namespace ImGida;
    bool activated = false;
    const MenuSection menus[] = {
        {"File",
         [&] {
             activated |= MenuItem("New File", "⌘N", true, nullptr, {.icon = Lucide::ImGui::File});
             activated |= MenuItem("Open Folder", nullptr, true, nullptr, {.icon = Lucide::ImGui::Folder});
             MenuSeparator();
             activated |= MenuItem("Save", "⌘S", true, nullptr, {.icon = Lucide::ImGui::Save});
         }},
        {"More",
         [&] {
             activated |= MenuItem("Settings", nullptr, true, nullptr, {.icon = Lucide::ImGui::Settings});
             activated |= MenuItem("Help", nullptr, true, nullptr, {.icon = Lucide::ImGui::CircleHelp});
             MenuSeparator();
             activated |= MenuItem(
                 "Delete", nullptr, true, nullptr,
                 {.icon = Lucide::ImGui::Trash2, .variant = MenuVariant::Destructive}
             );
         }},
    };
    const MenubarAction actions[] = {{.id = "save",
                                      .label = "Save",
                                      .onActivate = [&] { activated = true; },
                                      .icon = Lucide::ImGui::Save}};
    Menubar("files", menus, {.actions = actions});
    return activated;
}
