#include <ImGida/Button.hpp>
#include <Lucide/ImGui/Copy.hpp>
#include <ImGida/Tooltip.hpp>

bool TooltipShortcut() {
    using namespace ImGida;
    const bool clicked =
        Button("copy-word", "", {.variant = ButtonVariant::Outline, .icon = Lucide::ImGui::Copy});
    const bool copy = clicked || (ImGui::IsItemFocused() && ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_C));
    if (copy)
        ImGui::SetClipboardText("ImGida");
    Tooltip("Copy", {.shortcut = ImGui::GetIO().ConfigMacOSXBehaviors ? "⌘C" : "Ctrl C"});
    return copy;
}
