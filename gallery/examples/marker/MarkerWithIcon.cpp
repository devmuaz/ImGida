#include <Lucide/ImGui/BookOpenCheck.hpp>
#include <Lucide/ImGui/GitBranch.hpp>
#include <Lucide/ImGui/Search.hpp>
#include <ImGida/Marker.hpp>
#include <ImGida/Theme.hpp>

void MarkerWithIcon(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 48 * scale);
    Marker("Switched to a new branch", {.icon = Lucide::ImGui::GitBranch});
    Marker("Explored 4 files", {.variant = MarkerVariant::Separator, .icon = Lucide::ImGui::Search});
    Marker("Syncing completed", {.icon = Lucide::ImGui::BookOpenCheck, .orientation = Orientation::Vertical});
    ImGui::PopStyleVar();
}
