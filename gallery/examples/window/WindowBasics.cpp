#include <ImGida/Behavior.hpp>
#include <ImGida/Button.hpp>
#include <ImGida/Typography.hpp>
#include <ImGida/Window.hpp>

void WindowBasics() {
    using namespace ImGida;
    static bool open = false;
    if (Button("open", "Open inspector"))
        open = true;

    // Start over the trigger, then let the user move and resize the inspector.
    constexpr Vec2 size{320, 208};
    const auto center = Behavior::LastItem().bounds.Center();
    const Vec2 origin{center.x / CurrentScale() - size.x / 2, center.y / CurrentScale() - size.y / 2};
    Window(
        "inspector",
        [] {
            Heading("Selection");
            Paragraph(
                "Select an object in the canvas to inspect its properties.",
                {.style = {.foreground = CurrentTheme().mutedText}}
            );
            if (Button("close", "Close", {.variant = ButtonVariant::Outline}))
                open = false;
        },
        {.title = "Inspector", .size = size, .position = origin, .open = &open, .saveState = false}
    );
}
