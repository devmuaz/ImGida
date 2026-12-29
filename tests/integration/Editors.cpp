#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Input.hpp>
#include <ImGida/InputOTP.hpp>

#include <string>

namespace ImGida::Tests {
    void Editors() {
        Host host;
        std::string value, otp;
        int edits = 0;
        const Content body = [&] {
            if (Input("text", value))
                ++edits;
            (void)InputOTP("otp", otp, 6, 3);
        };
        host.Frame(body);
        host.Frame(body);
        host.Click({40, 20}, body);
        std::string longText(180, 'x');
        host.io.AddInputCharactersUTF8(longText.c_str());
        host.Frame(body);
        Check(value == longText && edits == 1, "UTF-8 editor grows caller string");
        host.Click({30, 60}, body);
        host.io.AddInputCharactersUTF8("1x23-456789");
        host.Frame(body);
        Check(otp == "123456", "OTP rejects nondigits and caps length");
        host.Key(ImGuiKey_Backspace, body);
        Check(otp == "12345", "OTP edits the active cell");
    }
} // namespace ImGida::Tests
