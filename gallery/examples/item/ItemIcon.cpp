#include <ImGida/Item.hpp>
#include <Lucide/ImGui/ShieldAlert.hpp>

bool ItemIcon() {
    using namespace ImGida;
    bool review = false;
    Item(
        "security", "Security Alert", "New login detected from unknown device.", ItemVariant::Outline,
        [] { DrawIcon(Lucide::ImGui::ShieldAlert); },
        [&] {
            review = Button("review", "Review", {.size = Size::Compact, .variant = ButtonVariant::Outline});
        }
    );
    return review;
}
