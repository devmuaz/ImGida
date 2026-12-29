#include <ImGida/Field.hpp>
#include <ImGida/Switch.hpp>

void SwitchChoiceCard() {
    static bool shared = false;
    static bool notifications = true;

    ImGida::FieldSet("focus", "", [] {
        (void)ImGida::SwitchField(
            "share", "Share across devices", shared,
            {.description = "Focus is shared across devices, and turns off "
                            "when you leave the app.",
             .card = true}
        );
        (void)ImGida::SwitchField(
            "notify", "Enable notifications", notifications,
            {.description = "Receive notifications when focus mode is enabled "
                            "or disabled.",
             .card = true}
        );
    });
}
