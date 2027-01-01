#include <ImGida/Navigation.hpp>
#include <ImGida/Behavior.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>

#include "detail/Primitives.hpp"

#include <algorithm>

namespace ImGida {
    void Sidebar(std::string_view id, const Content& contents, const SidebarOptions& options) {
        const ComponentScope scope(Component::Sidebar, options.style);
        const auto& theme = scope.GetTheme();
        const auto& style = scope.GetStyle();
        const float inset = theme.spacing.medium;
        ScrollArea(
            id, contents,
            {.width = style.width.value_or(options.width),
             .height = style.height.value_or(options.height),
             .padding = style.padding.value_or(Padding{inset, inset}),
             .gap = style.gap.value_or(theme.spacing.large),
             .style = {.radius = style.radius,
                       .borderWidth = style.borderWidth,
                       .background = theme.surface,
                       .border = theme.border}}
        );
    }

    void NavigationGroup(std::string_view caption, const Content& items, const Style& style) {
        const ComponentScope scope(Component::NavigationGroup, style);
        const float gap = scope.GetStyle().gap.value_or(scope.GetTheme().spacing.small);
        Stack({.gap = gap}, [&] {
            if (!caption.empty())
                Caption(caption, {.style = {.foreground = scope.GetStyle().foreground}});
            if (items)
                items();
        });
    }

    bool NavigationItem(
        std::string_view id,
        std::string_view label,
        bool selected,
        const NavigationItemOptions& options
    ) {
        const ComponentScope scope(Component::NavigationItem, options.style);
        const auto& theme = scope.GetTheme();
        const auto& style = scope.GetStyle();
        const auto& metrics = theme.metrics;
        const float scale = scope.Scale();
        const auto size = options.size.value_or(theme.controlSize);
        const auto& control = Detail::MetricsFor(metrics, size);
        const Detail::FontScope face(nullptr, style.fontSize ? 0.f : Detail::ButtonFontSize(size));
        Detail::Skin skin(id);
        // The row supplies its own rounded focus stroke.
        skin.Color(ImGuiCol_NavCursor, {});
        const float height = Detail::ControlHeight(control, scale);
        const float radius = style.radius.value_or(Detail::ButtonRadius(size, metrics.radius)) * scale;
        const auto state = Behavior::Button(
            "##item", {.width = style.width.value_or(0),
                       .height = height / scale,
                       .disabled = options.disabled,
                       .selected = selected}
        );
        if (!state.visible)
            return state.activated;

        const auto rect = state.bounds;
        const auto colors = style.Resolve(state);
        const Detail::StateOpacity opacity(colors);
        Draw draw;
        if (options.render) {
            draw.Clip(rect, [&] { options.render({state, draw, label, scale, Component::NavigationItem}); });
            if (state.focused && Detail::KeyboardFocusVisible())
                Detail::FocusBorder(rect.min, rect.max, radius, theme.focus, scale);
            return state.activated;
        }
        // Resolve the target before animating so custom state colors keep the same motion.
        const float strength = selected ? (state.pressed   ? .22f
                                           : state.hovered ? .18f
                                                           : .14f)
                                        : (state.pressed   ? .11f
                                           : state.hovered ? .06f
                                                           : 0.f);
        const auto target = colors.background.value_or(theme.accent.resting.background.Alpha(strength));
        const auto fill = Animate("fill", target, theme.motion.fast, theme.motion.easing);
        const auto text = state.disabled                   ? theme.disabled.foreground
                          : selected && !colors.background ? theme.accent.resting.background
                                                           : theme.text;
        const auto ink = ImGui::GetColorU32(colors.foreground.value_or(text));
        const auto glyph =
            options.iconColor && !state.disabled ? ImGui::GetColorU32(*options.iconColor) : ink;
        draw.RoundedRect(rect, fill, radius);
        if (colors.border && metrics.borderWidth > 0)
            draw.Outline(rect, *colors.border, radius, metrics.borderWidth * scale);
        if (state.focused && Detail::KeyboardFocusVisible())
            Detail::FocusBorder(rect.min, rect.max, radius, theme.focus, scale);

        const float iconSize =
            style.iconSize.value_or(Detail::ButtonIconSize(size, false) * metrics.iconSize / 16);
        const float icon = std::min(iconSize * scale, rect.Height());
        const float inset = std::min(control.paddingX * scale, std::max(0.f, (rect.Width() - icon) / 2));
        float left = rect.min.x + inset, right = rect.max.x - inset;
        const float center = rect.Center().y;
        draw.Native().PushClipRect(rect.min, rect.max, true);
        if (options.icon && icon > 0) {
            options.icon(draw.Native(), {left + icon / 2, center}, icon, glyph);
            left += icon + metrics.gap * scale;
        }
        if (options.trailingIcon && icon > 0 && right - left >= icon) {
            options.trailingIcon(draw.Native(), {right - icon / 2, center}, icon, glyph);
            right -= icon + metrics.gap * scale;
        }
        const Detail::Label textLabel(label);
        const auto fitted = textLabel.Fit(std::max(0.f, right - left));
        if (right > left)
            fitted.Draw(
                {left, center - ImGui::GetFontSize() / 2}, {left, rect.min.y, right, rect.max.y}, ink
            );
        draw.Native().PopClipRect();
        if (fitted.truncated)
            textLabel.ShowTooltip();
        return state.activated;
    }
} // namespace ImGida
