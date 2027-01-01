#pragma once

/// @file
/// Optional Markdown integration. Include this header explicitly and link the host application to
/// imgui_rich_md. The ImGida umbrella header and core library have no Markdown dependency.
#include <ImGida/Typography.hpp>
#include <imgui_rich_md/rich_md.h>

#include <optional>
#include <string>

namespace ImGida {
    /// Color overrides for a single Markdown call. Note, Tip, Important and Warning callouts keep their
    /// RichMd colors unless overridden here. Caution and error text use the theme's destructive color.
    struct MarkdownOptions {
        /// Link text and underline. Defaults to the theme text color. Also tints Note when supplied.
        std::optional<Color> link{};

        /// Hovered underline. Defaults to the theme's muted text color. Also tints Important when supplied.
        std::optional<Color> linkHovered{};

        /// Label and bar color for Tip callouts.
        std::optional<Color> tip{};

        /// Label and bar color for Warning callouts.
        std::optional<Color> warning{};
    };

    /// Render Markdown as one layout item. The host owns the current RichMd context and configures its
    /// fonts and callbacks for links and images. The adapter applies the active paragraph theme and
    /// restores the previous RichMd style after rendering.
    ///
    /// RichMd::RenderRaw preserves source indentation and skips file transclusion. Without a current
    /// RichMd context, the source appears as a plain wrapping paragraph.
    ///
    /// @param source UTF-8 Markdown borrowed for this call. An empty string takes no space.
    /// @param options Per-call colors for links and callouts.
    inline void Markdown(const std::string& source, const MarkdownOptions& options = {}) {
        if (source.empty())
            return;
        if (!RichMd::GetCurrentContext()) {
            Paragraph(source);
            return;
        }

        ComponentScope scope(Component::Paragraph);
        const auto& theme = scope.GetTheme();
        auto& style = RichMd::GetStyle();
        const auto previous = style;
        style.linkColor = options.link.value_or(theme.text);
        style.linkUnderline = style.linkColor;
        style.linkUnderlineHovered = options.linkHovered.value_or(theme.mutedText);
        const auto text = scope.GetStyle().foreground.value_or(theme.text);
        style.codeColor = text;
        style.quoteBar = theme.mutedText;
        style.kbdBorder = theme.border;
        style.errorColor = theme.destructive;
        if (options.link)
            style.admonitionColors[0] = *options.link;
        if (options.tip)
            style.admonitionColors[1] = *options.tip;
        if (options.linkHovered)
            style.admonitionColors[2] = *options.linkHovered;
        if (options.warning)
            style.admonitionColors[3] = *options.warning;
        style.admonitionColors[4] = theme.destructive;
        style.listItemGap = .25f;
        style.blockGap = .5f;

        ImGui::BeginGroup();
        ImGui::PushStyleColor(ImGuiCol_Text, text);
        ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, theme.spacing.small * scope.Scale());
        ImGui::PushStyleVarX(ImGuiStyleVar_FramePadding, 2 * scope.Scale());
        RichMd::RenderRaw(source);
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor();
        ImGui::EndGroup();
        style = previous;
    }
} // namespace ImGida
