#include <ImGida/Button.hpp>
#include <Lucide/ImGui/ArrowUpRight.hpp>

bool ButtonSizes() {
    using namespace ImGida;
    auto pair = [](const char* label, Size size) {
        ImGui::PushID(label);
        bool clicked = Button(
            "text", label,
            {
                .size = size,
                .variant = ButtonVariant::Outline,
            }
        );
        ImGui::SameLine();
        clicked |= Button(
            "open", "",
            {
                .size = size,
                .variant = ButtonVariant::Outline,
                .icon = Lucide::ImGui::ArrowUpRight,
            }
        );
        ImGui::PopID();
        return clicked;
    };

    const float gap = 4 * ImGui::GetStyle().ItemSpacing.x;
    bool clicked = pair("Extra Small", Size::ExtraSmall);
    ImGui::SameLine(0, gap);
    clicked |= pair("Small", Size::Compact);
    if (ImGui::GetWindowWidth() >= 40 * ImGui::GetFontSize())
        ImGui::SameLine(0, gap);
    clicked |= pair("Default", Size::Standard);
    ImGui::SameLine(0, gap);
    clicked |= pair("Large", Size::Large);
    return clicked;
}
