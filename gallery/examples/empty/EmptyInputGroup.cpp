#include <ImGida/Empty.hpp>
#include <ImGida/InputGroup.hpp>
#include <ImGida/Kbd.hpp>
#include <Lucide/ImGui/Search.hpp>
#include <ImGida/Theme.hpp>

bool EmptyInputGroup(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static char query[256]{};
    bool activated = false;
    Empty(
        "missing", "404 - Not Found",
        "The page you're looking for doesn't exist.\nTry searching for what you need below.",
        [&] {
            const bool focus =
                !ImGui::GetIO().WantTextInput && ImGui::Shortcut(ImGuiKey_Slash, ImGuiInputFlags_RouteGlobal);
            auto search = [&](ImVec2) {
                activated = ImGui::InputTextWithHint(
                    "##query", "Try searching for pages...", query, sizeof(query),
                    ImGuiInputTextFlags_EnterReturnsTrue
                );
                return ImGui::IsItemEdited();
            };
            (void)InputGroup(
                "pages", search, {.width = 288},
                {
                    .leading = [&] { DrawIcon(Lucide::ImGui::Search, 16, theme.mutedText); },
                    .trailing = [] { Kbd("/"); },
                    .trailingWidth = 20,
                    .focusEditor = focus,
                    .trailingInset = 6,
                }
            );
        },
        {}, {.footer = [&] {
            ImGui::TextColored(theme.mutedText, "Need help?");
            ImGui::SameLine(0, 4 * scale);
            ImGui::PushStyleColor(ImGuiCol_TextLink, theme.text);
            activated |= ImGui::TextLink("Contact support");
            ImGui::PopStyleColor();
        }}
    );
    return activated;
}
