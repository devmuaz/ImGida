#include <ImGida/Avatar.hpp>
#include <ImGida/Item.hpp>
#include <Lucide/ImGui/Plus.hpp>
#include <ImGida/Tooltip.hpp>
#include "../avatar/AvatarImages.hpp"

bool ItemAvatar(const AvatarImages& images) {
    using namespace ImGida;
    const AvatarSource team[] = {{"CN", images.casey}, {"ML", images.morgan}, {"ER", images.eli}};
    bool activated = false;
    ItemGroup(
        "members",
        [&] {
            Item(
                "profile", "Eli Rivera", "Last seen 5 months ago", ItemVariant::Outline,
                [&] { Avatar("ER", images.eli, 40); },
                [&] {
                    activated = Button(
                        "add", "",
                        {.size = Size::Compact,
                         .variant = ButtonVariant::Outline,
                         .radius = Radius::Full,
                         .icon = Lucide::ImGui::Plus}
                    );
                    Tooltip("Add Eli Rivera");
                }
            );
            Item(
                "team", "No Team Members", "Invite your team to collaborate on this project.",
                ItemVariant::Outline, [&] { AvatarGroup(team); },
                [&] {
                    activated |= Button(
                        "invite", "Invite", {.size = Size::Compact, .variant = ButtonVariant::Outline}
                    );
                }
            );
        },
        24
    );
    return activated;
}
