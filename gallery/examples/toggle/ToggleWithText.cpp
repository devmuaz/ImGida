#include <Lucide/ImGui/Italic.hpp>
#include <ImGida/Toggle.hpp>

void ToggleWithText() {
    using namespace ImGida;
    static bool italic = false;
    (void)Toggle("italic", "Italic", italic, ToggleVariant::Default, {}, Lucide::ImGui::Italic);
}
