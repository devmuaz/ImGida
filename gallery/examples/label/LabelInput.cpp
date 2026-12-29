#include <ImGida/Input.hpp>
#include <ImGida/Label.hpp>
#include <imgui.h>

void LabelInput() {
    static std::string email;
    if (ImGida::Label("Email address"))
        ImGui::SetKeyboardFocusHere();
    (void)ImGida::Input("email", email, {.placeholder = "you@example.com"});
}
