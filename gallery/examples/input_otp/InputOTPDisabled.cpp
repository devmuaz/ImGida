#include <ImGida/InputOTP.hpp>

void InputOTPDisabled() {
    static std::string code = "123456";
    (void)ImGida::InputOTP("code", code, {.groupSize = 3, .disabled = true});
}
