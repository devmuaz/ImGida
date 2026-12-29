#include <Lucide/ImGui/AppWindow.hpp>
#include <Lucide/ImGui/Code.hpp>
#include <ImGida/Tabs.hpp>

void TabsIcons() {
    using namespace ImGida;
    constexpr Option tabs[] = {
        {.id = "preview", .label = "Preview", .icon = Lucide::ImGui::AppWindow},
        {.id = "code", .label = "Code", .icon = Lucide::ImGui::Code},
    };
    static int selected = 0;
    (void)Tabs("editor", tabs, selected);
}
