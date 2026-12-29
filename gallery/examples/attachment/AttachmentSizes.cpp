#include <ImGida/Attachment.hpp>
#include <Lucide/ImGui/FileText.hpp>
#include <ImGida/Theme.hpp>

void AttachmentSizes(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 12 * scale);
    (void)Attachment(
        "default", "Default attachment", "PDF · 2.4 MB", {.icon = Lucide::ImGui::FileText, .trigger = false}
    );
    (void)Attachment(
        "small", "Small attachment", "PDF · 2.4 MB",
        {.size = Size::Compact, .icon = Lucide::ImGui::FileText, .trigger = false}
    );
    (void)Attachment(
        "xs", "Extra small attachment", "",
        {.size = Size::ExtraSmall, .icon = Lucide::ImGui::FileText, .trigger = false}
    );
    ImGui::PopStyleVar();
}
