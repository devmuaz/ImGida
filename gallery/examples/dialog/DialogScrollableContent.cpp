#include <ImGida/Button.hpp>
#include "LongContent.hpp"

void DialogScrollableContent() {
    using namespace ImGida;
    static bool open = false;
    if (Button("show", "Scrollable Content", {.variant = ButtonVariant::Outline}))
        open = true;
    Dialog(
        "scroll", "Scrollable Content", "This is a dialog with scrollable content.", open, LongContent,
        {.scrollHeight = 476}
    );
}
