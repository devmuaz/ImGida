#include <ImGida/Field.hpp>
#include <ImGida/InputOTP.hpp>

void InputOTPPattern() {
    using namespace ImGida;
    static std::string code;
    Field("digits", "Digits Only", [] { (void)InputOTP("code", code, {.pattern = OTPPattern::Digits}); });
}
