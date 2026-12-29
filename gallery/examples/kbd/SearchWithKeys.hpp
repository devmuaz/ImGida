#include <ImGida/InputGroup.hpp>
#include <ImGida/Kbd.hpp>
#include <Lucide/ImGui/Search.hpp>

inline void SearchWithKeys(const ImGida::Theme& theme, std::string& query, float width) {
    using namespace ImGida;
    const std::string_view keys[] = {ImGui::GetIO().ConfigMacOSXBehaviors ? "⌘" : "Ctrl", "K"};
    const KbdGroupOptions group{.gap = 8};
    const bool focus = ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_K, ImGuiInputFlags_RouteGlobal);
    (void)InputGroup(
        "query", query, {.placeholder = "Search...", .width = width},
        {
            .leading = [&] { DrawIcon(Lucide::ImGui::Search, 16, theme.mutedText); },
            .trailing = [&] { KbdGroup(keys, group); },
            .trailingWidth = KbdGroupWidth(keys, group),
            .focusEditor = focus,
            .trailingInset = 6,
        }
    );
}
