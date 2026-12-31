#include <ImGida/ImGida.hpp>

void CustomMotion() {
    using namespace ImGida;
    static bool expanded = false;
    static bool motion = true;
    auto theme = CurrentTheme();
    theme.motion.enabled = theme.motion.enabled && motion;
    theme.motion.normal = std::chrono::milliseconds(400);
    theme.motion.easing = Easing::EaseInOut;
    ThemeScope scope(theme, CurrentScale());
    Stack({.gap = 14}, [&] {
        Progress("upload", expanded ? .9f : .3f, "Transfer");
        Row([&] {
            if (Button("change", expanded ? "Reset" : "Advance"))
                expanded = !expanded;
            (void)Switch("motion", "Animate", motion);
        });
    });
}
