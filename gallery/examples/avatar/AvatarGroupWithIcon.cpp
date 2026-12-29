#include <ImGida/Avatar.hpp>
#include <Lucide/ImGui/Plus.hpp>
#include "AvatarImages.hpp"

void AvatarGroupWithIcon(const AvatarImages& images) {
    using namespace ImGida;
    const AvatarSource people[] = {{"CN", images.casey}, {"ML", images.morgan}, {"ER", images.eli}};
    AvatarGroup(people, 0, 32, Lucide::ImGui::Plus);
}
