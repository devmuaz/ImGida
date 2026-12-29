#include <ImGida/Checkbox.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Label.hpp>
#include <imgui.h>

void LabelCheckbox() {
    static bool updates = true;
    (void)ImGida::Checkbox("updates", "", updates);
    const float offset = (ImGui::GetItemRectSize().y - ImGui::GetFontSize()) / 2;
    ImGui::SameLine();
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + offset);
    ImGui::BeginGroup();
    if (ImGida::Label("Product updates"))
        updates = !updates;
    ImGida::FieldDescription("Email me about new features and releases.");
    ImGui::EndGroup();
}
