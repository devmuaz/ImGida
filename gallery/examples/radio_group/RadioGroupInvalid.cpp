#include <ImGida/Field.hpp>
#include <ImGida/RadioGroup.hpp>

void RadioGroupInvalid() {
    using namespace ImGida;
    static int selected = 0;
    static bool invalid = true;
    FieldSet(
        "notifications", "Notification Preferences",
        [] {
            constexpr Option choices[] = {
                {"email", "Email only"},
                {"sms", "SMS only"},
                {"both", "Both Email & SMS"},
            };
            if (RadioGroup("channel", choices, selected, Orientation::Vertical, {.invalid = invalid}))
                invalid = false;
        },
        "Choose how you want to receive notifications."
    );
}
