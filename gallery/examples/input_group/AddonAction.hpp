#include <ImGida/Button.hpp>
#include <ImGida/Theme.hpp>

static constexpr float inlineActionSize = 22;
static constexpr float inlineActionInset = (32 - inlineActionSize) / 2;

static bool AddonAction(
    const ImGida::Theme& theme,
    float scale,
    const char* id,
    ImGida::Icon icon,
    float size = inlineActionSize,
    std::string_view label = {},
    bool open = false
) {
    using namespace ImGida;
    auto compact = theme;
    compact.metrics.standard = compact.metrics.extraSmall = {size, 4, 3};
    compact.text = theme.mutedText;
    ThemeScope scope(compact, scale);
    return Button(
        id, label,
        {
            .size = label.empty() ? Size::Standard : Size::ExtraSmall,
            .variant = open ? ButtonVariant::Secondary : ButtonVariant::Ghost,
            .width = label.empty() ? size : ImGui::GetContentRegionAvail().x / scale,
            .radius = 6.f,
            .icon = icon,
            .iconPosition = IconPosition::Trailing,
        }
    );
}
