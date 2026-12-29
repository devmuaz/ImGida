#include <ImGida/Avatar.hpp>
#include <ImGida/Empty.hpp>
#include <Lucide/ImGui/Plus.hpp>
#include "../avatar/AvatarImages.hpp"

bool EmptyAvatarGroup(const AvatarImages& images) {
    using namespace ImGida;
    const AvatarSource people[] = {{"CN", images.casey}, {"ML", images.morgan}, {"ER", images.eli}};
    bool invite = false;
    Empty(
        "team", "No Team Members", "Invite your team to collaborate on this project.",
        [&] {
            invite = Button("invite", "Invite Members", {.size = Size::Compact, .icon = Lucide::ImGui::Plus});
        },
        [&] { AvatarGroup(people, 0, 48, nullptr, 8); }
    );
    return invite;
}
