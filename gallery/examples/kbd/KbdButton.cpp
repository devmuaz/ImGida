#include <ImGida/Button.hpp>

bool KbdButton() {
    using namespace ImGida;
    constexpr std::string_view keys[] = {"↵"};
    return Button("accept", "Accept", {.variant = ButtonVariant::Outline, .keys = keys});
}
