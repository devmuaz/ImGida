#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Overview", "", Samples::MarkerOverview, 384, 352},
            {"Variants", "Choose an inline note, a labeled separator or a row with a bottom border.",
             Samples::MarkerVariants, 384, 308},
            {"Status", "Use SpinnerIcon to show work in progress.", Samples::MarkerStatus, 384, 248},
            {"Shimmer", "Set shimmer to animate the text while a response streams in.",
             Samples::MarkerShimmer, 384, 248},
            {"Separator", "Center a date, elapsed time or system note between two lines.",
             Samples::MarkerSeparator, 384, 300},
            {"Border", "Keep status rows left aligned and separate them with a bottom border.",
             Samples::MarkerBorder, 384, 288},
            {"With Icon", "Add a leading icon or use Orientation::Vertical to stack it above the label.",
             Samples::MarkerWithIcon, 384, 356},
            {"Links and Buttons", "Use MarkerButton for actions. Set underline for a link-style label.",
             Samples::MarkerLinksAndButtons, 384, 248},
        };

        constexpr Parameter parameters[] = {
            {"text", "std::string_view", "Required", "UTF-8 label that wraps to the available width."},
            {"variant", "MarkerVariant", "Default", "Default, Separator or Border."},
            {"icon", "Icon", "nullptr", "A 16 px icon or SpinnerIcon in the label color."},
            {"orientation", "Orientation", "Horizontal", "Vertical centers the icon above the label."},
            {"shimmer", "bool", "false", "Sweep a highlight across the label."},
            {"underline", "bool", "false", "Underline the text to indicate a link."},
            {"id", "std::string_view", "MarkerButton only",
             "Stable identity for keyboard and pointer activation."},
        };
    } // namespace

    void DrawMarkerPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Marker",
            "Display a status, system note or labeled divider in a conversation.",
            examples,
            "namespace ImGida {\n"
            "    void Marker(std::string_view text, const MarkerOptions& options);\n"
            "    void Marker(std::string_view text, "
            "MarkerVariant variant = MarkerVariant::Default, "
            "const Content& icon = {});\n"
            "    bool MarkerButton(std::string_view id, std::string_view text, "
            "const MarkerOptions& options = {});\n"
            "}",
            "Marker displays a note. MarkerButton returns true on activation. Handle navigation or "
            "other actions in your application.",
            parameters};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
