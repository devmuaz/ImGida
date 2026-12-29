#include <ImGida/Checkbox.hpp>

void CheckboxInvalid() {
    static bool accepted = false;
    (void)ImGida::Checkbox("terms", "Accept terms and conditions", accepted, {.invalid = !accepted});
}
