#include <Lucide/ImGui/GitBranch.hpp>
#include <Lucide/ImGui/Search.hpp>
#include <ImGida/Marker.hpp>
#include <ImGida/Spinner.hpp>
#include <ImGida/Theme.hpp>

void MarkerOverview(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 32 * scale);
    Marker("Switched to a new branch", {.icon = Lucide::ImGui::GitBranch});
    Marker("Thinking...", {.icon = SpinnerIcon, .shimmer = true});
    Marker("Conversation compacted", MarkerVariant::Separator);
    Marker("Explored 4 files", {.icon = Lucide::ImGui::Search});
    ImGui::PopStyleVar();
}
