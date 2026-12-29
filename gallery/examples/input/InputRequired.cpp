#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

void InputRequired() {
    static std::string value;
    static bool touched = false;
    const bool missing = touched && value.empty();
    ImGida::Field(
        "required", "Required Field",
        [&] {
            (void)ImGida::Input(
                "value", value,
                {
                    .placeholder = "This field is required",
                    .invalid = missing,
                }
            );
            touched |= ImGui::IsItemDeactivated();
        },
        {
            .description = "This field must be filled out.",
            .required = true,
            .invalid = missing,
        }
    );
}
