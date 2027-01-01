#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

#include <initializer_list>
#include <span>

namespace ImGida {

    /// Remaining width at the cursor in logical pixels, clamped to zero.
    [[nodiscard]] float AvailableWidth();

    /// Remaining height at the cursor in logical pixels, clamped to zero.
    [[nodiscard]] float AvailableHeight();

    /// Dim a group of controls and block interaction without changing their layout or ID scope.
    /// An enclosing disabled group stays disabled even if a nested group passes false.
    /// Modal requests remain pending until enabled. Visible modals ignore Escape and backdrop clicks.
    void Disabled(const Content& content, bool disabled = true);

    /// Spacing shared by Stack and Row. All layout dimensions are in logical pixels.
    struct LayoutOptions {
        /// Space between children. A negative value uses Style::gap or the theme's medium spacing.
        float gap = -1;

        /// Override the enclosing styles for this group.
        Style style{};
    };

    /// Group controls vertically and restore the parent's item spacing afterwards.
    void Stack(const LayoutOptions& options, const Content& children);

    /// Stack children vertically using the current style and theme spacing.
    void Stack(const Content& children);

    /// Lay direct ImGida children on one line at their natural widths. Use Stack to group
    /// several controls or embed ordinary Dear ImGui items as one child.
    void Row(const LayoutOptions& options, const Content& children);

    /// Place children on one line using the current style and theme spacing.
    void Row(const Content& children);

    /// Reserve extra space in logical pixels, horizontally in Row and Wrap or vertically elsewhere.
    void Spacer(float extent);

    /// Reserve an empty item of the given logical size. Each negative axis is clamped to zero.
    void Spacer(Vec2 size);

    /// Spacing and first-frame measurements for a wrapping row.
    struct WrapOptions {
        /// Horizontal and vertical gap. Negative values inherit the style or theme spacing.
        float gap = -1;

        /// Estimated width of each child until its first measurement, in logical pixels.
        float estimatedWidth = 96;

        /// Override the enclosing styles for this wrapping row.
        Style style{};
    };

    /// Wrap direct children to new lines as needed. Reuses each child's last width in source
    /// order so measuring a control never requires invoking its callback a second time.
    void Wrap(std::string_view id, const WrapOptions& options, const Content& children);

    /// Equal-width columns that can adapt to the available space.
    struct GridOptions {
        /// Maximum number of equally sized columns (1 to 512).
        int columns = 2;

        /// Minimum column width in logical pixels before dropping a column. Zero keeps a fixed count.
        float minWidth = 0;

        /// Gap between rows and columns. Negative values inherit the style or theme spacing.
        float gap = -1;

        /// Override the enclosing styles for this grid.
        Style style{};
    };

    /// Advance one cell per direct child. Wrap multiple controls in a Stack to share a cell.
    void Grid(std::string_view id, const GridOptions& options, const Content& children);

    /// A single Flex column. When stacked, each populated slot gets the full row width.
    struct FlexSlot {
        /// Positive values fix the slot width in logical pixels. Other slots share leftover space.
        float width = 0;

        /// Relative share of the leftover width. Nonpositive weights count as one.
        float grow = 1;

        /// Submit controls in an ID scope keyed by slot index. Empty slots act as spacers and
        /// disappear when stacked.
        Content content{};
    };

    /// Row spacing, vertical alignment and stacking policy for Flex.
    struct FlexOptions {
        /// Space between slots. Negative values inherit the style or theme spacing.
        float gap = -1;

        /// Minimum width in logical pixels for each growing slot before stacking all slots vertically.
        float minWidth = 48;

        /// Override the enclosing styles for this row.
        Style style{};

        /// Center each slot against the tallest one, using the previous frame's measurements.
        /// Stacked slots keep their natural height and spacing.
        bool centerVertically = false;
    };

    /// Divide a row between fixed and flexible slots. Slots and their captures need only live
    /// through this call. The row stacks if the slots cannot fit or there are more than 512.
    void Flex(std::string_view id, std::span<const FlexSlot> slots, const FlexOptions& options = {});

    /// Define the fixed and flexible slots inline, in display order.
    void Flex(std::string_view id, std::initializer_list<FlexSlot> slots, const FlexOptions& options = {});

    /// Dimensions and scrolling shared by Container, Panel, Card and ScrollArea.
    struct ContainerOptions {
        /// Width in logical pixels. Zero fills the available width.
        float width = 0;

        /// Height in logical pixels. Zero fits content, except in ScrollArea where it fills the space.
        float height = 0;

        /// Insets in logical pixels. Negative axes inherit style or component defaults.
        Padding padding{-1, -1};

        /// Space between children. Negative values inherit the style or theme spacing.
        float gap = -1;

        /// Allow a horizontal scrollbar when content exceeds the inner width.
        bool horizontalScroll = false;

        /// Override the surface's dimensions, fill, border and spacing.
        Style style{};

        /// Reset both scroll axes before drawing the contents this frame.
        bool resetScroll = false;

        /// Center within the remaining region. Oversized content scrolls inside the surface.
        bool centered = false;

        /// Minimum clearance on each side of a centered surface, in logical pixels.
        float margin = 0;

        /// Reserve this many logical pixels, including padding, from the first frame of an
        /// auto-height surface. Taller contents can still expand it. Ignored for fixed heights
        /// and ScrollArea. Centered surfaces remain bounded by the available region.
        float minHeight = 0;
    };

    /// Transparent region with optional insets. All four containers have their own clipping and ID scope.
    void Container(std::string_view id, const Content& content, const ContainerOptions& options = {});

    /// Raised surface with medium padding.
    void Panel(std::string_view id, const Content& content, const ContainerOptions& options = {});

    /// Outlined surface with large padding.
    void Card(std::string_view id, const Content& content, const ContainerOptions& options = {});

    /// Scrollable viewport. Specify height when siblings should follow it in the same column.
    void ScrollArea(std::string_view id, const Content& content, const ContainerOptions& options = {});

    /// Scroll the current viewport vertically to the last submitted item on the next frame.
    /// Alignment runs from zero (top) through 0.5 (center) to one (bottom).
    void ScrollToItem(float alignment = 0.5f);

} // namespace ImGida
