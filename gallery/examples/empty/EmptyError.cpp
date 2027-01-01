#include <ImGida/Empty.hpp>
#include <Lucide/ImGui/CircleAlert.hpp>

bool EmptyError() {
    using namespace ImGida;
    bool retry = false;
    Empty(
        "projects", "Could not load projects", "Check your connection and try again.",
        [&] { retry = Button("retry", "Try Again", {.variant = ButtonVariant::Outline}); },
        [] { EmptyMedia(Lucide::ImGui::CircleAlert, EmptyMediaVariant::Destructive); }
    );
    return retry;
}
