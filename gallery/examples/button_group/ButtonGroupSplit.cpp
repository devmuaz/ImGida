#include <ImGida/ButtonGroup.hpp>
#include <Lucide/ImGui/Plus.hpp>

bool ButtonGroupSplit() {
    using namespace ImGida;
    constexpr Option actions[] = {
        {"main", "Button"},
        {.id = "add", .label = "", .icon = Lucide::ImGui::Plus},
    };
    return ButtonGroup(
               "split", actions,
               {
                   .variant = ButtonVariant::Secondary,
                   .separator = true,
               }
           ) >= 0;
}
