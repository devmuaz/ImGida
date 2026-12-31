#include <ImGida/Typography.hpp>
#include <ImGida/Window.hpp>

void WindowChild() {
    using namespace ImGida;
    ChildWindow(
        "changes",
        [] {
            Heading("Release notes");
            Caption("Today");
            Paragraph("Added a clear button to search and keyboard shortcuts for switching projects.");
            Caption("Yesterday");
            Paragraph("Adjusted the compact layout to show more rows in narrow windows.");
        },
        {.size = {0, 168}, .border = true}
    );
}
