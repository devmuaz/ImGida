#include <ImGida/Button.hpp>
#include "LongContent.hpp"

void DialogScrollableContent() {
    using namespace ImGida;
    static bool open = false;
    if (Button("show", "Scrollable Content", {.variant = ButtonVariant::Outline}))
        open = true;
    Dialog(
        "scroll", "Scrollable Content", "Scroll the text with the mouse wheel or Page Down.", open,
        LongContent, {.showBodyScrollbar = true, .maxBodyHeight = 476}
    );
}
