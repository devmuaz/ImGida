#include <ImGida/Switch.hpp>

void SwitchDisabled() {
    static bool enabled = false;
    (void)ImGida::Switch("disabled", "Disabled", enabled, {.disabled = true});
}
