#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

void InputApiKey() {
    static std::string key;
    ImGida::Field(
        "api", "API Key",
        [] { (void)ImGida::Input("key", key, {.placeholder = "sk-...", .password = true}); },
        {.description = "Use a test key. This demo keeps it in memory."}
    );
}
