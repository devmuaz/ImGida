#include <ImGida/Button.hpp>
#include <ImGida/Dialog.hpp>
#include <ImGida/Input.hpp>

void DialogCustomCloseButton() {
    using namespace ImGida;
    static bool open = false;
    static std::string link = "https://github.com/ocornut/imgui";
    if (Button("share", "Share", {.variant = ButtonVariant::Outline}))
        open = true;
    const auto close = [&] {
        if (Button("done", "Close"))
            open = false;
    };
    Dialog(
        "link", "Share link", "Anyone who has this link will be able to view this.", open,
        [&] { (void)Input("url", link, {.readOnly = true}); },
        {.width = 448, .footer = close, .footerAlign = DialogFooterAlign::Start}
    );
}
