#include <ImGida/Button.hpp>

bool ButtonSecondary() {
    return ImGida::Button("secondary", "Secondary", {.variant = ImGida::ButtonVariant::Secondary});
}
