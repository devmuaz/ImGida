#include <ImGida/Avatar.hpp>
#include <Lucide/ImGui/Plus.hpp>
#include <ImGida/Theme.hpp>
#include "AvatarImages.hpp"

void AvatarBadgeWithIcon(const ImGida::Theme& theme, float, const AvatarImages& images) {
    ImGida::Avatar("PR", images.priya);
    ImGida::AvatarBadge(theme.accent.resting.background, Lucide::ImGui::Plus);
}
