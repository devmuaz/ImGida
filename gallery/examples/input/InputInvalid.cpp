#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

void InputInvalid() {
    static std::string value;
    const bool invalid = value.empty();
    ImGida::Field(
        "validation", "Invalid Input",
        [&] { (void)ImGida::Input("value", value, {.placeholder = "Error", .invalid = invalid}); },
        {
            .description = invalid ? "This field contains validation errors." : "This field is valid.",
            .invalid = invalid,
        }
    );
}
