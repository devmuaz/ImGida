#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Skeleton",
             "Reserve space for a profile while it loads. The pulse follows the theme motion setting.",
             Samples::FeedbackSkeleton, 276},
            {"Toast", "Save preferences to display a temporary confirmation in the current layout.",
             Samples::FeedbackToast, 336},
            {"Overlay",
             "Archive a project to show a notification and an Undo action in the lower right corner.",
             Samples::FeedbackOverlay, 0},
        };
        constexpr Parameter parameters[] = {
            {"size", "Vec2", "Required", "Placeholder dimensions. Zero width fills the row."},
            {"visible", "bool&", "Required", "Set true to show the toast. Dismissal clears it."},
            {"duration", "std::chrono::milliseconds", "3500",
             "Time until dismissal. Zero keeps the toast open."},
            {"width", "float", "336", "Preferred toast width."},
            {"showCloseButton", "bool", "true", "Include a dismiss button beside the title."},
            {"inlineNotice", "bool", "false", "Reserve space in the layout for this notice."},
            {"action", "Content", "Empty", "Draw an optional action below the message."},
        };
    } // namespace

    void DrawFeedbackPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Feedback",
            "Show loading placeholders and dismissible notifications.",
            examples,
            "namespace ImGida {\n"
            "    void Skeleton(std::string_view id, Vec2 size, const Style& style = {});\n"
            "    void Toast(std::string_view id, bool& visible, std::string_view title, std::string_view "
            "description = {}, const ToastOptions& options = {});\n"
            "}",
            "Call Toast each frame. Toasts in the same ID scope stack upward. A focused or hovered toast "
            "pauses its timer.",
            parameters,
            224};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
