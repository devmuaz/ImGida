#include <ImGida/Button.hpp>
#include <ImGida/Dialog.hpp>

void DialogNoCloseButton() {
    using namespace ImGida;
    static bool open = false;
    if (Button("show", "No Close Button", {.variant = ButtonVariant::Outline}))
        open = true;
    Dialog(
        "notice", "No Close Button", "This dialog doesn't have a close button in the top-right corner.", open,
        {}, {.showCloseButton = false}
    );
}
