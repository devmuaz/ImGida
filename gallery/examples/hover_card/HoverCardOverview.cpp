#include <ImGida/Button.hpp>
#include <ImGida/HoverCard.hpp>

void HoverCardOverview() {
    using namespace ImGida;
    (void)Button("kit", "Hover Here", {.variant = ButtonVariant::Link});
    HoverCard("preview", [] {
        HoverCardContent("ImGida", "Build native tools with reusable Dear ImGui components.", "C++20");
    });
}
