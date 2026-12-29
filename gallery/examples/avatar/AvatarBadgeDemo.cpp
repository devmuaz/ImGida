#include <ImGida/Avatar.hpp>
#include "AvatarImages.hpp"

void AvatarBadgeDemo(const AvatarImages& images) {
    ImGida::Avatar("CN", images.caseyColor);
    ImGida::AvatarBadge({.14f, .62f, .25f, 1});
}
