#include <ImGida/Popover.hpp>
#include <ImGida/Theme.hpp>

void PopoverAlignExample(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    auto example = [scale](const char* label, PopoverAlign align, const char* text) {
        Popover(
            label, label,
            [&] {
                ImGui::PushStyleVarY(ImGuiStyleVar_FramePadding, 3 * scale);
                ImGui::AlignTextToFramePadding();
                ImGui::TextUnformatted(text);
                ImGui::PopStyleVar();
            },
            {.width = 160, .align = align}, {.size = Size::Compact, .variant = ButtonVariant::Outline}
        );
    };
    example("Start", PopoverAlign::Start, "Aligned to start");
    ImGui::SameLine(0, 24 * scale);
    example("Center", PopoverAlign::Center, "Aligned to center");
    ImGui::SameLine(0, 24 * scale);
    example("End", PopoverAlign::End, "Aligned to end");
}
