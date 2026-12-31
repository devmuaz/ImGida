#include <ImGida/Badge.hpp>
#include <ImGida/Layout.hpp>

void LayoutWrap() {
    using namespace ImGida;
    Wrap("topics", {.gap = 6, .estimatedWidth = 80}, [] {
        for (const auto topic : {"Accessibility", "C++20", "Rendering", "Typography", "Theming", "Layouts",
                                 "Widgets", "Keyboard", "Animation"})
            Badge(topic, ButtonVariant::Secondary);
    });
}
