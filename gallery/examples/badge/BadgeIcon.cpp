#include <ImGida/Badge.hpp>
#include <Lucide/ImGui/BadgeCheck.hpp>
#include <Lucide/ImGui/Bookmark.hpp>

void BadgeIcon() {
    using namespace ImGida;
    Badge("Verified", ButtonVariant::Secondary, Lucide::ImGui::BadgeCheck);
    ImGui::SameLine();
    Badge("Bookmark", ButtonVariant::Outline, Lucide::ImGui::Bookmark, IconPosition::Trailing);
}
