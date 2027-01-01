#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Background and border for an item row.
    enum class ItemVariant {
        /// Keep the resting background transparent.
        Default,

        /// Draw a border around the row.
        Outline,

        /// Fill the row with the neutral background.
        Muted,

        /// A dense list row with centered media and a single-line description. Hover and selection
        /// use neutral colors, with a fine outline on the selected row.
        List
    };

    /// Spacing and typography presets for item rows.
    enum class ItemSize {
        /// Use the regular row padding and text spacing.
        Default,

        /// Reduce horizontal padding and the gap around media.
        Small,

        /// Reduce padding, description size and line spacing.
        ExtraSmall,

        /// Use a dense layout for menu entries. An ItemButton also supports menu typeahead in this mode.
        Menu
    };

    /// Size, header image and secondary title text for an item.
    struct ItemOptions {
        /// Row spacing and typography preset.
        ItemSize size = ItemSize::Default;

        /// Width in logical pixels. Zero fills the available row.
        float width = 0;

        /// Optional square image spanning the content width above the row. Keep the texture alive
        /// until the renderer has drawn the frame.
        ImTextureRef header{};

        /// Muted inline text following a single-line title when space permits.
        std::string_view titleSuffix{};

        /// Override the active theme and enclosing style scopes for this instance.
        /// With borderWidth set to zero, keyboard focus uses the hover fill unless a focused
        /// background is specified. The inset divider remains independent of row borders.
        Style style{};

        /// Highlight the selected ItemButton. The caller owns selection.
        bool selected = false;

        /// Reserve a known trailing slot width in logical pixels, for example BadgeWidth(label).
        /// Zero reuses the previous measurement.
        float trailingWidth = 0;

        /// Move trailing content below the text if its column would be narrower than this.
        /// Zero keeps trailing content beside the text.
        float minTextWidth = 0;

        /// Optional independent controls at the far right of the row. These stay beside the text
        /// even when the trailing decoration moves below it. Use Row for multiple actions.
        Content actions{};

        /// Reserve space for the independent controls in logical pixels. A zero dimension reuses
        /// the previous measurement. Providing both dimensions avoids a first-frame adjustment.
        Vec2 actionSize{};

        /// Draw a fine inset separator in the gap above the row.
        bool divider = false;

        /// Override the divider alone without tinting row content or outlines.
        std::optional<Color> dividerColor{};

        /// Wrap long titles within the text column and grow the row to fit.
        /// Multi-line titles omit titleSuffix. Description wrapping follows the row variant.
        bool wrapTitle = false;
    };

    /// Scope a common style to a list of Item and ItemButton rows. Create one list per draw,
    /// and call Next once for each row that passes the filter.
    class ItemList {
      public:
        /// Apply a shared item style until this object leaves scope. An optional divider color
        /// supplies the default for rows that do not specify one.
        explicit ItemList(const Style& style = {}, std::optional<Color> dividerColor = {})
            : m_Style(Component::Item, style), m_DividerColor(dividerColor) {
        }

        /// Separate every pair of visible rows, including the rows around a selection.
        [[nodiscard]] ItemOptions Next(ItemOptions row = {}) {
            row.divider = !m_Empty;
            if (!row.dividerColor)
                row.dividerColor = m_DividerColor;
            m_Empty = false;
            return row;
        }

        /// Return true until the first call to Next, including when a filter removes every row.
        [[nodiscard]] bool Empty() const noexcept {
            return m_Empty;
        }

      private:
        StyleScope m_Style;
        std::optional<Color> m_DividerColor;
        bool m_Empty = true;
    };

    /// Compose a row with leading media and independently interactive actions. The row itself is passive.
    ///
    /// @param id Stable ID for the item, unique in the current ImGui ID scope.
    /// @param title Heading shortened to fit unless options.wrapTitle is enabled.
    /// @param description Optional wrapping text below the title.
    /// @param variant Background and border for this row.
    /// @param media Optional callback to draw content to the left of the text.
    /// @param actions Draw trailing controls and handle their actions inside the callback.
    /// @param options Size preset, width, header image and optional title suffix.
    void Item(
        std::string_view id,
        std::string_view title,
        std::string_view description = {},
        ItemVariant variant = ItemVariant::Default,
        const Content& media = {},
        const Content& actions = {},
        const ItemOptions& options = {}
    );

    /// Make the row a pointer and keyboard target. The media and trailing decorations are part of
    /// that target. Controls in options.actions have separate hit areas and focus. With ItemSize::Menu,
    /// activating the row closes the current popup.
    ///
    /// @param id Stable ID for the item, unique in the current ImGui ID scope.
    /// @param title Heading shortened to fit unless options.wrapTitle is enabled.
    /// @param description Optional wrapping text below the title.
    /// @param variant Background and border for this row.
    /// @param media Draw optional leading decoration without interactive controls.
    /// @param trailing Draw optional trailing decoration without interactive controls.
    /// @param options Size preset, width, header image and optional title suffix.
    /// @return True in the frame a pointer or keyboard action activates the control.
    [[nodiscard]] bool ItemButton(
        std::string_view id,
        std::string_view title,
        std::string_view description = {},
        ItemVariant variant = ItemVariant::Default,
        const Content& media = {},
        const Content& trailing = {},
        const ItemOptions& options = {}
    );

    /// Stack related rows within a shared ID scope.
    ///
    /// @param id Stable ID for the item group, unique in the current ImGui ID scope.
    /// @param items Submit the rows in display order.
    /// @param gap Vertical gap in logical pixels between rows.
    void ItemGroup(std::string_view id, const Content& items, float gap = 16);

    /// Draw a rounded square thumbnail in the media slot.
    ///
    /// @param image Borrowed thumbnail texture. Keep it alive until the renderer has drawn the frame.
    /// @param side Square side in logical pixels, limited by the available width.
    void ItemImage(ImTextureRef image, float side = 40);

} // namespace ImGida
