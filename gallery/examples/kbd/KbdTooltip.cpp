#include <ImGida/ButtonGroup.hpp>
#include <ImGida/Tooltip.hpp>

bool KbdTooltip() {
    using namespace ImGida;
    constexpr std::string_view save[] = {"S"};
    constexpr std::string_view print[] = {"Ctrl", "P"};
    bool activated = false;
    ButtonGroup(
        "actions", {
                       [&] {
                           activated |= Button("save", "Save", {.variant = ButtonVariant::Outline});
                           Tooltip("Save Changes", {.sideOffset = 0, .padding = {9, 6}, .keys = save});
                       },
                       [&] {
                           activated |= Button("print", "Print", {.variant = ButtonVariant::Outline});
                           Tooltip("Print Document", {.sideOffset = 0, .padding = {9, 6}, .keys = print});
                       },
                   }
    );
    return activated;
}
