#include <ImGida/Popover.hpp>

void PopoverBasic() {
    using namespace ImGida;
    Popover(
        "dimensions", "Open Popover",
        [] { PopoverHeader("Dimensions", "Set the dimensions for the layer."); },
        {.align = PopoverAlign::Start}
    );
}
