#include <ImGida/Button.hpp>
#include <ImGida/Select.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

bool InputForm() {
    using namespace ImGida;

    struct Contact {
        std::string name, email, phone, address;
        int country = 0;
    };

    static Contact draft;
    bool submit = false;
    FieldSet("contact", "", [&] {
        Field("name", "Name", [] { (void)Input("value", draft.name, {.placeholder = "Eli Rivera"}); });
        Field(
            "email", "Email", [] { (void)Input("value", draft.email, {.placeholder = "john@example.com"}); },
            {.description = "We'll never share your email with anyone."}
        );
        FieldRow(
            "contact-details",
            {
                {"phone", "Phone",
                 [] { (void)Input("value", draft.phone, {.placeholder = "+1 (555) 123-4567"}); }},
                {"country", "Country",
                 [] {
                     constexpr Option countries[] = {
                         {"us", "United States"},
                         {"ca", "Canada"},
                         {"uk", "United Kingdom"},
                     };
                     (void)Select("value", countries, draft.country);
                 }},
            }
        );
        Field("address", "Address", [] {
            (void)Input("value", draft.address, {.placeholder = "123 Main St"});
        });
        if (Button("cancel", "Cancel", {.variant = ButtonVariant::Outline}))
            draft = {};
        ImGui::SameLine();
        submit = Button("submit", "Submit");
    });
    return submit;
}
