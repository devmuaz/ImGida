#include <ImGida/Checkbox.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Separator.hpp>
#include <ImGida/Theme.hpp>

void FieldCheckbox(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static bool disks = false, external = false, media = false, servers = false;
    static bool sync = true;
    FieldGroup(
        "desktop",
        [&] {
            Field(
                "items", "Show these items on the desktop",
                [&] {
                    auto rows = theme;
                    rows.mediumFont = nullptr;
                    ThemeScope scope(rows, scale);
                    FieldGroup(
                        "devices",
                        [] {
                            (void)Checkbox("disks", "Hard disks", disks);
                            (void)Checkbox("external", "External disks", external);
                            (void)Checkbox("media", "CDs, DVDs, and iPods", media);
                            (void)Checkbox("servers", "Connected servers", servers);
                        },
                        0
                    );
                },
                {.description = "Select the items you want to show on the desktop.", .descriptionAbove = true}
            );

            Separator();
            ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, -4 * scale);
            (void)Checkbox("sync", "Sync Desktop & Documents folders", sync);
            ImGui::PopStyleVar();
            const float indent = (theme.metrics.checkboxSize + theme.metrics.checkboxGap) * scale;
            ImGui::Indent(indent);
            FieldDescription(
                "Your Desktop & Documents folders are being synced with iCloud Drive. "
                "You can access them from other devices."
            );
            ImGui::Unindent(indent);
        },
        16
    );
}
