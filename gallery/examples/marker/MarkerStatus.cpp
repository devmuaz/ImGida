#include <ImGida/Marker.hpp>
#include <ImGida/Spinner.hpp>
#include <ImGida/Theme.hpp>

void MarkerStatus(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 32 * scale);
    Marker("Compacting conversation", {.icon = SpinnerIcon});
    Marker("Running tests", {.variant = MarkerVariant::Separator, .icon = SpinnerIcon});
    ImGui::PopStyleVar();
}
