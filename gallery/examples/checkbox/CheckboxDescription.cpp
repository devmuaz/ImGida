#include <ImGida/Checkbox.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Theme.hpp>

void CheckboxDescription(const ImGida::Theme& theme, float scale) {
    static bool accepted = true;
    const auto& metrics = theme.metrics;
    const float indent = (metrics.checkboxSize + metrics.checkboxGap) * scale;

    // Use part of the checkbox's hit padding for the gap above the helper text.
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, -4 * scale);
    (void)ImGida::Checkbox("terms", "Accept terms and conditions", accepted);
    ImGui::PopStyleVar();
    ImGui::Indent(indent);
    ImGida::FieldDescription("By clicking this checkbox, you agree to the terms and conditions.", 256);
    ImGui::Unindent(indent);
}
