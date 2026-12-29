#include <ImGida/Item.hpp>
#include <Lucide/ImGui/Inbox.hpp>

void ItemSizes() {
    using namespace ImGida;
    const auto inbox = [] {
        DrawIcon(Lucide::ImGui::Inbox);
    };
    ItemGroup(
        "sizes",
        [&] {
            Item(
                "default", "Default Size", "The standard size for most use cases.", ItemVariant::Outline,
                inbox
            );
            Item(
                "small", "Small Size", "A compact size for dense layouts.", ItemVariant::Outline, inbox, {},
                {.size = ItemSize::Small}
            );
            Item(
                "xs", "Extra Small Size", "The most compact size available.", ItemVariant::Outline, inbox, {},
                {.size = ItemSize::ExtraSmall}
            );
        },
        24
    );
}
