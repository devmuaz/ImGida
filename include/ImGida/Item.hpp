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
        Muted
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

        /// Optional borrowed texture drawn as a square above the row, spanning the content width.
        ImTextureRef header{};

        /// Muted inline text following the title when space permits.
        std::string_view titleSuffix{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Compose a row with leading media and independently interactive actions. The row itself is passive.
    ///
    /// @param id Stable ID for the item, unique in the current ImGui ID scope.
    /// @param title Single-line heading. Long titles are shortened to fit.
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

    /// Make the entire row one pointer and keyboard target. Use decorative content in both slots. With
    /// ItemSize::Menu, activation closes the current popup.
    ///
    /// @param id Stable ID for the item, unique in the current ImGui ID scope.
    /// @param title Single-line heading. Long titles are shortened to fit.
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
    /// @param image Borrowed texture for the thumbnail.
    /// @param side Square side in logical pixels, limited by the available width.
    void ItemImage(ImTextureRef image, float side = 40);

} // namespace ImGida
