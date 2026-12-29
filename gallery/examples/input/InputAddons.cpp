#include <ImGida/Field.hpp>
#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/Info.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Tooltip.hpp>

void InputAddons(const ImGida::Theme& theme, float) {
    using namespace ImGida;
    static std::string domain;
    Field("website", "Website URL", [&] {
        (void)InputGroup(
            "domain", domain, {.placeholder = "example.com"},
            {
                .leading = [&] { ImGui::TextColored(theme.mutedText, "https://"); },
                .trailing =
                    [&] {
                        DrawIcon(Lucide::ImGui::Info, 16, theme.mutedText);
                        Tooltip("Enter the domain without https://");
                    },
                .trailingWidth = 16,
                .trailingInset = 8,
            }
        );
    });
}
