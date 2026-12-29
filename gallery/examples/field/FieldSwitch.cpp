#include <ImGida/Switch.hpp>

void FieldSwitch() {
    static bool enabled = true;
    (void)ImGida::SwitchField("mfa", "Multi-factor authentication", enabled, {.width = 0});
}
