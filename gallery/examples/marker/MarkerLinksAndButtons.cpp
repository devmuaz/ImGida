#include <Lucide/ImGui/GitBranch.hpp>
#include <Lucide/ImGui/RotateCcw.hpp>
#include <ImGida/Marker.hpp>
#include <ImGida/Theme.hpp>

bool MarkerLinksAndButtons(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 32 * scale);
    const bool view =
        MarkerButton("view", "View the pull request", {.icon = Lucide::ImGui::GitBranch, .underline = true});
    const bool revert = MarkerButton("revert", "Revert this change", {.icon = Lucide::ImGui::RotateCcw});
    ImGui::PopStyleVar();
    return view || revert;
}
