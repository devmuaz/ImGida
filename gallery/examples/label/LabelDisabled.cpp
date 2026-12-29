#include <ImGida/Input.hpp>
#include <ImGida/Label.hpp>
#include <ImGida/Switch.hpp>
#include <imgui.h>

void LabelDisabled() {
    static bool custom = false;
    static std::string sender = "Alex Morgan";
    (void)ImGida::Switch("custom", "Use a custom sender", custom);
    if (ImGida::Label("Sender name", !custom))
        ImGui::SetKeyboardFocusHere();
    (void)ImGida::Input("sender", sender, {.disabled = !custom});
}
