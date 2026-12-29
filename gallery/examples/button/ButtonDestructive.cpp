#include <ImGida/Button.hpp>

bool ButtonDestructive() {
    return ImGida::Button("destructive", "Destructive", {.variant = ImGida::ButtonVariant::Destructive});
}
