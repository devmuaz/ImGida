#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "", Samples::InputOTPBasic},
            {"Pattern",
             "Use a character predicate to filter typing and paste. This field accepts digits only.",
             Samples::InputOTPPattern, 192},
            {"Separator", "Set groupSize to 2 to separate each pair of digits.", Samples::InputOTPSeparator},
            {"Disabled", "Disable the entire code editor with one option.", Samples::InputOTPDisabled},
            {"Controlled", "Read the same string you pass to InputOTP to show the current value.",
             Samples::InputOTPControlled, 208},
            {"Invalid", "Set invalid to highlight each group. Edit the code to clear the error.",
             Samples::InputOTPInvalid, 224},
            {"Four Digits", "Set length to 4 for a short numeric code.", Samples::InputOTPFourDigits},
            {"Alphanumeric", "Use OTPPattern::Alphanumeric to accept letters and digits.",
             Samples::InputOTPAlphanumeric},
            {"Form", "Try 123456. The sample checks the code locally and sends no email.",
             Samples::InputOTPForm, 336, 480},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID for the whole editor, including all groups."},
            {"value", "std::string&", "Required",
             "Caller-owned code of up to length matching ASCII characters."},
            {"length", "int", "6", "Number of slots, from 1 to 32."},
            {"groupSize", "int", "0", "Slots per group. Zero displays one continuous row."},
            {"pattern", "bool (*)(char)", "Digits",
             "OTPPattern::Digits, OTPPattern::Alphanumeric or a custom ASCII filter."},
            {"disabled", "bool", "false", "Dim the code and skip interaction."},
            {"invalid", "bool", "false", "Mark every group as invalid."},
            {"slotSize", "ImVec2", "{32, 32}", "Preferred width and minimum height in logical pixels."},
            {"separatorWidth", "float", "16", "Width reserved for each separator, including its dash."},
        };
    } // namespace

    void DrawInputOTPPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Input OTP",
            "Enter or paste a one-time code into a single segmented field.",
            examples,
            "namespace ImGida {\n"
            "    bool InputOTP(std::string_view id, std::string& value, "
            "const InputOTPOptions& options);\n"
            "    bool InputOTP(std::string_view id, std::string& value, "
            "int digits = 6, int split = 0, bool disabled = false);\n"
            "}",
            "Returns true on an edit. The numeric shorthand inserts one separator at split. "
            "Use groupSize for repeated separators. Tab visits the whole code once.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
