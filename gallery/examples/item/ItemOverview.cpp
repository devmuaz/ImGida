#include <ImGida/Item.hpp>
#include <Lucide/ImGui/BadgeCheck.hpp>
#include <Lucide/ImGui/ChevronRight.hpp>

bool ItemOverview() {
    using namespace ImGida;
    bool activated = false;
    ItemGroup(
        "overview",
        [&] {
            Item(
                "basic", "Basic Item", "A simple item with title and description.", ItemVariant::Outline, {},
                [&] {
                    activated = Button(
                        "action", "Action", {.size = Size::Compact, .variant = ButtonVariant::Outline}
                    );
                }
            );
            activated |= ItemButton(
                "verified", "Your profile has been verified.", {}, ItemVariant::Outline,
                [] { DrawIcon(Lucide::ImGui::BadgeCheck, 20); },
                [] { DrawIcon(Lucide::ImGui::ChevronRight); }, {.size = ItemSize::Small}
            );
        },
        24
    );
    return activated;
}
