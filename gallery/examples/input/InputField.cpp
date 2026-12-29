#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

void InputField() {
    static std::string username;
    ImGida::Field(
        "user", "Username",
        [] { (void)ImGida::Input("name", username, {.placeholder = "Enter your username"}); },
        {.description = "Choose a unique username for your account."}
    );
}
