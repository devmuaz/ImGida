#include <ImGida/Attachment.hpp>
#include <array>

namespace {
    void PhotoStrip(const std::array<ImTextureRef, 3>& photos, bool removable) {
        using namespace ImGida;
        static std::array<bool, 3> hidden{};
        constexpr const char* names[] = {"workspace.png", "desk-reference.jpg", "office-reference.jpg"};
        constexpr const char* details[] = {"PNG · 820 KB", "JPG · 1.1 MB", "JPG · 940 KB"};
        AttachmentEntry cards[3];
        int indices[3];
        int count = 0;
        for (int i = 0; i < 3; ++i) {
            if (hidden[i])
                continue;
            indices[count] = i;
            cards[count++] = {names[i],
                              names[i],
                              details[i],
                              {.orientation = Orientation::Vertical,
                               .image = photos[i],
                               .removable = removable,
                               .trigger = false}};
        }
        auto event = AttachmentGroup("photos", {cards, static_cast<std::size_t>(count)});
        if (event.action == AttachmentAction::Remove)
            hidden[indices[event.index]] = true;
        if (count < 3 && Button("restore", "Restore images", {.variant = ButtonVariant::Outline}))
            hidden = {};
    }
} // namespace
