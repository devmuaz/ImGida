#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

void InputGrid() {
    using namespace ImGida;
    static std::string first, last;
    FieldRow(
        "names",
        {
            {"first", "First Name", [] { (void)Input("name", first, {.placeholder = "Jordan"}); }},
            {"last", "Last Name", [] { (void)Input("name", last, {.placeholder = "Lee"}); }},
        },
        20
    );
}
