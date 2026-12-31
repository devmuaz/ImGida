#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Theme.hpp>
#include <initializer_list>
#include <optional>
#include <span>
#include <string_view>

namespace ImGida {

    /// Draw a passive keycap. The host handles the shortcut.
    ///
    /// @param key Key label. An empty label takes no space.
    void Kbd(std::string_view key);

    /// Measure one keycap using the current font and theme without drawing it.
    ///
    /// @param key Key label. An empty label takes no space.
    /// @return Width in logical pixels, suitable for reserving an input suffix.
    [[nodiscard]] float KbdWidth(std::string_view key);

    /// Spacing and colors for a row of keycaps.
    struct KbdGroupOptions {
        /// Gap in logical pixels between keycaps or on each side of the separator.
        float gap = 4;

        /// Optional text between adjacent keycaps, such as a plus sign.
        std::string_view separator{};

        /// Optional fill and text colors that override the neutral surface and muted text.
        std::optional<ColorPair> colors{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Measure the entire row without drawing it.
    ///
    /// @param keys Borrowed key labels in display order. Empty labels are skipped.
    /// @param options Spacing, separator and optional keycap colors.
    /// @return Width in logical pixels, including separators and gaps, or zero for no visible keys.
    [[nodiscard]] float KbdGroupWidth(
        std::span<const std::string_view> keys,
        const KbdGroupOptions& options = {}
    );

    /// Draw a row of passive keycaps from a span of labels.
    ///
    /// @param keys Borrowed key labels in display order. Empty labels are skipped.
    /// @param options Spacing, separator and optional keycap colors.
    void KbdGroup(std::span<const std::string_view> keys, const KbdGroupOptions& options = {});

    /// Draw a row of passive keycaps from an inline list of labels.
    ///
    /// @param keys Borrowed key labels in display order. Empty labels are skipped.
    /// @param options Spacing, separator and optional keycap colors.
    inline void KbdGroup(std::initializer_list<std::string_view> keys, const KbdGroupOptions& options = {}) {
        KbdGroup(std::span<const std::string_view>{keys.begin(), keys.size()}, options);
    }

} // namespace ImGida
