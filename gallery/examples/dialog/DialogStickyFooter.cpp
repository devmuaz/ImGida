#include <ImGida/Button.hpp>
#include "LongContent.hpp"

void DialogStickyFooter() {
    using namespace ImGida;
    static bool open = false;
    if (Button("show", "Sticky Footer", {.variant = ButtonVariant::Outline}))
        open = true;
    Dialog(
        "sticky", "Sticky Footer",
        "This dialog has a sticky footer that stays visible while the content scrolls.", open, LongContent,
        {.scrollHeight = 476,
         .footer =
             [&] {
                 if (Button("done", "Close", {.variant = ButtonVariant::Outline}))
                     open = false;
             },
         .movable = true,
         .dismissOnBackdrop = false}
    );
}
