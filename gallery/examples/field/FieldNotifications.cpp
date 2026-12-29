#include <ImGida/Checkbox.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Separator.hpp>
#include <ImGida/Theme.hpp>

void FieldNotifications(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static bool responses = true, push = false, email = true;
    auto rows = theme;
    rows.mediumFont = nullptr;
    FieldGroup(
        "notifications",
        [&] {
            Field(
                "responses", "Responses",
                [&] {
                    ThemeScope scope(rows, scale);
                    (void)Checkbox("push", "Push notifications", responses, {.disabled = true});
                },
                {.description = "Get notified when ChatGPT responds to requests that take time, "
                                "like research or image generation.",
                 .descriptionAbove = true}
            );
            Separator();
            Field("tasks", "Tasks", [&] {
                ThemeScope scope(rows, scale);
                ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 4 * scale);
                FieldDescription("Get notified when tasks you've created have");
                ImGui::TextColored(theme.mutedText, "updates.");
                ImGui::SameLine(0, 4 * scale);
                ImGui::PushStyleColor(ImGuiCol_TextLink, theme.mutedText);
                if (ImGui::TextLink("Manage tasks"))
                    ImGui::SetKeyboardFocusHere();
                ImGui::PopStyleColor();
                ImGui::PopStyleVar();
                FieldGroup(
                    "channels",
                    [] {
                        (void)Checkbox("push", "Push notifications", push);
                        (void)Checkbox("email", "Email notifications", email);
                    },
                    0
                );
            });
        },
        16
    );
}
