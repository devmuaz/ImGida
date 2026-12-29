#include <ImGida/Input.hpp>

void InputBasic() {
    static std::string text;
    (void)ImGida::Input("text", text, {.placeholder = "Enter text"});
}
