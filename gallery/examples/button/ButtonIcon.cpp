#include <ImGida/Button.hpp>
#include <Lucide/ImGui/CircleFadingArrowUp.hpp>

bool ButtonIcon() {
    return ImGida::Button(
        "upgrade", "",
        {
            .variant = ImGida::ButtonVariant::Outline,
            .icon = Lucide::ImGui::CircleFadingArrowUp,
        }
    );
}
