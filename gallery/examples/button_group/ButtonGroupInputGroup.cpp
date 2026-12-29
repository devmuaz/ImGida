#include <ImGida/Button.hpp>
#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/AudioLines.hpp>
#include <Lucide/ImGui/Plus.hpp>
#include <ImGida/Theme.hpp>

bool ButtonGroupInputGroup(const ImGida::Theme& theme, float scale) {
    using namespace ImGida;
    static std::string draft;
    const bool add = Button(
        "attach", "",
        {
            .variant = ButtonVariant::Outline,
            .radius = Radius::Full,
            .icon = Lucide::ImGui::Plus,
        }
    );
    ImGui::SameLine();
    auto rounded = theme;
    rounded.metrics.radius = rounded.metrics.standard.height / 2;
    ThemeScope scope(rounded, scale);
    (void)InputGroup(
        "draft", draft, {.placeholder = "Send a message..."},
        {
            .trailing = [&] { DrawIcon(Lucide::ImGui::AudioLines, 16, theme.mutedText); },
            .trailingWidth = 16,
            .trailingInset = 8,
        }
    );
    return add;
}
