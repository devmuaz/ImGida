#include <ImGida/Avatar.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <ImGida/Item.hpp>
#include <Lucide/ImGui/ChevronDown.hpp>
#include <ImGida/Theme.hpp>
#include "../avatar/AvatarImages.hpp"
#include "ItemPeople.hpp"

bool ItemDropdown(const ImGida::Theme& theme, float scale, const AvatarImages& images) {
    using namespace ImGida;
    static const char* selected = "Select";
    bool activated = false;
    DropdownMenu(
        "members",
        [&](bool open) {
            auto trigger = theme;
            if (open)
                trigger.inputFill = theme.neutral.resting.background;
            ThemeScope scope(trigger, scale);
            return Button(
                "select", selected,
                {.variant = ButtonVariant::Outline,
                 .icon = Lucide::ImGui::ChevronDown,
                 .iconPosition = IconPosition::Trailing}
            );
        },
        [&] {
            for (const auto& p : People(images)) {
                if (ItemButton(
                        p.name, p.name, p.email, ItemVariant::Default,
                        [&] { Avatar(p.initials, p.image, 26); }, {}, {.size = ItemSize::Menu}
                    )) {
                    selected = p.name;
                    activated = true;
                }
            }
        },
        {.width = 192, .align = PopoverAlign::End}
    );
    return activated;
}
