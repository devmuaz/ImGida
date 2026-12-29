#include <Lucide/ImGui/Bold.hpp>
#include <Lucide/ImGui/Italic.hpp>
#include <ImGida/Toggle.hpp>

void ToggleOutline() {
    using namespace ImGida;
    static bool italic = false, bold = false;
    (void)Toggle("italic", "Italic", italic, ToggleVariant::Outline, {}, Lucide::ImGui::Italic);
    ImGui::SameLine();
    (void)Toggle("bold", "Bold", bold, ToggleVariant::Outline, {}, Lucide::ImGui::Bold);
}
