#include <ImGida/Button.hpp>
#include <ImGida/Behavior.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Icons.hpp"
#include <ImGida/Spinner.hpp>

#include "detail/Primitives.hpp"

#include <algorithm>
#include <cmath>

namespace ImGida {
    namespace {

        constexpr char widgetId[] = "##ImGidaButton";

        float ResolveRadius(
            const ButtonOptions& options,
            Size size,
            float themeRadius,
            float scale,
            float limit
        ) {
            float radius = themeRadius;
            if (const float* custom = std::get_if<float>(&options.radius)) {
                if (std::isfinite(*custom)) {
                    radius = *custom;
                }
            } else {
                switch (std::get<Radius>(options.radius)) {
                case Radius::Default:
                    radius = Detail::ButtonRadius(size, themeRadius);
                    break;
                case Radius::None:
                    return 0.0f;
                case Radius::Small:
                    radius *= 0.55f;
                    break;
                case Radius::Large:
                    radius *= 1.35f;
                    break;
                case Radius::Full:
                    return limit;
                }
            }
            return std::clamp(radius * scale, 0.0f, limit);
        }

        struct ButtonLayout {
            float padding;
            float diameter;
            float gap;
            float trailingSize;
            ImVec2 keys;
        };

        struct ButtonMeasure {
            float height, diameter, gap, paddingX, naturalWidth, requestedWidth, trailingSize;
            ImVec2 keys;
        };

        ButtonMeasure MeasureButton(const Detail::Label& text, const ButtonOptions& options, Size size) {
            const auto [theme, scale] = Detail::ThemeSelection::Current();
            const bool xs = size == Size::ExtraSmall;
            const bool compact = size == Size::Compact;

            const auto& metrics = Detail::MetricsFor(theme.metrics, size);
            const float height = Detail::ControlHeight(metrics, scale);
            const float icon = CurrentStyle().iconSize.value_or(
                Detail::ButtonIconSize(size, text.Empty()) * theme.metrics.iconSize / 16
            );
            const float diameter = (options.icon ? icon : theme.metrics.indicatorSize) * scale;
            const float gap = (xs || compact ? std::min(4.f, theme.metrics.gap) : theme.metrics.gap) * scale;
            const float indicatorSpace = diameter + gap;
            const float trailingSize = options.trailingIcon && !text.Empty() ? icon * scale : 0.f;
            const float trailingSpace = trailingSize > 0 ? trailingSize + gap : 0.f;
            const float paddingX = metrics.paddingX * scale;
            const float naturalWidth = options.icon && text.Empty()
                                           ? height
                                           : std::ceil(
                                                 text.Width() + 2.0f * paddingX +
                                                 (options.icon ? indicatorSpace : 0.f) + trailingSpace
                                             );
            auto keys = Detail::Keycaps(nullptr, {}, options.keys);
            const float suffix = keys.x > 0 ? keys.x + 8 * scale : 0;
            const float requested = CurrentStyle().width.value_or(options.width);
            const float requestedWidth = requested > 0.0f ? requested * scale : naturalWidth + suffix;
            return {height,         diameter,     gap, paddingX, naturalWidth + suffix,
                    requestedWidth, trailingSize, keys};
        }

