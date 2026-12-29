#include <ImGida/Switch.hpp>

void SwitchDescription() {
    static bool shared = false;
    (void)ImGida::SwitchField(
        "share", "Share across devices", shared,
        {.description = "Focus is shared across devices, and turns off "
                        "when you leave the app."}
    );
}
