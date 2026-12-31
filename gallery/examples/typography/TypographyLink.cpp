#include <ImGida/Typography.hpp>

void TypographyLink() {
    using namespace ImGida;
    static bool expanded = false;
    Text("Your export is ready.");
    if (Link(
            "details", expanded ? "Hide details" : "Show details",
            {.style = {.hovered = {.foreground = Color::Hex("#6478ED")}}}
        ))
        expanded = !expanded;
    if (expanded)
        Caption("The download includes all twelve pages as a single PDF.");
}
