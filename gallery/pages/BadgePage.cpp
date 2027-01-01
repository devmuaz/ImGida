#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Variants", "Pass a ButtonVariant to change the style. Primary is the default.",
             Samples::BadgeVariants},
            {"With Icon",
             "Icons appear on the left by default. Use IconPosition::Trailing to place one on the right.",
             Samples::BadgeIcon},
            {"With Spinner", "Pass SpinnerIcon to show activity before or after the label.",
             Samples::BadgeSpinner},
            {"Link", "Give the badge an ID and handle activation in your app to open a link.",
             Samples::BadgeLink},
            {"Custom Colors",
             "Pair a tinted background with matching text. Switch themes to compare both palettes.",
             Samples::BadgeColors},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Actions only", "Stable ID unique in the current ImGui scope."},
            {"text / label", "std::string_view", "Required", "Single-line UTF-8 text, shortened to fit."},
            {"variant", "ButtonVariant", "Primary",
             "Primary, Secondary, Destructive, Outline, Ghost or Link."},
            {"icon", "Icon", "nullptr", "A Lucide icon, SpinnerIcon or a custom drawing callback."},
            {"position", "IconPosition", "Leading",
             "Leading or Trailing. Specify the variant and icon first."},
        };
    } // namespace

    void DrawBadgePage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Badge",
            "Show a status, category or count in a compact pill.",
            examples,
            "namespace ImGida {\n"
            "    void Badge(std::string_view text, "
            "ButtonVariant variant = ButtonVariant::Primary, Icon icon = nullptr);\n"
            "    void Badge(std::string_view text, ButtonVariant variant, "
            "Icon icon, IconPosition position);\n\n"
            "    bool Badge(std::string_view id, std::string_view label, "
            "ButtonVariant variant = ButtonVariant::Primary, Icon icon = nullptr);\n"
            "    bool Badge(std::string_view id, std::string_view label, "
            "ButtonVariant variant, Icon icon, IconPosition position);\n"
            "    float BadgeWidth(std::string_view text, Icon icon = nullptr);\n"
            "}",
            "Static badges display text. Add an ID to receive true on the activation frame. Both forms start "
            "at "
            "20 logical pixels high.",
            parameters};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
