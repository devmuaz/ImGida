#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

void InputDisabled() {
    static std::string email;
    ImGida::Field(
        "email", "Email",
        [] { (void)ImGida::Input("value", email, {.placeholder = "Email", .disabled = true}); },
        {.description = "This field is currently disabled.", .disabled = true}
    );
}
