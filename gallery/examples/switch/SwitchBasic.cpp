#include <ImGida/Switch.hpp>

void SwitchBasic() {
    static bool airplaneMode = false;
    (void)ImGida::Switch("airplane", "Airplane Mode", airplaneMode);
}
