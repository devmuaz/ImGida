#include <ImGida/Attachment.hpp>
#include <Lucide/ImGui/Check.hpp>
#include <Lucide/ImGui/Clock.hpp>
#include <Lucide/ImGui/FileText.hpp>
#include <Lucide/ImGui/FileWarning.hpp>
#include <ImGida/Theme.hpp>
#include <array>

void AttachmentStates(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    static std::array<bool, 5> removed{};
    static double retry = -1;
    using State = AttachmentState;
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 8 * scale);
    auto file = [&](int index, const char* name, const char* details, AttachmentOptions options) {
        if (removed[index])
            return;
        options.removable = true;
        options.trigger = false;
        auto action = Attachment(name, name, details, options);
        if (action == AttachmentAction::Remove)
            removed[index] = true;
        if (action == AttachmentAction::Retry)
            retry = ImGui::GetTime();
    };
    file(0, "selected-file.pdf", "Ready to upload", {.state = State::Idle, .icon = Lucide::ImGui::Clock});
    file(1, "design-system.zip", "Uploading · 64%", {.state = State::Uploading, .shimmer = true});
    file(
        2, "market-research.pdf", "Processing document",
        {.state = State::Processing, .icon = Lucide::ImGui::FileText, .shimmer = true}
    );
    if (retry < 0)
        file(
            3, "financial-model.xlsx", "Upload failed. Try again.",
            {.state = State::Error, .icon = Lucide::ImGui::FileWarning, .retryable = true}
        );
    else if (ImGui::GetTime() - retry < 1.5)
        file(3, "financial-model.xlsx", "Uploading…", {.state = State::Uploading, .shimmer = true});
    else
        file(3, "financial-model.xlsx", "Uploaded", {.state = State::Done, .icon = Lucide::ImGui::Check});
    file(4, "uploaded-report.pdf", "Uploaded · 1.8 MB", {.state = State::Done, .icon = Lucide::ImGui::Check});
    if ((retry >= 0 || removed != std::array<bool, 5>{}) &&
        Button("reset", "Reset examples", {.variant = ButtonVariant::Outline})) {
        removed = {};
        retry = -1;
    }
    ImGui::PopStyleVar();
}
