#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

void FieldAddress() {
    using namespace ImGida;
    static std::string street, city, postal;
    FieldSet(
        "address", "Address Information",
        [] {
            Field("street", "Street Address", [] {
                (void)Input("value", street, {.placeholder = "123 Main St"});
            });
            FieldRow(
                "location",
                {
                    {"city", "City", [] { (void)Input("value", city, {.placeholder = "New York"}); }},
                    {"postal", "Postal Code", [] { (void)Input("value", postal, {.placeholder = "90502"}); }},
                }
            );
        },
        "We need your address to deliver your order."
    );
}
