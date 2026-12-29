#include <ImGida/InputOTP.hpp>

void InputOTPBasic() {
    static std::string code = "123456";
    (void)ImGida::InputOTP("code", code);
}
