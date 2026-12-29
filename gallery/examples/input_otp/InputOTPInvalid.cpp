#include <ImGida/InputOTP.hpp>

void InputOTPInvalid() {
    static std::string code = "000000";
    (void)ImGida::InputOTP("code", code, {.groupSize = 2, .invalid = code == "000000"});
}
