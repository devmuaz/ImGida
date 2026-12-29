#include <ImGida/Toggle.hpp>

void ToggleDisabled() {
    using namespace ImGida;
    static bool plain = false, outlined = false;
    constexpr ToggleOptions disabled{.disabled = true};
    (void)Toggle("plain", "Disabled", plain, ToggleVariant::Default, disabled);
    ImGui::SameLine();
    (void)Toggle("outlined", "Disabled", outlined, ToggleVariant::Outline, disabled);
}
