#include <ImGida/Marker.hpp>
#include <ImGida/Theme.hpp>

void MarkerSeparator(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 32 * scale);
    Marker("Today", MarkerVariant::Separator);
    Marker("Worked for 42s", MarkerVariant::Separator);
    Marker("Conversation compacted", MarkerVariant::Separator);
    ImGui::PopStyleVar();
}
