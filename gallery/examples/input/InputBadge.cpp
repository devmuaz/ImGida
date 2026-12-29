#include <ImGida/Badge.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Label.hpp>
#include <ImGida/Theme.hpp>

void InputBadge(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    static std::string url;
    const float right = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x;
    const float top = ImGui::GetCursorPosY();
    ImGui::SetCursorPosY(top + 3 * scale);
    const bool focus = Label("Webhook URL");
    ImGui::SameLine();
    ImGui::SetCursorPos({right - 45 * scale, top});
    Badge("Beta", ButtonVariant::Secondary);
    if (focus)
        ImGui::SetKeyboardFocusHere();
    (void)Input("webhook", url, {.placeholder = "https://api.example.com/webhook"});
}
