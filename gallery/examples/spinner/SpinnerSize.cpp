#include <ImGida/Spinner.hpp>
#include <ImGida/Theme.hpp>

void SpinnerSize(const ImGida::Theme&, float scale) {
    const float center = ImGui::GetCursorPosY() + 16 * scale;
    for (float size : {12.f, 16.f, 24.f, 32.f}) {
        if (size != 12)
            ImGui::SameLine(0, 24 * scale);
        ImGui::SetCursorPosY(center - size * scale / 2);
        ImGida::Spinner(size);
    }
}
