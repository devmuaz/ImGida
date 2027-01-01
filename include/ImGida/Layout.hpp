#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

#include <initializer_list>
#include <span>

namespace ImGida {

    /// Remaining content space at the cursor in logical pixels, clamped to zero.
    [[nodiscard]] float AvailableWidth();
    [[nodiscard]] float AvailableHeight();

    /// Dim a group of controls and block interaction without changing their layout or ID scope.
    /// An enclosing disabled group stays disabled even if a nested group passes false.
    void Disabled(const Content& content, bool disabled = true);

    /// All distances are logical pixels. A negative gap inherits the style or theme spacing.
    struct LayoutOptions {
        float gap = -1;
        Style style{};
    };

    /// Group controls vertically and restore the parent's item spacing afterwards.
    void Stack(const LayoutOptions& options, const Content& children);
    void Stack(const Content& children);

    /// Lay direct ImGida children on one line at their natural widths. Use Stack to group
    /// several controls or embed ordinary Dear ImGui items as one child.
    void Row(const LayoutOptions& options, const Content& children);
    void Row(const Content& children);

    /// Reserve a fixed gap on the parent's main axis, in addition to the parent's normal spacing.
    void Spacer(float extent);
    void Spacer(Vec2 size);

    struct WrapOptions {
        float gap = -1;

        /// Estimated width of each child until its first measurement, in logical pixels.
        float estimatedWidth = 96;
        Style style{};
    };

    /// Wrap direct children to new lines as needed. Reuses each child's last width in source
    /// order so measuring a control never requires invoking its callback a second time.
    void Wrap(std::string_view id, const WrapOptions& options, const Content& children);

    struct GridOptions {
        /// Maximum number of equally sized columns (1 to 512).
        int columns = 2;

        /// Drop columns as space runs out. Zero keeps a fixed column count.
        float minWidth = 0;
        float gap = -1;
        Style style{};
    };

    /// Advance one cell per direct child. Wrap multiple controls in a Stack to share a cell.
    void Grid(std::string_view id, const GridOptions& options, const Content& children);

    struct FlexSlot {
        /// Set a positive width for a fixed slot. Remaining slots share free space by grow weight.
        float width = 0;
        float grow = 1;

        /// Leave empty for a flexible spacer. Each slot automatically scopes child IDs by index.
        Content content{};
    };

    struct FlexOptions {
        float gap = -1;

        /// Minimum space for each growing slot before stacking all slots vertically.
        float minWidth = 48;
        Style style{};

        /// Center each slot against the tallest one, using the previous frame's measurements.
        /// Stacked slots keep their natural height and spacing.
        bool centerVertically = false;
    };

    /// Divide a row between fixed and flexible slots. A slot can contain multiple controls.
    void Flex(std::string_view id, std::span<const FlexSlot> slots, const FlexOptions& options = {});
    void Flex(std::string_view id, std::initializer_list<FlexSlot> slots, const FlexOptions& options = {});

    struct ContainerOptions {
        /// Zero fills the available width.
        float width = 0;

        /// Zero fits content vertically, except in ScrollArea where zero fills the remaining space.
        float height = 0;

        /// Negative axes inherit style or component defaults.
        Padding padding{-1, -1};
        float gap = -1;
        bool horizontalScroll = false;
        Style style{};
        /// Reset both scroll axes before drawing the contents this frame.
        bool resetScroll = false;

        /// Center within the remaining region. Oversized content scrolls inside the surface.
        bool centered = false;
        /// Minimum clearance on each side of a centered surface, in logical pixels.
        float margin = 0;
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
