#include "DimensionInput.hpp"
#include <ImGida/Field.hpp>
#include <ImGida/Popover.hpp>

void PopoverOverview(const ImGida::Theme&, float scale) {
    using namespace ImGida;
    static std::string width = "100%", maxWidth = "300px", height = "25px", maxHeight = "none";
    Popover(
        "dimensions", "Open popover",
        [&] {
            PopoverHeader("Dimensions", "Set the dimensions for the layer.");
            ImGui::Spacing();
            FieldGroup(
                "fields",
                [&] {
                    DimensionInput("Width", width, 105, scale);
                    DimensionInput("Max. width", maxWidth, 105, scale);
                    DimensionInput("Height", height, 105, scale);
                    DimensionInput("Max. height", maxHeight, 105, scale);
                },
                8
            );
        },
        320
    );
}
