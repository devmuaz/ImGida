#include "PhotoStrip.hpp"

#include <ImGida/Theme.hpp>

void AttachmentImage(const ImGida::Theme&, float, const std::array<ImTextureRef, 3>& photos) {
    PhotoStrip(photos, true);
}
