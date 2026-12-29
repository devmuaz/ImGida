#include <ImGida/Switch.hpp>

void SwitchInvalid() {
    static bool accepted = false;
    (void)ImGida::SwitchField(
        "terms", "Accept terms and conditions", accepted,
        {.description = "You must accept the terms and conditions to continue.",
         .control = {.invalid = !accepted}}
    );
}
