#include <ImGida/InputGroup.hpp>
#include "AddonText.hpp"
#include <cstdlib>
#include "CharacterCount.hpp"

void InputGroupText(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string amount, domain, username, message;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 24 * scale);
    (void)InputGroup(
        "amount", amount, {.placeholder = "0.00"},
        {
            .leading = [&] { AddonText(theme, "$"); },
            .trailing = [&] { AddonText(theme, "USD"); },
            .trailingWidth = AddonTextWidth(theme, scale, "USD"),
        }
    );
    (void)InputGroup(
        "site", domain, {.placeholder = "example.com"},
        {
            .leading = [&] { AddonText(theme, "https://"); },
            .trailing = [&] { AddonText(theme, ".com"); },
            .trailingWidth = AddonTextWidth(theme, scale, ".com"),
        }
    );
    (void)InputGroup(
        "user", username, {.placeholder = "Enter your username"},
        {
            .trailing = [&] { AddonText(theme, "@company.com"); },
            .trailingWidth = AddonTextWidth(theme, scale, "@company.com"),
        }
    );
    (void)InputGroup(
        "message", message, {.placeholder = "Enter your message"},
        {
            .below =
                [&] {
                    const int left = 120 - CharacterCount(message);
                    ImGui::PushFont(theme.mediumFont, 12);
                    ImGui::TextColored(
                        left < 0 ? theme.destructive : theme.mutedText, "%d characters %s", std::abs(left),
                        left < 0 ? "over" : "left"
                    );
                    ImGui::PopFont();
                },
            .multilineHeight = 60,
        }
    );
    ImGui::PopStyleVar();
}
