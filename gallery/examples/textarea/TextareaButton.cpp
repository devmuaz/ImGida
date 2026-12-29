#include <ImGida/Button.hpp>
#include <ImGida/Textarea.hpp>
#include <ImGida/Theme.hpp>

bool TextareaButton(const ImGida::Theme&, float scale) {
    static std::string message;
    static float height = 64;
    (void)ImGida::Textarea(
        "message", message, {.placeholder = "Type your message here."}, {.height = height, .maxHeight = 176}
    );
    const float width = ImGui::GetContentRegionAvail().x / scale;
    return ImGida::Button("send", "Send message", {.width = width});
}
