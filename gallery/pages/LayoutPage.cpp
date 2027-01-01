#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Row and Stack", "Choose a copy count. A spacer separates Reset from the other buttons.",
             Samples::LayoutRow},
            {"Flex", "A text field takes the space left by the fixed-width Clear button.",
             Samples::LayoutFlex, 360},
            {"Grid", "Two equal columns collapse into one when each card would be narrower than 148 pixels.",
             Samples::LayoutGrid, 360, 296},
            {"Wrap", "Badges move onto another line when the next one no longer fits.", Samples::LayoutWrap,
             300},
            {"Card and Panel", "A padded container and an inset panel group information inside a card.",
             Samples::LayoutCard, 360, 256},
            {"Scroll Area", "Scroll through the list while the heading stays in place.",
             Samples::LayoutScrollArea, 320, 256},
        };

        constexpr Parameter parameters[] = {
            {"id", "std::string_view", "Required where shown",
             "Stable identity for measurements and child controls."},
            {"children", "Content", "Required", "Submit the contents of the layout once."},
            {"gap", "float", "-1", "Space between siblings. A negative value inherits the style or theme."},
            {"columns", "int", "2", "Maximum column count in a grid."},
            {"minWidth", "float", "0 / 48", "Minimum grid cell or flexible slot width before reflow."},
            {"estimatedWidth", "float", "96",
             "Initial estimate for a wrapping item. Later frames reuse its measured width."},
            {"slots", "span<const FlexSlot>", "Required for Flex",
             "A positive width fixes a slot. Other slots share the remainder by grow weight."},
            {"padding", "Padding", "{-1, -1}",
             "Horizontal and vertical surface insets. Negative values inherit defaults."},
            {"centered", "bool", "false", "Center the surface and scroll overflow inside its bounds."},
            {"margin", "float", "0", "Minimum clearance around a centered surface."},
            {"resetScroll", "bool", "false", "Reset the scrolling region to its origin this frame."},
            {"height", "float", "0",
             "By default a scroll area fills its parent and other surfaces fit their contents."},
        };
    } // namespace

    void DrawLayoutPage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Layout",
            "Arrange controls, group related content and adapt to narrow windows.",
            examples,
            "namespace ImGida {\n"
            "    void Stack(const LayoutOptions& options, const Content& children);\n"
            "    void Row(const LayoutOptions& options, const Content& children);\n"
            "    void Spacer(float extent);\n"
            "    void Wrap(std::string_view id, const WrapOptions& options, const Content& children);\n"
            "    void Grid(std::string_view id, const GridOptions& options, const Content& children);\n"
            "    void Flex(std::string_view id, std::span<const FlexSlot> slots, const FlexOptions& options "
            "= {});\n"
            "    void Card(std::string_view id, const Content& children, const ContainerOptions& options = "
            "{});\n"
            "    void Panel(std::string_view id, const Content& children, const ContainerOptions& options = "
            "{});\n"
            "    void Container(std::string_view id, const Content& children, const ContainerOptions& "
            "options = {});\n"
            "    void ScrollToItem(float alignment = 0.5f);\n"
            "    void ScrollArea(std::string_view id, const Content& children, const ContainerOptions& "
            "options = {});\n"
            "    float AvailableWidth();\n"
            "    float AvailableHeight();\n"
            "}",
            "Direct ImGida controls take one position each. Wrap several controls in a Stack to share a "
            "position.",
            parameters,
            180};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
