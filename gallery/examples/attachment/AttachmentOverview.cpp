#include "PhotoStrip.hpp"

#include <ImGida/Theme.hpp>

void AttachmentOverview(const ImGida::Theme&, float scale, const std::array<ImTextureRef, 3>& photos) {
    using namespace ImGida;
    static bool uploading = true, source = true;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 16 * scale);
    PhotoStrip(photos, false);
    ImGui::PopStyleVar();
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 12 * scale);
    if (uploading &&
        Attachment(
            "report", "sales-dashboard.pdf", "Uploading · 64%",
            {.state = AttachmentState::Uploading, .removable = true, .trigger = false, .shimmer = true}
        ) == AttachmentAction::Remove)
        uploading = false;
    if (source &&
        Attachment("source", "MessageRenderer.cpp", "C++ · 12 KB", {.removable = true, .trigger = false}) ==
            AttachmentAction::Remove)
        source = false;
    if ((!uploading || !source) && Button("reset", "Restore files", {.variant = ButtonVariant::Outline}))
        uploading = source = true;
    ImGui::PopStyleVar();
}
