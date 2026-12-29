#include <ImGida/Button.hpp>

bool ButtonLink() {
    return ImGida::Button("link", "Link", {.variant = ImGida::ButtonVariant::Link});
}
