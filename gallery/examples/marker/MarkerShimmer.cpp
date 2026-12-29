#include <ImGida/Marker.hpp>
#include <ImGida/Theme.hpp>

void MarkerShimmer(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 32 * scale);
    Marker("Thinking...", {.shimmer = true});
    Marker("Reading 4 files", {.variant = MarkerVariant::Separator, .shimmer = true});
    ImGui::PopStyleVar();
}
