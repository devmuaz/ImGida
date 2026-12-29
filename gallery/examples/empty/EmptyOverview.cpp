#include <ImGida/Empty.hpp>
#include <Lucide/ImGui/ArrowUpRight.hpp>
#include <Lucide/ImGui/FolderCode.hpp>
#include <ImGida/Theme.hpp>

bool EmptyOverview(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    bool activated = false;
    Empty(
        "projects", "No Projects Yet",
        "You haven't created any projects yet.\nGet started by creating your first project.",
        [&] {
            constexpr float width = 115, gap = 8;
            const float room = ImGui::GetWindowWidth() - 2 * ImGui::GetStyle().WindowPadding.x;
            activated |= Button("create", "Create Project", {.width = width});
            if (room >= (2 * width + gap) * scale)
                ImGui::SameLine(0, gap * scale);
            activated |=
                Button("import", "Import Project", {.variant = ButtonVariant::Outline, .width = width});
        },
        [] { EmptyMedia(Lucide::ImGui::FolderCode); }, {.footer = [&] {
            auto muted = theme;
            muted.text = theme.mutedText;
            ThemeScope scope(muted, scale);
            activated |= Button(
                "learn", "Learn More",
                {.size = Size::Compact,
                 .variant = ButtonVariant::Link,
                 .icon = Lucide::ImGui::ArrowUpRight,
                 .iconPosition = IconPosition::Trailing}
            );
        }}
    );
    return activated;
}
