#include <ImGida/Badge.hpp>
#include <ImGida/Behavior.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include <algorithm>
#include <cmath>

namespace ImGida {
    namespace {
        // Keep labels with descenders on the same baseline as their neighbors.
        float CapCenter() {
            auto* font = ImGui::GetFontBaked();
            const auto* cap = font->FindGlyphNoFallback('H');
            return cap ? (cap->Y0 + cap->Y1) * .5f * (ImGui::GetFontSize() / font->Size)
                       : ImGui::GetFontSize() * .5f;
        }

        struct StatusLayout {
            Detail::FontScope face;
            Detail::Label label;
            float dot, gap, width;

            StatusLayout(std::string_view text, float scale, const Style& style)
                : face(nullptr, style.fontSize ? 0.f : ImGui::GetStyle().FontSizeBase * (12.f / 14.f)),
                  label(text), dot(style.iconSize.value_or(6) * scale),
                  gap(text.empty() ? 0.f : style.gap.value_or(6) * scale),
                  width(style.width ? *style.width * scale : dot + gap + label.Width()) {
            }
        };

        struct BadgeLayout {
            Detail::FontScope face;
            Detail::Label label;
            float iconSize, gap, textInset, iconInset, natural, requested;

            BadgeLayout(std::string_view text, Icon icon, float scale, const Style& style)
                : face(
                      CurrentTheme().mediumFont,
                      style.fontSize ? 0.f : ImGui::GetStyle().FontSizeBase * (12.f / 14.f)
                  ),
                  // Insets absorb fractional advances without rounding every label up.
                  label(text, Detail::Label::Rounding::Down),
                  iconSize(icon ? style.iconSize.value_or(12) * scale : 0),
                  gap(icon && !text.empty() ? style.gap.value_or(4) * scale : 0),
                  textInset((style.padding ? style.padding->x : 9) * scale),
                  iconInset((style.padding ? style.padding->x : 7) * scale),
                  natural(label.Width() + iconSize + gap + textInset + (icon ? iconInset : textInset)),
                  requested(style.width ? *style.width * scale : natural) {
            }
        };
    } // namespace

    float StatusBadgeWidth(std::string_view text) {
        const ComponentScope scope(Component::Badge, {}, false);
        const StatusLayout layout(text, scope.Scale(), scope.GetStyle());
        return std::max(1.f, layout.width) / scope.Scale();
    }

    void StatusBadge(std::string_view text, Color dotColor, bool tintText) {
        const ComponentScope scope(Component::Badge);
        const auto& style = scope.GetStyle();
        const StatusLayout layout(text, scope.Scale(), style);
        const float width = std::max(1.f, std::min(layout.width, ImGui::GetContentRegionAvail().x));
        const float height =
            std::max({style.height.value_or(18) * scope.Scale(), ImGui::GetFontSize(), layout.dot});
        ImGui::Dummy({width, height});
        if (!ImGui::IsItemVisible())
            return;
        const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        const float center = a.y + height / 2;
        if (layout.dot > 0 && layout.dot <= width)
            ImGui::GetWindowDrawList()->AddCircleFilled(
                {a.x + layout.dot / 2, center}, layout.dot / 2, ImGui::GetColorU32(dotColor)
            );
        const auto left = a.x + layout.dot + layout.gap;
        const auto fitted = layout.label.Fit(std::max(0.f, b.x - left));
        const auto color = style.foreground.value_or(tintText ? dotColor : scope.GetTheme().mutedText);
        fitted.Draw(
            {left, std::floor(center - CapCenter())}, {a.x, a.y, b.x, b.y}, ImGui::GetColorU32(color)
        );
        if (fitted.truncated)
            layout.label.ShowTooltip();
    }

    float BadgeWidth(std::string_view text, Icon icon) {
        const ComponentScope scope(Component::Badge, {}, false);
        const BadgeLayout layout(text, icon, scope.Scale(), scope.GetStyle());
        return std::max(1.f, layout.requested) / scope.Scale();
    }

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
        const auto [face, label, iconSize, gap, textInset, iconInset, natural, requested] =
            BadgeLayout(text, icon, s, style);
        const float h = std::max(style.height.value_or(20) * s, ImGui::GetFontSize() + 2 * s);
        const bool trailing = position == IconPosition::Trailing;
        const float w = std::max(1.f, std::min(ImGui::GetContentRegionAvail().x, requested));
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
            const float textRight = fitted.truncated ? left + fitted.width : b.x;
            fitted.Draw(
                {left, std::floor(a.y + h / 2 - CapCenter())}, {a.x, a.y, textRight, b.y},
                ImGui::GetColorU32(colors.foreground)
            );
            if (fitted.truncated)
                label.ShowTooltip();
        }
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
