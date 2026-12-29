#include <ImGida/Avatar.hpp>
#include "AvatarImages.hpp"

void AvatarGroupDemo(const AvatarImages& images) {
    using namespace ImGida;
    const AvatarSource people[] = {{"CN", images.casey}, {"ML", images.morgan}, {"ER", images.eli}};
    AvatarGroup(people);
}
