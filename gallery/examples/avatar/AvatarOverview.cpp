#include <ImGida/Avatar.hpp>
#include <ImGida/Theme.hpp>
#include "AvatarImages.hpp"

void AvatarOverview(const ImGida::Theme&, float scale, const AvatarImages& images) {
    using namespace ImGida;
    Avatar("CN", images.casey);
    ImGui::SameLine(0, 48 * scale);
    Avatar("ER", images.eli);
    AvatarBadge({.14f, .62f, .25f, 1});
    ImGui::SameLine(0, 48 * scale);
    const AvatarSource people[] = {{"CN", images.casey}, {"ML", images.morgan}, {"ER", images.eli}};
    AvatarGroup(people, 3);
}
