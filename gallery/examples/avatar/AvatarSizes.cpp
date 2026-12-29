#include <ImGida/Avatar.hpp>
#include <ImGida/Theme.hpp>
#include "AvatarImages.hpp"

void AvatarSizes(const ImGida::Theme&, float scale, const AvatarImages& images) {
    const auto start = ImGui::GetCursorScreenPos();
    float x = start.x;
    for (float size : {24.f, 32.f, 40.f}) {
        ImGui::SetCursorScreenPos({x, start.y + (40 - size) * scale / 2});
        ImGida::Avatar("CN", images.casey, size);
        x += (size + 8) * scale;
    }
}
