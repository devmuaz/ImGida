#include <ImGida/Button.hpp>
#include <Lucide/ImGui/ArrowUp.hpp>

bool ButtonUsage() {
    using namespace ImGida;
    bool clicked = Button("example", "Button", {.variant = ButtonVariant::Outline});
    ImGui::SameLine();
    clicked |= Button(
        "send", "",
        {
            .variant = ButtonVariant::Outline,
            .icon = Lucide::ImGui::ArrowUp,
        }
    );
    return clicked;
}
