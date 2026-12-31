#include <ImGida/Disclosure.hpp>
#include <ImGida/Forms.hpp>

bool DisclosureCollapsible() {
    using namespace ImGida;
    static bool open = true;
    static int minutes = 15;
    return Collapsible("autosave", "Auto-save", open, [&] {
        FormRow(
            "interval", "Minutes between saves",
            [&] { (void)NumberInput("minutes", minutes, {.min = 1, .max = 60}); }, {.controlWidth = 136}
        );
    });
}
