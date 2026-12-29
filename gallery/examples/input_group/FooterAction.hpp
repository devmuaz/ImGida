#include <ImGida/Button.hpp>
#include <ImGida/Theme.hpp>
#include <algorithm>

static bool FooterAction(
    const ImGida::Theme& theme,
    float scale,
    const char* id,
    const char* label,
    float width,
    ImGida::Icon icon = nullptr
) {
    using namespace ImGida;
    // A 30-pixel action in a 32-pixel row leaves 10 pixels below and on the right.
    auto compact = theme;
    compact.metrics.standard.height = 30;
    ThemeScope scope(compact, scale);
    const float space = ImGui::GetContentRegionAvail().x - width * scale;
    ImGui::Dummy({std::max(0.f, space), 32 * scale});
    ImGui::SameLine(0, 0);
    return Button(id, label, {.width = width, .icon = icon, .iconPosition = IconPosition::Trailing});
}
