#include <ImGida/Button.hpp>
#include <ImGida/Spinner.hpp>
#include <ImGida/Theme.hpp>

void SpinnerButton(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    const float center = ImGui::GetCursorPosX() + ImGui::GetContentRegionAvail().x / 2;
    auto busy = [&](const char* label, ButtonVariant variant, float width) {
        ImGui::SetCursorPosX(center - width * scale / 2);
        (void)Button(
            label, label,
            {
                .size = Size::Compact,
                .variant = variant,
                .state = ButtonState::Busy,
                .width = width,
                .icon = SpinnerIcon,
            }
        );
    };
    ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 16 * scale);
    busy("Loading...", ButtonVariant::Primary, 92);
    busy("Please wait", ButtonVariant::Outline, 108);
    busy("Processing", ButtonVariant::Secondary, 104);
    ImGui::PopStyleVar();
}
