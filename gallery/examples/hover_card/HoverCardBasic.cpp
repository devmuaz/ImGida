#include <ImGida/Button.hpp>
#include <ImGida/HoverCard.hpp>

void HoverCardBasic() {
    using namespace ImGida;
    auto preview = [] {
        HoverCardContent("ImGida", "Build native tools with reusable Dear ImGui components.", "C++20");
    };
    (void)Button("kit", "Hover Here", {.variant = ButtonVariant::Link});
    HoverCard("preview", preview, {.width = 256, .side = HoverCardSide::Bottom});
}
