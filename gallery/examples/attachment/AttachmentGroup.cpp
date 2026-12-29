#include <ImGida/Attachment.hpp>
#include <Lucide/ImGui/FileText.hpp>
#include <ImGida/Theme.hpp>
#include <array>
#include <vector>

void AttachmentGroup(const ImGida::Theme&, float, const std::array<ImTextureRef, 3>& photos) {
    using namespace ImGida;
    static std::array<bool, 4> hidden{};
    const AttachmentEntry files[] = {
        {"brief",
         "briefing-notes.pdf",
         "PDF · 1.4 MB",
         {.removable = true, .width = 256, .icon = Lucide::ImGui::FileText, .trigger = false}},
        {"workspace",
         "workspace.png",
         "PNG · 820 KB",
         {.image = photos[0], .removable = true, .width = 256, .trigger = false}},
        {"code", "MessageRenderer.cpp", "C++ · 12 KB", {.removable = true, .width = 256, .trigger = false}},
        {"desk",
         "desk-reference.jpg",
         "JPG · 1.1 MB",
         {.image = photos[1], .removable = true, .width = 256, .trigger = false}},
    };
    std::vector<AttachmentEntry> visible;
    for (std::size_t i = 0; i < hidden.size(); ++i)
        if (!hidden[i])
            visible.push_back(files[i]);
    const auto event = ImGida::AttachmentGroup("files", visible);
    if (event.action == AttachmentAction::Remove)
        for (std::size_t i = 0; i < hidden.size(); ++i)
            if (files[i].id == visible[event.index].id)
                hidden[i] = true;
    if (visible.size() < hidden.size() &&
        Button("reset", "Restore files", {.variant = ButtonVariant::Outline}))
        hidden = {};
}