        bool DrawContent(
            const Detail::Label& label,
            ButtonLayout layout,
            const Detail::ThemeSelection& selection,
            ButtonState state,
            float rounding,
            const ButtonOptions& options,
            bool popupOpen,
            const Interaction& interaction
        ) {
            const ImVec2 min = ImGui::GetItemRectMin();
            const ImVec2 max = ImGui::GetItemRectMax();
            const auto& [theme, scale] = selection;
            auto colors = Detail::VariantColors(theme, options.variant);
            if (options.state == ButtonState::Disabled) {
                if (options.variant == ButtonVariant::Primary || options.variant == ButtonVariant::Secondary)
                    colors.resting.background = theme.disabled.background;
                colors.resting.foreground = theme.disabled.foreground;
            }
            // Dear ImGui also reports keyboard focus as hover unless we request pointer-only hover.
            const bool hovered = ImGui::IsItemHovered(ImGuiHoveredFlags_NoNavOverride);
            const bool held = state == ButtonState::Ready && ImGui::IsItemActive() && ImGui::IsItemHovered();
            auto fill = held                     ? colors.pressed
                        : (hovered || popupOpen) ? colors.hovered
                                                 : colors.resting.background;
            // Fade the primary surface once. Fading the contrasting ink over it again dulls the label.
            if (state == ButtonState::Busy && options.variant == ButtonVariant::Primary)
                fill.w *= .5f;
            const auto& style = CurrentStyle();
            const auto paint = style.Resolve(interaction);
            fill = paint.background.value_or(fill);
            colors.resting.foreground = paint.foreground.value_or(colors.resting.foreground);
            if (style.animated.value_or(false))
                fill = Animate("##surface", fill, theme.motion.fast, theme.motion.easing);
            auto edge = paint.border.value_or(theme.inputBorder);
            auto& draw = *ImGui::GetWindowDrawList();
            const bool full =
                rounding > 0 && rounding == (max.y - min.y) * .5f && max.x - min.x >= max.y - min.y;
            const float border = options.variant == ButtonVariant::Outline || paint.border
                                     ? theme.metrics.borderWidth * scale
                                     : 0;
            if (const auto corners = Detail::GroupCorners()) {
                Detail::JoinedFrame(min, max, rounding, corners, fill, edge, border);
            } else if (full) {
                Detail::Pill(draw, min, max, ImGui::GetColorU32(fill));
                if (border > 0)
                    Detail::Pill(draw, min, max, ImGui::GetColorU32(edge), border);
            } else {
                draw.AddRectFilled(min, max, ImGui::GetColorU32(fill), rounding);
                if (border > 0)
                    draw.AddRect(min, max, ImGui::GetColorU32(edge), rounding, 0, border);
            }
            if (options.content) {
                options.content({interaction, Draw{}, label.Text(), scale, Component::Button});
                return false;
            }
            const ImU32 color = ImGui::GetColorU32(colors.resting.foreground);

            const auto [padding, diameter, gap, trailingSize, keys] = layout;
            const float suffix = keys.x > 0 ? keys.x + 8 * scale : 0;
            const float trailingSpace = trailingSize > 0 ? trailingSize + gap : 0.f;
            const float available = max.x - min.x - 2.0f * padding - suffix - trailingSpace;

            const bool showIndicator =
                (options.icon || state != ButtonState::Ready) && diameter > 0.0f && diameter <= available &&
                (state != ButtonState::Disabled || options.showDisabledIcon || label.Empty());

            const float labelSpace = std::max(0.0f, available - (showIndicator ? diameter + gap : 0.0f));
            const auto fitted = label.Fit(labelSpace);
            const float indicatorGap = fitted.width > 0.0f ? gap : 0.0f;
            const float leading = showIndicator ? diameter + indicatorGap : 0.0f;
            const float centerY = (min.y + max.y) * 0.5f;
            const float startX = (min.x + max.x - fitted.width - leading - suffix - trailingSpace) * 0.5f;
            const bool trailing =
                options.iconPosition == IconPosition::Trailing && state != ButtonState::Disabled;
            const float x = startX + (trailing ? 0.0f : leading);
            const float y = centerY - ImGui::GetFontSize() * 0.5f;

            fitted.Draw({x, y}, {x, min.y, x + labelSpace, max.y}, color);
            if (options.variant == ButtonVariant::Link && hovered && fitted.width > 0) {
                const float baseline = y + ImGui::GetFontSize();
                draw.AddLine({x, baseline}, {x + fitted.width, baseline}, color, scale);
            }
            if (showIndicator) {
                ImVec2 center{startX + (trailing ? fitted.width + indicatorGap : 0.0f) + diameter * 0.5f,
                              centerY};
                // A disabled container already dims its actions. Keep icon-only actions identifiable.
                const bool keepIcon = options.icon && label.Empty() && state == ButtonState::Disabled &&
                                      (options.state == ButtonState::Ready || !options.showDisabledIcon);
                const Icon icon = state == ButtonState::Ready || keepIcon ? options.icon
                                  : state == ButtonState::Busy            ? SpinnerIcon
                                                                          : Detail::Icons::Disabled;
                icon(draw, center, diameter, color);
            }
            const float endX = startX + fitted.width + leading + trailingSpace;
            if (trailingSize > 0)
                options.trailingIcon(draw, {endX - trailingSize / 2, centerY}, trailingSize, color);
            if (keys.x > 0) {
                KbdGroupOptions caps;
                if (options.variant == ButtonVariant::Primary ||
                    options.variant == ButtonVariant::Secondary) {
                    auto tint = colors.resting.foreground;
                    tint.w *= .18f;
                    caps.colors = ColorPair{tint, colors.resting.foreground};
                }
                Detail::Keycaps(&draw, {endX + suffix - keys.x, centerY - keys.y / 2}, options.keys, caps);
            }
            return fitted.truncated;
        }

    } // namespace

