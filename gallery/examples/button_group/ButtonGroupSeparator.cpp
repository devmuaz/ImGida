#include <ImGida/ButtonGroup.hpp>

bool ButtonGroupSeparator() {
    using namespace ImGida;
    constexpr Option actions[] = {{"copy", "Copy"}, {"paste", "Paste"}};
    return ButtonGroup(
               "clipboard", actions,
               {
                   .size = Size::Compact,
                   .variant = ButtonVariant::Secondary,
                   .separator = true,
               }
           ) >= 0;
}
