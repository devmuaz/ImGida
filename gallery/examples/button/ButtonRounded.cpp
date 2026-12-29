#include <ImGida/Button.hpp>
#include <Lucide/ImGui/ArrowUp.hpp>

bool ButtonRounded() {
    using namespace ImGida;
    bool start = Button("start", "Get Started", {.radius = Radius::Full});
    ImGui::SameLine();
    bool send = Button(
        "send", "",
        {
            .variant = ButtonVariant::Outline,
            .radius = Radius::Full,
            .icon = Lucide::ImGui::ArrowUp,
        }
    );
    return start || send;
}
