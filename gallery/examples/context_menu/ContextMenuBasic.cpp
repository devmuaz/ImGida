#include <ImGida/ContextMenu.hpp>

bool ContextMenuBasic() {
    using namespace ImGida;
    bool activated = false;
    ContextMenuArea(
        "browser", "Right click here",
        [&] {
            activated |= MenuItem("Back");
            (void)MenuItem("Forward", nullptr, false);
            activated |= MenuItem("Reload");
        },
        {320, 180}, 144
    );
    return activated;
}
