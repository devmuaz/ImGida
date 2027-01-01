#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Basic", "", Samples::ToggleGroupBasic},
            {"Outline", "Use ToggleVariant::Outline for a border around each option.",
             Samples::ToggleGroupOutline},
            {"Size", "Compare Compact and Standard sizes.", Samples::ToggleGroupSize},
            {"Spacing", "Set spacing to adjust the gap between toggles.", Samples::ToggleGroupSpacing},
            {"Vertical", "Use Orientation::Vertical to stack formatting controls.",
             Samples::ToggleGroupVertical},
            {"Disabled", "", Samples::ToggleGroupDisabled},
            {"Custom", "Draw a font sample and a label inside each toggle.", Samples::ToggleGroupCustom, 320},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required", "Stable group ID within the current ImGui scope."},
            {"choices", "Options", "Required", "Unique IDs, labels, optional icons and disabled states."},
            {"selected", "int&", "Single", "Index of the selected item. Use -1 for no selection."},
            {"pressed", "span<uint8_t>", "Multiple", "One byte per option. Each item toggles independently."},
            {"orientation", "Orientation", "Horizontal", "Horizontal or Vertical."},
            {"variant", "ToggleVariant", "Default", "Choose Outline to add borders."},
            {"size", "optional<Size>", "Theme::controlSize",
             "ExtraSmall, Compact, Standard, Large or Comfortable."},
            {"spacing", "float", "8", "Gap in logical pixels. Zero joins the edges."},
            {"disabled", "bool", "false", "Disable the full group and retain its values."},
            {"itemSize", "ImVec2", "{0, 0}", "Override the width or height in logical pixels."},
            {"radius", "float", "-1", "Override the corner radius. Negative uses the size preset."},
            {"drawItem", "void(int, bool)", "Empty",
             "Draw custom content using the item index and pressed state."},
        };
    } // namespace

    void DrawToggleGroupPage(const ImGida::Theme& theme, ImFont* codeFont, float scale, FontWeights weights) {
        static const ExamplePage page{
            "Toggle Group",
            "A set of buttons with single or multiple selection.",
            examples,
            "namespace ImGida {\n"
            "    bool ToggleGroup(std::string_view id, Options choices, int& selected, "
            "Orientation orientation = Orientation::Horizontal, "
            "const ToggleGroupOptions& options = {});\n"
            "    bool ToggleGroup(std::string_view id, Options choices, std::span<std::uint8_t> pressed, "
            "Orientation orientation = Orientation::Horizontal, "
            "const ToggleGroupOptions& options = {});\n"
            "}",
            "Use the arrow keys to move focus and Space or Enter to toggle. Activating a selected item "
            "clears "
            "it. "
            "Both overloads update caller-owned values and return true on change.",
            parameters,
            288};
        page.Draw(theme, codeFont, scale, weights);
    }
} // namespace Gallery
