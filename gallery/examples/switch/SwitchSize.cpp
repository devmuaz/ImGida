#include <ImGida/Switch.hpp>
#include <ImGida/Theme.hpp>

void SwitchSize(const ImGida::Theme&, float scale) {
    static bool small = false, standard = false;

    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 12 * scale);
    (void)ImGida::Switch("small", "Small", small, {.size = ImGida::Size::ExtraSmall});
    (void)ImGida::Switch("default", "Default", standard);
    ImGui::PopStyleVar();
}
