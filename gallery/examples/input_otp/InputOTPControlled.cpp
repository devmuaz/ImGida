#include <ImGida/InputOTP.hpp>

void InputOTPControlled() {
    static std::string code;
    (void)ImGida::InputOTP("code", code);
    if (code.empty())
        ImGui::TextUnformatted("Enter your one-time password.");
    else
        ImGui::Text("You entered %s.", code.c_str());
}
