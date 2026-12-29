#include <ImGida/Item.hpp>
#include <Lucide/ImGui/Inbox.hpp>

void ItemVariants() {
    using namespace ImGida;
    const auto inbox = [] {
        DrawIcon(Lucide::ImGui::Inbox);
    };
    ItemGroup(
        "variants",
        [&] {
            Item(
                "default", "Default Variant", "Transparent background with no border.", ItemVariant::Default,
                inbox
            );
            Item(
                "outline", "Outline Variant", "Outlined style with a visible border.", ItemVariant::Outline,
                inbox
            );
            Item(
                "muted", "Muted Variant", "Muted background for secondary content.", ItemVariant::Muted, inbox
            );
        },
        24
    );
}
