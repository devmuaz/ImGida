#include <ImGida/Avatar.hpp>
#include <ImGida/Item.hpp>
#include <Lucide/ImGui/Check.hpp>
#include <Lucide/ImGui/Plus.hpp>
#include <ImGida/Tooltip.hpp>
#include <string>
#include "../avatar/AvatarImages.hpp"
#include "ItemPeople.hpp"

bool ItemGroupDemo(const AvatarImages& images) {
    using namespace ImGida;
    static std::array<bool, 3> added{};
    const auto people = People(images);
    bool changed = false;
    ItemGroup("people", [&] {
        for (int i = 0; i < 3; ++i) {
            const auto& p = people[i];
            Item(
                p.name, p.name, p.email, ItemVariant::Outline, [&] { Avatar(p.initials, p.image); },
                [&] {
                    if (Button(
                            "toggle", "",
                            {.variant = ButtonVariant::Ghost,
                             .icon = added[i] ? Lucide::ImGui::Check : Lucide::ImGui::Plus}
                        )) {
                        added[i] = !added[i];
                        changed = true;
                    }
                    Tooltip(std::string(added[i] ? "Remove " : "Add ") + p.name);
                }
            );
        }
    });
    return changed;
}
