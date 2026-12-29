#include <ImGida/Attachment.hpp>
#include <ImGida/Dialog.hpp>
#include <Lucide/ImGui/FileSearch.hpp>

void AttachmentTrigger() {
    using namespace ImGida;
    constexpr auto filename = "research-summary.pdf";
    static bool open = false, removed = false;
    static double copiedUntil = 0;
    if (removed) {
        if (Button("restore", "Restore file", {.variant = ButtonVariant::Outline}))
            removed = false;
        return;
    }
    auto action = Attachment(
        "research", filename, ImGui::GetTime() < copiedUntil ? "Copied filename" : "Open preview dialog",
        {.removable = true, .icon = Lucide::ImGui::FileSearch, .copyable = true}
    );
    if (action == AttachmentAction::Open)
        open = true;
    if (action == AttachmentAction::Copy) {
        ImGui::SetClipboardText(filename);
        copiedUntil = ImGui::GetTime() + 1.5;
    }
    if (action == AttachmentAction::Remove)
        removed = true;
    Dialog(
        "preview", filename,
        "The attachment trigger fills the card and opens the dialog, "
        "while the actions stay independently clickable above it.",
        open, {}, 448
    );
}
