#include <ImGida/Marker.hpp>
#include <ImGida/Theme.hpp>

void MarkerVariants(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 32 * scale);
    Marker("A default marker for inline notes.");
    Marker("A separator marker", MarkerVariant::Separator);
    Marker("A border marker for row boundaries.", MarkerVariant::Border);
    ImGui::PopStyleVar();
}
