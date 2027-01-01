#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "", Samples::ToggleBasic},
            {"Outline", "Use ToggleVariant::Outline for a border. Italic and Bold can both be on.",
             Samples::ToggleOutline},
            {"With Text", "", Samples::ToggleWithText},
            {"Size", "Choose Compact, Standard or Large to change the height of the toggle.",
             Samples::ToggleSize},
            {"Disabled", "", Samples::ToggleDisabled},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable ID unique in the current ImGui scope."},
            {"label", "std::string_view", "Required", "Visible text. Leave empty for a square icon toggle."},
            {"pressed", "bool&", "Required", "Caller-owned state. True means the toggle is on."},
            {"variant", "ToggleVariant", "Default", "Default starts transparent. Outline adds a border."},
            {"size", "optional<Size>", "Theme::controlSize",
             "ExtraSmall, Compact, Standard, Large or Comfortable."},
            {"disabled", "bool", "false", "Dim the toggle and prevent mouse and keyboard changes."},
            {"icon", "Icon", "nullptr", "Optional leading icon, such as Lucide::ImGui::Bookmark."},
            {"render", "Renderer", "{}",
             "Replace the visible control while retaining input and focus handling."},
            {"style", "Style", "{}",
             "Override inherited properties for this instance, including supported interaction states."},
        };
    } // namespace

    void DrawTogglePage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Toggle",
            "A two-state button that stays on until you turn it off.",
            examples,
            "namespace ImGida {\n"
            "    bool Toggle(std::string_view id, std::string_view label, bool& pressed, "
            "ToggleVariant variant = ToggleVariant::Default, "
            "const ToggleOptions& options = {}, Icon icon = nullptr);\n"
            "}",
            "Click or press Space or Enter to toggle. Returns true on change. Set size "
            "and disabled in ToggleOptions.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
