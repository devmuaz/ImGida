#include <ImGida/Alert.hpp>
#include <ImGida/Icon.hpp>
#include <Lucide/ImGui/TriangleAlert.hpp>
#include <ImGida/Theme.hpp>

void AlertCustomColors(const ImGida::Theme& base, float scale) {
    using namespace ImGida;
    auto theme = base;
    const bool dark = base.canvas.x < 0.5f;
    theme.surface =
        ImGui::ColorConvertU32ToFloat4(dark ? IM_COL32(69, 26, 3, 255) : IM_COL32(255, 251, 235, 255));
    theme.border =
        ImGui::ColorConvertU32ToFloat4(dark ? IM_COL32(146, 64, 14, 255) : IM_COL32(252, 211, 77, 255));
    theme.text =
        ImGui::ColorConvertU32ToFloat4(dark ? IM_COL32(253, 230, 138, 255) : IM_COL32(120, 53, 15, 255));
    ThemeScope scope(theme, scale);
    Alert(
        "subscription", "Your subscription will expire in 3 days.",
        "Renew now to avoid service interruption or upgrade to a paid plan to continue using the service.",
        AlertVariant::Default, {}, [] { DrawIcon(Lucide::ImGui::TriangleAlert); }
    );
}
