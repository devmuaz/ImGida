#include <ImGida/Label.hpp>
#include <ImGida/Textarea.hpp>
#include <imgui.h>

void LabelWrapped() {
    static std::string notes;
    if (ImGida::Label("What should your team know before reviewing these changes?"))
        ImGui::SetKeyboardFocusHere();
    (void)ImGida::Textarea("notes", notes, {.placeholder = "Add context for reviewers..."});
}
