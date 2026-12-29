#include <ImGida/Checkbox.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Label.hpp>
#include <ImGida/Theme.hpp>

void CheckboxGroup(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static bool disks = true, external = true, media = false, servers = false;

    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 2 * scale);
    Label("Show these items on the desktop:");
    FieldDescription("Select the items you want to show on the desktop.");
    ImGui::PopStyleVar();

    auto rows = theme;
    rows.mediumFont = nullptr; // Keep the heading heavier than the options.
    ThemeScope scope(rows, scale);
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 0);
    ImGui::Dummy({0, 8 * scale});
    (void)Checkbox("disks", "Hard disks", disks);
    (void)Checkbox("external", "External disks", external);
    (void)Checkbox("media", "CDs, DVDs, and iPods", media);
    (void)Checkbox("servers", "Connected servers", servers);
    ImGui::PopStyleVar();
}
