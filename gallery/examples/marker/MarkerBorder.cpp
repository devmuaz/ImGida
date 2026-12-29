#include <Lucide/ImGui/FileText.hpp>
#include <Lucide/ImGui/GitBranch.hpp>
#include <Lucide/ImGui/Search.hpp>
#include <ImGida/Marker.hpp>
#include <ImGida/Theme.hpp>

void MarkerBorder(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 12 * scale);
    Marker(
        "Switched to release-candidate", {.variant = MarkerVariant::Border, .icon = Lucide::ImGui::GitBranch}
    );
    Marker("Reviewed 8 related files", {.variant = MarkerVariant::Border, .icon = Lucide::ImGui::Search});
    Marker(
        "Opened implementation notes", {.variant = MarkerVariant::Border, .icon = Lucide::ImGui::FileText}
    );
    ImGui::PopStyleVar();
}
