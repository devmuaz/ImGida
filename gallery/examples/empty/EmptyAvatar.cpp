#include <ImGida/Avatar.hpp>
#include <ImGida/Empty.hpp>
#include "../avatar/AvatarImages.hpp"

bool EmptyAvatar(const AvatarImages& images) {
    using namespace ImGida;
    bool message = false;
    Empty(
        "offline", "User Offline",
        "This user is currently offline. You can leave\na message to notify them or try again later.",
        [&] { message = Button("message", "Leave Message", {.size = Size::Compact}); },
        [&] { Avatar("CN", images.casey, 48); }
    );
    return message;
}
