#include <ImGida/InputOTP.hpp>

void InputOTPSeparator() {
    static std::string code;
    (void)ImGida::InputOTP("code", code, {.groupSize = 2});
}
