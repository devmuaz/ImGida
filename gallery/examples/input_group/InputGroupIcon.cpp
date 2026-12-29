#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/Check.hpp>
#include <Lucide/ImGui/CreditCard.hpp>
#include <Lucide/ImGui/Info.hpp>
#include <Lucide/ImGui/Mail.hpp>
#include <Lucide/ImGui/Search.hpp>
#include <Lucide/ImGui/Star.hpp>
#include <ImGida/Theme.hpp>

void InputGroupIcon(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string search, email, number, saved;
    auto icon = [&](Icon glyph) {
        DrawIcon(glyph, 16, theme.mutedText);
    };
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 24 * scale);
    (void)InputGroup(
        "search", search, {.placeholder = "Search..."},
        {
            .leading = [&] { icon(Lucide::ImGui::Search); },
        }
    );
    (void)InputGroup(
        "email", email, {.placeholder = "Enter your email"},
        {
            .leading = [&] { icon(Lucide::ImGui::Mail); },
        }
    );
    (void)InputGroup(
        "card", number, {.placeholder = "Card number"},
        {
            .leading = [&] { icon(Lucide::ImGui::CreditCard); },
            .trailing = [&] { icon(Lucide::ImGui::Check); },
            .trailingWidth = 16,
            .trailingInset = 8,
        }
    );
    (void)InputGroup(
        "saved", saved, {.placeholder = "Card number"},
        {
            .trailing =
                [&] {
                    icon(Lucide::ImGui::Star);
                    ImGui::SameLine();
                    icon(Lucide::ImGui::Info);
                },
            .trailingWidth = 40,
            .trailingInset = 8,
        }
    );
    ImGui::PopStyleVar();
}
