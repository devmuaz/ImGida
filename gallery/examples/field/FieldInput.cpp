#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

void FieldInput() {
    using namespace ImGida;
    static std::string username, password;
    FieldGroup("account", [] {
        Field(
            "username", "Username", [] { (void)Input("value", username, {.placeholder = "Morgan Lee"}); },
            {.description = "Choose a unique username for your account."}
        );

        Field(
            "password", "Password",
            [] { (void)Input("value", password, {.placeholder = "••••••••", .password = true}); },
            {.description = "Must be at least 8 characters long.", .descriptionAbove = true}
        );
    });
}
