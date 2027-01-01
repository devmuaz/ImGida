#include <ImGida/Typography.hpp>

#include "detail/Primitives.hpp"
#include <ImGida/Behavior.hpp>

#include <algorithm>
#include <cmath>

namespace ImGida {
    namespace {
        TextStyle Face(const Theme& theme, Component kind) {
            const auto& faces = theme.typography;
            switch (kind) {
            case Component::Heading:
                return {faces.heading.font ? faces.heading.font : theme.mediumFont, faces.heading.size};
            case Component::Paragraph:
                return faces.paragraph;
            case Component::Caption:
                return faces.caption;
            case Component::Code:
                return faces.code;
            case Component::Link:
                return faces.link;
            default:
                // The component scope already applied the body font, including inherited changes.
                return {};
            }
        }

        bool RenderText(
            Component kind,
            std::string_view id,
            std::string_view text,
            const TypographyOptions& options
        ) {
            if (text.empty())
                return false;
            ComponentScope scope(kind, options.style);
            const auto& theme = scope.GetTheme();
            const auto& style = scope.GetStyle();
            const float scale = scope.Scale();
            const auto face = Face(theme, kind);
            Detail::FontScope font(style.font ? nullptr : face.font, Detail::RoleSize(face));
            const float em = ImGui::GetFontSize();
            const float line =
                options.lineHeight > 0 ? std::max(em, options.lineHeight * scale) : std::round(em * 20 / 14);

            const bool code = kind == Component::Code;
            const bool link = kind == Component::Link;
            const auto padding = style.padding.value_or(code ? Padding{4, 2} : Padding{});
            const float px = std::max(0.f, padding.x) * scale;
            const float py = std::max(0.f, padding.y) * scale;
            const float width = style.width.value_or(options.width);
            const float room = std::max(1.f, ImGui::GetContentRegionAvail().x);
            const float bound = width > 0 ? std::min(room, width * scale) : room;
            const float available = std::max(1.f, bound - 2 * px);
            const auto measured = Detail::TextBlock(text, available, line, options.wrap);
            const bool natural = width <= 0 && options.align == Alignment::Start;
            const float w = natural ? std::min(bound, std::max(1.f, measured.x + 2 * px)) : bound;
            const float h = std::max(measured.y + 2 * py, style.height.value_or(0) * scale);

            Interaction item;
            if (link) {
                item = Behavior::Button(id, {.width = w / scale, .height = h / scale});
                if (item.hovered)
                    ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
            } else {
                ImGui::Dummy({w, h});
                item = Behavior::LastItem();
            }
            if (!item.visible)
                return item.activated;
            const auto colors = style.Resolve(item);
            const Detail::StateOpacity opacity(colors);

            Draw draw;
            if (options.render) {
                options.render({item, draw, text, scale, kind});
                return item.activated;
            }

            const auto& bounds = item.bounds;
            const float radius = style.radius.value_or(code ? theme.metrics.radius * .5f : 0) * scale;
            if (code || colors.background)
                draw.RoundedRect(
                    bounds, colors.background.value_or(theme.neutral.resting.background), radius
                );
            if (colors.border || style.borderWidth)
                draw.Outline(
                    bounds, colors.border.value_or(theme.border), radius,
                    style.borderWidth.value_or(theme.metrics.borderWidth) * scale
                );
            const auto ink =
                colors.foreground.value_or(kind == Component::Caption ? theme.mutedText : theme.text);
            const float alignment = options.align == Alignment::End      ? 1.f
                                    : options.align == Alignment::Center ? .5f
                                                                         : 0.f;
            const Vec2 pos{bounds.min.x + px, bounds.min.y + (h - measured.y) * .5f};
            draw.Clip(bounds, [&] {
                Detail::AlignedTextBlock(
                    text, available, line, options.wrap, pos, ImGui::GetColorU32(ink), alignment,
                    link ? scale : 0
                );
            });
            return item.activated;
        }
    } // namespace

    float TextWidth(std::string_view text, const TypographyOptions& options) {
        if (text.empty())
            return 0;
        const ComponentScope scope(Component::Text, options.style, false);
        const auto& style = scope.GetStyle();
        const float width = style.width.value_or(options.width);
        if (width > 0)
            return width;
        const float padding = std::max(0.f, style.padding.value_or(Padding{}).x);
        return ImGui::CalcTextSize(text.data(), text.data() + text.size()).x / scope.Scale() + 2 * padding;
    }

    void Text(std::string_view text, const TypographyOptions& options) {
        RenderText(Component::Text, {}, text, options);
    }

    void Heading(std::string_view text, const TypographyOptions& options) {
        RenderText(Component::Heading, {}, text, options);
    }

    void Paragraph(std::string_view text, const TypographyOptions& options) {
        RenderText(Component::Paragraph, {}, text, options);
    }

    void Caption(std::string_view text, const TypographyOptions& options) {
        RenderText(Component::Caption, {}, text, options);
    }

    void Property(std::string_view label, std::string_view value, const PropertyOptions& options) {
        if (label.empty() && value.empty())
            return;
        const ComponentScope scope(Component::Property, options.style);
        const auto& theme = scope.GetTheme();
        const auto& style = scope.GetStyle();
        const float scale = scope.Scale();
        const auto pad = style.padding.value_or(Padding{});
        const float px = std::max(0.f, pad.x) * scale;
        const float py = std::max(0.f, pad.y) * scale;
        const Detail::Skin skin("property");
        const float width = skin.Width(0);
        const float room = std::max(1.f, width - 2 * px);
        const float line = std::round(ImGui::GetFontSize() * 20 / 14);
        const float gap = std::max(0.f, style.gap.value_or(theme.spacing.medium)) * scale;
        const auto left = Detail::TextBlock(label, room, line, true);
        const auto right = Detail::TextBlock(value, room, line, true);
        const bool stack =
            options.stacked || left.y > line || right.y > line || left.x + gap + right.x > room;
        const float contentHeight = stack ? left.y + right.y : std::max(left.y, right.y);
        const float height = std::max(contentHeight + 2 * py, style.height.value_or(0) * scale);
        ImGui::Dummy({width, height});
        const auto item = Behavior::LastItem();
        if (!item.visible)
            return;
        const auto colors = style.Resolve(item);
        const Detail::StateOpacity opacity(colors);
        const auto bounds = item.bounds;
        const float radius = style.radius.value_or(theme.metrics.radius) * scale;
        Draw draw;
        if (colors.background)
            draw.RoundedRect(bounds, *colors.background, radius);
        if (colors.border || style.borderWidth)
            draw.Outline(
                bounds, colors.border.value_or(theme.border), radius,
                style.borderWidth.value_or(theme.metrics.borderWidth) * scale
            );
        Vec2 pos{bounds.min.x + px, bounds.min.y + (height - contentHeight) * .5f};
        draw.Clip(bounds, [&] {
            Detail::TextBlock(
                label, room, line, true, pos, ImGui::GetColorU32(options.labelColor.value_or(theme.mutedText))
            );
            if (stack)
                pos.y += left.y;
            Detail::AlignedTextBlock(
                value, room, line, true, pos, ImGui::GetColorU32(colors.foreground.value_or(theme.text)),
                stack || label.empty() ? 0.f : 1.f
            );
        });
    }

    void Code(std::string_view text, const TypographyOptions& options) {
        RenderText(Component::Code, {}, text, options);
    }

    bool Link(std::string_view id, std::string_view label, const TypographyOptions& options) {
        return RenderText(Component::Link, id, label, options);
    }
} // namespace ImGida
