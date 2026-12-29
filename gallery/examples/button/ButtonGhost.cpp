#include <ImGida/Button.hpp>

bool ButtonGhost() {
    return ImGida::Button("ghost", "Ghost", {.variant = ImGida::ButtonVariant::Ghost});
}
