#include <ImGida/Button.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

bool InputFieldGroup() {
    using namespace ImGida;
    static std::string name, email;
    bool submit = false;
    FieldSet("updates", "", [&] {
        Field("name", "Name", [] { (void)Input("value", name, {.placeholder = "Jordan Lee"}); });
        Field(
            "email", "Email", [] { (void)Input("value", email, {.placeholder = "name@example.com"}); },
            {.description = "We'll send updates to this address."}
        );
        if (Button("reset", "Reset", {.variant = ButtonVariant::Outline})) {
            name.clear();
            email.clear();
        }
        ImGui::SameLine();
        submit = Button("submit", "Submit");
    });
    return submit;
}
