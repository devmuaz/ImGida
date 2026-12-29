#include <ImGida/Item.hpp>
#include <Lucide/ImGui/ChevronRight.hpp>
#include <Lucide/ImGui/ExternalLink.hpp>

bool ItemLink() {
    using namespace ImGida;
    bool activated = false;
    ItemGroup("links", [&] {
        activated = ItemButton(
            "docs", "Visit our documentation", "Learn how to get started with our components.",
            ItemVariant::Default, {}, [] { DrawIcon(Lucide::ImGui::ChevronRight); }
        );
        activated |= ItemButton(
            "external", "External resource", "Opens in a new tab with security attributes.",
            ItemVariant::Outline, {}, [] { DrawIcon(Lucide::ImGui::ExternalLink); }
        );
    });
    return activated;
}
