#include <ImGida/ImGida.hpp>

void CustomBehavior() {
    using namespace ImGida;
    static bool live = true;
    const auto item = Behavior::Switch("live", live, {.width = 216, .height = 44});
    if (!item.visible)
        return;
    const float s = CurrentScale();
    const float t = Animate("position", live ? 1.f : 0.f);
    const auto box = item.bounds;
    const auto fill = Color::Hex("#263145").Mix(Color::Hex("#3651A5"), t);
    Draw draw;
    draw.RoundedRect(box, fill, 22 * s);
    draw.Circle(
        {box.min.x + 22 * s + (box.Width() - 44 * s) * t, box.Center().y}, 14 * s, Color::Hex("#FFFFFF")
    );
    draw.TextCentered(box, live ? "Live updates" : "Paused", Color::Hex("#FFFFFF"));
    if (item.focused || item.hovered)
        draw.Outline(box.Inset(s), Color::Hex("#9DBBFF"), 22 * s, 2 * s);
}
