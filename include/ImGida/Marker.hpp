#pragma once

#include <ImGida/Style.hpp>

#include <ImGida/Composition.hpp>

namespace ImGida {

    /// Treatment of a status note or conversation divider.
    enum class MarkerVariant {
        /// Display the note without rules.
        Default,

        /// Center the note between horizontal rules.
        Separator,

        /// Draw a rule below the note.
        Border
    };

    /// Presentation for passive and interactive markers.
    struct MarkerOptions {
        /// Style of the note and any dividing rules.
        MarkerVariant variant = MarkerVariant::Default;

        /// Optional glyph tinted to match the label and sized to 16 logical pixels. Use SpinnerIcon for a
        /// rotating arc.
        Icon icon = nullptr;

        /// Place the icon before the text horizontally or centered above it vertically.
        Orientation orientation = Orientation::Horizontal;

        /// Animate a highlight across the label for as long as this flag is true. The host controls the
        /// underlying operation.
        bool shimmer = false;

        /// Draw a line under the label for a link-style action.
        bool underline = false;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Draw a muted status note. Separators, bordered notes and vertical markers span the available width.
    ///
    /// @param text Wrapping UTF-8 label for the note.
    /// @param options Divider style, icon, orientation and text effects.
    void Marker(std::string_view text, const MarkerOptions& options);

    /// Draw a focusable marker and let the host handle its action.
    ///
    /// @param id Stable ID for the marker, unique in the current ImGui ID scope.
    /// @param text Wrapping UTF-8 label for the note.
    /// @param options Divider style, icon, orientation and text effects.
    /// @return True in the frame a pointer or keyboard action activates the control.
    [[nodiscard]] bool MarkerButton(
        std::string_view id,
        std::string_view text,
        const MarkerOptions& options = {}
    );

    /// Draw a horizontal status note with an optional custom leading slot.
    ///
    /// @param text Wrapping UTF-8 label for the note.
    /// @param variant Divider style for the note.
    /// @param icon Draw leading content in a square measuring 16 logical pixels per side, for example a
    ///     Spinner.
    void Marker(
        std::string_view text,
        MarkerVariant variant = MarkerVariant::Default,
        const Content& icon = {}
    );

} // namespace ImGida
