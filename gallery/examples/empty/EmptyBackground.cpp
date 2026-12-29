#include <ImGida/Empty.hpp>
#include <Lucide/ImGui/Bell.hpp>
#include <Lucide/ImGui/RefreshCw.hpp>
#include <ImGida/Theme.hpp>

bool EmptyBackground(const ImGida::Theme& theme, float) {
    using namespace ImGida;
    bool refresh = false;
    auto fill = theme.neutral.resting.background;
    fill.w *= .35f;
    Empty(
        "notifications", "No Notifications", "You're all caught up. New notifications will\nappear here.",
        [&] {
            refresh = Button(
                "refresh", "Refresh", {.variant = ButtonVariant::Outline, .icon = Lucide::ImGui::RefreshCw}
            );
        },
        [] { EmptyMedia(Lucide::ImGui::Bell); }, {.background = fill, .minHeight = 384}
    );
    return refresh;
}
