#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Color treatment for the icon and its tile.
    enum class EmptyMediaVariant {
        /// Standard text color on a muted background.
        Default,

        /// Destructive color on a soft tint of the same color, for errors.
        Destructive
    };

    /// Draw a status icon of 16 logical pixels centered in a rounded square twice that size.
    ///
    /// @param icon Glyph for the media slot. A null callback takes no space.
    /// @param variant Theme colors for the glyph and tile.
    void EmptyMedia(Icon icon, EmptyMediaVariant variant = EmptyMediaVariant::Default);

    /// Panel treatment and layout for an empty state.
    struct EmptyOptions {
        /// Draw a rounded, dashed border around the panel.
        bool outline = false;

        /// RGBA panel fill. The default is transparent.
        ImVec4 background{};

        /// Minimum panel height in logical pixels including padding. Zero fits the content.
        float minHeight = 0;

        /// Draw an optional, separately centered row below the actions.
        Content footer{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
        /// Center in the remaining height. Taller content or minHeight may expand the panel.
        bool fillHeight = false;
    };

    /// Center a heading and wrapping description in an empty-state panel.
    ///
    /// @param id Stable ID for the empty state, unique in the current ImGui ID scope.
    /// @param title Heading for the empty state.
    /// @param description Supporting text below the heading.
    /// @param actions Draw optional actions below the text and handle their results.
    /// @param media Draw optional media above the heading, for example with EmptyMedia.
    /// @param options Panel appearance, minimum height and footer content.
    void Empty(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        const Content& actions = {},
        const Content& media = {},
        const EmptyOptions& options = {}
    );

} // namespace ImGida