    float ButtonWidth(std::string_view label, const ButtonOptions& options) {
        const ComponentScope scope(Component::Button, options.style, false);
        const auto size = options.size.value_or(scope.GetTheme().controlSize);
        Detail::FontScope face(
            scope.GetTheme().mediumFont, CurrentStyle().fontSize ? 0.f : Detail::ButtonFontSize(size)
        );
        return MeasureButton(Detail::Label(label), options, size).requestedWidth / scope.Scale();
    }

    bool Button(std::string_view id, std::string_view label, const ButtonOptions& options) {
        ComponentScope componentScope(Component::Button, options.style);
        return Detail::ButtonInRegion(id, label, options, ImGui::GetContentRegionAvail().x);
    }

    bool Detail::ButtonInRegion(
        std::string_view id,
        std::string_view label,
        const ButtonOptions& options,
        float room,
        bool popupOpen
    ) {
        const auto selection = Detail::ThemeSelection::Current();
        const auto& [theme, scale] = selection;
        const auto size = options.size.value_or(theme.controlSize);
        Detail::FontScope face(theme.mediumFont, CurrentStyle().fontSize ? 0.f : ButtonFontSize(size));
        const Detail::Label text{label};
        auto [height, diameter, gap, paddingX, naturalWidth, requestedWidth, trailingSize, keys] =
            MeasureButton(text, options, size);
        const float indicatorSpace = diameter + gap;
        const float width = std::clamp(requestedWidth, 1.0f, std::max(1.0f, room));
        const bool hasIndicator = options.state == ButtonState::Disabled
                                      ? options.showDisabledIcon || text.Empty()
                                      : options.icon || options.state == ButtonState::Busy;
        // Drop optional hints before truncating the action or displacing its icon.
        if (width < naturalWidth || keys.y > height)
            keys = {};
        const float minPadding = std::max(0.f, std::min({3.f * scale, width * .1f, paddingX}));
        const float spare = width - text.Width() - (hasIndicator ? indicatorSpace : 0.f);
        if (spare < trailingSize + gap + 2 * minPadding)
            trailingSize = 0;
        const float padding = std::clamp(
            (spare - (trailingSize > 0 ? trailingSize + gap : 0.f)) * .5f, minPadding, std::max(0.f, paddingX)
        );
        const float rounding =
            ResolveRadius(options, size, theme.metrics.radius, scale, std::min(width, height) * 0.5f);

        bool activated;
        bool truncated;
        {
            const bool fade = options.state == ButtonState::Busy && options.variant != ButtonVariant::Primary;
            const ControlScope scope{id, rounding, {}, options.state != ButtonState::Ready, fade ? .5f : 1.f};
            ImGui::PushStyleVarY(ImGuiStyleVar_FramePadding, (height - ImGui::GetFontSize()) * .5f);
            ImGui::AlignTextToFramePadding();
            ImGui::PopStyleVar();
            const ImGuiID expectedId = ImGui::GetID(widgetId);
            activated = ImGui::InvisibleButton(widgetId, {width, height}, ImGuiButtonFlags_EnableNav);
            if (ImGui::GetItemID() != expectedId || !ImGui::IsItemVisible()) {
                return activated && options.state == ButtonState::Ready;
            }
            ButtonState state = options.state;
            if (state == ButtonState::Ready && (ImGui::GetItemFlags() & ImGuiItemFlags_Disabled)) {
                state = ButtonState::Disabled;
            }
            auto input = Behavior::LastItem(activated);
            input.busy = state == ButtonState::Busy;
            input.disabled = state == ButtonState::Disabled;
            input.selected = popupOpen;
            Detail::StateOpacity opacity(CurrentStyle().Resolve(input));
            if (options.render) {
                options.render({input, Draw{}, label, scale, Component::Button});
                return input.activated;
            }
            truncated = DrawContent(
                text, {padding, diameter, gap, trailingSize, keys}, selection, state, rounding, options,
                popupOpen, input
            );
        }

        if (truncated) {
            text.ShowTooltip();
        }
        return activated && options.state == ButtonState::Ready;
    }

} // namespace ImGida
