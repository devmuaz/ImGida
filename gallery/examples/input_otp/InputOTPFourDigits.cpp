#include <ImGida/InputOTP.hpp>

void InputOTPFourDigits() {
    static std::string pin;
    (void)ImGida::InputOTP("pin", pin, {.length = 4});
}
