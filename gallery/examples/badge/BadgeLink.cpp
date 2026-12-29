#include <ImGida/Badge.hpp>
#include <Lucide/ImGui/ArrowUpRight.hpp>

bool BadgeLink() {
    using namespace ImGida;
    return Badge(
        "open-link", "Open Link", ButtonVariant::Primary, Lucide::ImGui::ArrowUpRight, IconPosition::Trailing
    );
}
