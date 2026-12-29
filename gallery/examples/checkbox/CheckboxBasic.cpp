#include <ImGida/Checkbox.hpp>

void CheckboxBasic() {
    static bool accepted = false;
    (void)ImGida::Checkbox("terms", "Accept terms and conditions", accepted);
}
