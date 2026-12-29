#include "DimensionInput.hpp"
#include <ImGida/Field.hpp>
#include <ImGida/Popover.hpp>

void PopoverWithForm(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    static std::string width = "100%", height = "25px";
    Popover(
        "dimensions", "Open Popover",
        [&] {
            PopoverHeader("Dimensions", "Set the dimensions for the layer.");
            FieldGroup(
                "fields",
                [&] {
                    DimensionInput("Width", width, 81, scale);
                    DimensionInput("Height", height, 81, scale);
                },
                16
            );
        },
        {.width = 256, .align = PopoverAlign::Start}
    );
}
