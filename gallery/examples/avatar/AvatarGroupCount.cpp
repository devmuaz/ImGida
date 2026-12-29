#include <ImGida/Avatar.hpp>
#include "AvatarImages.hpp"

void AvatarGroupCount(const AvatarImages& images) {
    using namespace ImGida;
    const AvatarSource people[] = {{"CN", images.casey}, {"ML", images.morgan}, {"ER", images.eli}};
    AvatarGroup(people, 3);
}
