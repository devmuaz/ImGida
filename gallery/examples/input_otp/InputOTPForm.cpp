#include <ImGida/Button.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/InputOTP.hpp>
#include <ImGida/Label.hpp>
#include <Lucide/ImGui/RefreshCw.hpp>
#include <ImGida/Theme.hpp>

void InputOTPForm(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string code;
    static bool invalid = false;
    static const char* notice = "";

    const float pad = 16 * scale;
    const float radius = 14 * scale;
    const auto start = ImGui::GetCursorScreenPos();
    const float width = ImGui::GetContentRegionAvail().x;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {pad, pad});
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 8 * scale);
    ImGui::PushStyleColor(ImGuiCol_TextLink, theme.mutedText);
    ImGui::BeginChild(
        "login", {width, 0},
        ImGuiChildFlags_AlwaysUseWindowPadding | ImGuiChildFlags_AutoResizeY |
            ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_NavFlattened,
        ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar
    );

    ImGui::PushFont(theme.mediumFont, 16);
    ImGui::TextUnformatted("Verify your login");
    ImGui::PopFont();
    FieldDescription("Enter the verification code we sent to your email address: m@example.com.");
    ImGui::Dummy({0, 3 * scale});

    const float available = ImGui::GetContentRegionAvail().x / scale;
    const float right = ImGui::GetCursorPosX() + available * scale;
    ImGui::BeginGroup();
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 5 * scale);
    const bool focus = Label("Verification code");
    ImGui::EndGroup();
    if (available >= 246)
        ImGui::SameLine(right - 109 * scale);
    const bool resend = Button(
        "resend", "Resend Code",
        {
            .size = Size::ExtraSmall,
            .variant = ButtonVariant::Outline,
            .width = 109,
            .icon = Lucide::ImGui::RefreshCw,
        }
    );
    if (resend) {
        code.clear();
        invalid = false;
        notice = "Demo code 123456. No email was sent.";
    }

    if (focus || resend)
        ImGui::SetKeyboardFocusHere();
    if (InputOTP(
            "code", code, {.groupSize = 3, .invalid = invalid, .slotSize = {44, 48}, .separatorWidth = 40}
        )) {
        invalid = false;
        notice = "";
    }
    const bool enter = ImGui::IsItemDeactivated() &&
                       (ImGui::IsKeyPressed(ImGuiKey_Enter) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter));
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 3 * scale);
    const char* recovery =
        available >= 296 ? "I no longer have access to this email address." : "I can't access my email.";
    if (ImGui::TextLink(recovery))
        notice = "Demo recovery would offer another sign-in method.";

    ImGui::Dummy({0, 4 * scale});
    const float divider = ImGui::GetCursorScreenPos().y;
    ImGui::Dummy({0, 9 * scale});
    if (Button("verify", "Verify", {.width = available}) || enter) {
        invalid = code != "123456";
        notice = invalid ? "Try the six-digit demo code 123456." : "Demo code verified.";
    }
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 3 * scale);
    ImGui::TextColored(theme.mutedText, "Having trouble signing in?");
    if (available >= 284)
        ImGui::SameLine(0, 4 * scale);
    if (ImGui::TextLink("Contact support"))
        notice = "Demo only. No support request was sent.";
    if (*notice)
        FieldDescription(notice);
    ImGui::Dummy({});
    ImGui::EndChild();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(2);

    // Paint the card behind the transparent child so it follows wrapped content.
    const auto end = ImGui::GetItemRectMax();
    auto& draw = *ImGui::GetWindowDrawList();
    auto footer = theme.neutral.resting.background;
    footer.w = .45f;
    draw.AddRectFilled(start, end, ImGui::GetColorU32(theme.surface), radius);
    draw.AddRectFilled(
        {start.x, divider}, end, ImGui::GetColorU32(footer), radius, ImDrawFlags_RoundCornersBottom
    );
    const auto border = ImGui::GetColorU32(theme.border);
    draw.AddLine({start.x, divider}, {end.x, divider}, border, scale);
    draw.AddRect(start, end, border, radius, 0, scale);
}
