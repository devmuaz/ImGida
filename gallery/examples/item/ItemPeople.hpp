#include <array>

namespace {
    struct Person {
        const char *name, *email, *initials;
        ImTextureRef image;
    };

    std::array<Person, 3> People(const AvatarImages& images) {
        return {{
            {"Casey Nguyen", "casey@example.com", "CN", images.casey},
            {"Morgan Lee", "morgan@example.com", "ML", images.morgan},
            {"Eli Rivera", "eli@example.com", "ER", images.eli},
        }};
    }
} // namespace
