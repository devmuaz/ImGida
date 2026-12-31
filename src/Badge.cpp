#include <ImGida/Badge.hpp>
#include <ImGida/Behavior.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include <algorithm>
#include <cmath>

namespace ImGida {
    static bool DrawBadge(
        std::string_view text,
        ButtonVariant variant,
        Icon icon,
        IconPosition position,
        bool interactive
    ) {
        const auto [t, s] = Detail::ThemeSelection::Current();
        const auto palette = Detail::VariantColors(t, variant);
        ColorPair colors = palette.resting;
        if (variant == ButtonVariant::Outline)
            colors.background = {};
        const auto& style = CurrentStyle();
        ImGui::PushFont(
            t.mediumFont, style.fontSize ? 0.f : ImGui::GetStyle().FontSizeBase * (12.0f / 14.0f)
        );
        // The pill's insets absorb fractional advances without rounding every label up.
        const Detail::Label label(text, Detail::Label::Rounding::Down);
        const float h = std::max(style.height.value_or(20) * s, ImGui::GetFontSize() + 2 * s);
        const float iconSize = icon ? style.iconSize.value_or(12) * s : 0;
        const float gap = icon && !text.empty() ? style.gap.value_or(4) * s : 0;
        const bool trailing = position == IconPosition::Trailing;
        const float textInset = (style.padding ? style.padding->x : 9) * s;
        const float iconInset = (style.padding ? style.padding->x : 7) * s;
        const float padding = textInset + (icon ? iconInset : textInset);
        const float natural = label.Width() + iconSize + gap + padding;
        const float w = std::max(
            1.f, std::min(ImGui::GetContentRegionAvail().x, style.width ? *style.width * s : natural)
        );
        bool activated = false;
        if (interactive)
            activated = ImGui::InvisibleButton("##badge", {w, h}, ImGuiButtonFlags_EnableNav);
        else
            ImGui::Dummy({w, h});
        if (ImGui::IsItemVisible()) {
            auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            auto* draw = ImGui::GetWindowDrawList();
            bool hover = interactive && ImGui::IsItemHovered();
            if (hover)
                colors.background = ImGui::IsItemActive() ? palette.pressed : palette.hovered;
            const auto paint = style.Resolve(Behavior::LastItem(activated));
            Detail::StateOpacity opacity(paint);
            colors.background = paint.background.value_or(colors.background);
            colors.foreground = paint.foreground.value_or(colors.foreground);
            const auto border = paint.border.value_or(t.border);
            const bool outline =
                (variant == ButtonVariant::Outline || paint.border) && t.metrics.borderWidth > 0;
            if (style.radius) {
                Draw canvas(*draw);
                canvas.RoundedRect({a, b}, colors.background, *style.radius * s);
                if (outline)
                    canvas.Outline({a, b}, border, *style.radius * s, t.metrics.borderWidth * s);
            } else {
                Detail::Pill(*draw, a, b, ImGui::GetColorU32(colors.background));
                if (outline)
                    Detail::Pill(*draw, a, b, ImGui::GetColorU32(border), t.metrics.borderWidth * s);
            }
            const float overflow = natural - w;
            const auto fitted = label.Fit(std::max(0.f, label.Width() - overflow));
            const float offset = fitted.width > 0 ? gap : 0;
            const float bias = icon && fitted.width > 0 ? (textInset - iconInset) / 2 : 0;
            const float start = a.x + (w - fitted.width - iconSize - offset) / 2 + (trailing ? bias : -bias);
            const float left = start + (trailing ? 0 : iconSize + offset);
            if (icon && w >= iconSize) {
                const float x = start + iconSize / 2 + (trailing ? fitted.width + offset : 0);
                icon(*draw, {x, a.y + h / 2}, iconSize, ImGui::GetColorU32(colors.foreground));
            }
            if (hover && variant == ButtonVariant::Link)
                draw->AddLine(
                    {left, b.y - 2 * s}, {left + fitted.width, b.y - 2 * s},
                    ImGui::GetColorU32(colors.foreground), s
                );
            // A shared cap line keeps labels with descenders on the same baseline as their neighbors.
            auto* font = ImGui::GetFontBaked();
            const auto* cap = font->FindGlyphNoFallback('H');
            const float textCenter = cap ? (cap->Y0 + cap->Y1) * 0.5f * (ImGui::GetFontSize() / font->Size)
                                         : ImGui::GetFontSize() * 0.5f;
            const float textRight = fitted.truncated ? left + fitted.width : b.x;
            fitted.Draw(
                {left, std::floor(a.y + h / 2 - textCenter)}, {a.x, a.y, textRight, b.y},
                ImGui::GetColorU32(colors.foreground)
            );
            if (fitted.truncated)
                label.ShowTooltip();
        }
        ImGui::PopFont();
        return activated;
    }

    void Badge(std::string_view text, ButtonVariant variant, Icon icon) {
        Badge(text, variant, icon, IconPosition::Leading);
    }

    void Badge(std::string_view text, ButtonVariant variant, Icon icon, IconPosition position) {
        ComponentScope componentScope(Component::Badge);
        DrawBadge(text, variant, icon, position, false);
    }

    bool Badge(std::string_view id, std::string_view text, ButtonVariant variant, Icon icon) {
        return Badge(id, text, variant, icon, IconPosition::Leading);
    }

    bool Badge(
        std::string_view id,
        std::string_view text,
        ButtonVariant variant,
        Icon icon,
        IconPosition position
    ) {
        ComponentScope componentScope(Component::Badge);
        Detail::Skin skin(id);
        return DrawBadge(text, variant, icon, position, true);
    }
} // namespace ImGida
