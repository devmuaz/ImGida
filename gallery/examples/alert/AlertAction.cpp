#include <ImGida/Alert.hpp>
#include <ImGida/Button.hpp>
#include <ImGida/Theme.hpp>

void AlertAction(const ImGida::Theme& base, float scale) {
    using namespace ImGida;
    static bool enabled = false;
    auto theme = enabled ? DarkTheme() : base;
    theme.mediumFont = base.mediumFont;
    ThemeScope scope(theme, scale);
    Alert(
        "appearance", enabled ? "Dark mode is enabled" : "Dark mode is now available",
        enabled ? "Dark mode is active for this preview."
                : "Enable it under your profile settings to get started.",
        AlertVariant::Default, [] {
            if (Button("toggle", enabled ? "Disable" : "Enable", {.size = Size::ExtraSmall, .width = 58}))
                enabled = !enabled;
        }
    );
}
