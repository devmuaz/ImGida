#include <ImGida/InputOTP.hpp>

void InputOTPAlphanumeric() {
    using namespace ImGida;
    static std::string code;
    (void)InputOTP("code", code, {.groupSize = 3, .pattern = OTPPattern::Alphanumeric});
}
