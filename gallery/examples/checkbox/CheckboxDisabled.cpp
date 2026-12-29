#include <ImGida/Checkbox.hpp>

void CheckboxDisabled() {
    static bool enabled = false;
    (void)ImGida::Checkbox("notifications", "Enable notifications", enabled, {.disabled = true});
}
