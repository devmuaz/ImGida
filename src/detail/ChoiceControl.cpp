#include "ChoiceControl.hpp"
#include <ImGida/Behavior.hpp>
#include "Primitives.hpp"
#include "Icons.hpp"
#include <algorithm>
#include <cmath>

namespace ImGida::Detail {
    namespace {
        struct ChoiceInteraction {
            bool changed;
            bool visible;
            bool hovered;
            bool pressed;
            bool invalid;

            ColorPair Colors(const InteractiveColors& palette, bool selected) const {
                auto input = Behavior::LastItem(changed);
                input.selected = selected;
                input.invalid = invalid;
                const auto paint = CurrentStyle().Resolve(input);
                return {paint.background.value_or(
                            pressed   ? palette.pressed
                            : hovered ? palette.hovered
                                      : palette.resting.background
                        ),
                        paint.foreground.value_or(palette.resting.foreground)};
            }
        };

        // One navigation target covers the control and its label, including a whole choice card.
        ChoiceInteraction Submit(const char* widget, ImVec2 size, const ToggleOptions& options) {
            const ImGuiID expected = ImGui::GetID(widget);
            ImGui::PushItemFlag(ImGuiItemFlags_ButtonRepeat, false);
            const bool activated = ImGui::InvisibleButton(widget, size, ImGuiButtonFlags_EnableNav);
            ImGui::PopItemFlag();
            if (ImGui::GetItemID() != expected)
                return {};

            const bool disabled = (ImGui::GetItemFlags() & ImGuiItemFlags_Disabled) != 0;
            const bool hovered = !disabled && ImGui::IsItemHovered(ImGuiHoveredFlags_NoNavOverride);
            return {activated && !disabled, ImGui::IsItemVisible(), hovered, hovered && ImGui::IsItemActive(),
                    options.invalid && !disabled};
        }

        void DrawCheckbox(
            ImVec2 min,
            ImVec2 max,
            float scale,
            const Theme& theme,
            CheckState value,
            ChoiceInteraction state
        ) {
            auto& draw = *ImGui::GetWindowDrawList();
            const bool marked = value != CheckState::Unchecked;
            const InteractiveColors unmarked{
                {theme.inputFill, theme.text}, theme.neutral.resting.background, theme.neutral.pressed};
            const auto colors = state.Colors(marked ? theme.accent : unmarked, marked);
            const float rounding = theme.metrics.checkboxRadius * scale;
            if (state.invalid)
                ValidationRing(min, max, rounding, scale, theme);
            draw.AddRectFilled(min, max, ImGui::GetColorU32(colors.background), rounding);
            if (!marked) {
                draw.AddRect(
                    min, max, ImGui::GetColorU32(state.invalid ? theme.destructive : theme.inputBorder),
                    rounding, ImDrawFlags_None, theme.metrics.borderWidth * scale
                );
            } else {
                const float side = max.x - min.x;
                const Icon mark = value == CheckState::Indeterminate ? Icons::Indeterminate : Icons::Selected;
                mark(
                    draw, {min.x + side / 2, min.y + side / 2}, side * 14 / 16,
                    ImGui::GetColorU32(colors.foreground)
                );
            }
            if (KeyboardFocusVisible())
                FocusBorder(min, max, rounding, state.invalid ? theme.destructive : theme.focus, scale);
        }

        struct Track {
            float width;
            float height;
            float inset;
        };

        Track TrackFor(const ThemeMetrics& metrics, Size size, float scale) {
            const float ratio = metrics.standard.height > 0
                                    ? MetricsFor(metrics, size).height / metrics.standard.height
                                    : 1.f;
            const float height = metrics.switchHeight * ratio;
            // Snap the small track to 14 logical pixels while keeping the 12-pixel thumb.
            const float snapped = size == Size::ExtraSmall ? std::round(height) : height;
            return {metrics.switchWidth * ratio * scale, snapped * scale,
                    (metrics.switchInset * ratio + (snapped - height) / 2) * scale};
        }

        void DrawSwitch(
            ImVec2 min,
            Track track,
            float scale,
            const Theme& theme,
            bool on,
            ChoiceInteraction state
        ) {
            if (track.width <= 0 || track.height <= 0)
                return;
            auto& draw = *ImGui::GetWindowDrawList();
            const auto colors = state.Colors(on ? theme.accent : theme.switchOff, on);
            const ImVec2 max{min.x + track.width, min.y + track.height};
            const float radius = track.height / 2;
            if (state.invalid)
                ValidationRing(min, max, radius, scale, theme);
            Pill(draw, min, max, ImGui::GetColorU32(colors.background));

            const float target = on ? 1.f : 0.f;
            const float position = Animate("thumb offset", target, theme.motion.fast, theme.motion.easing);
            const ImVec2 thumb{min.x + radius + (track.width - track.height) * position, min.y + radius};
            draw.AddCircleFilled(
                thumb, std::max(0.f, radius - track.inset), ImGui::GetColorU32(colors.foreground),
                CircleSegments
            );
            if (state.invalid)
                Pill(
                    draw, min, max, ImGui::GetColorU32(theme.destructive), theme.metrics.borderWidth * scale
                );
            if (KeyboardFocusVisible())
                FocusBorder(min, max, radius, state.invalid ? theme.destructive : theme.focus, scale);
        }

        void DrawLabel(const Label& text, ImVec2 start, float width, float height, ImVec4 ink) {
            const auto fitted = text.Fit(std::max(0.f, width));
            fitted.Draw(
                {start.x, start.y + (height - ImGui::GetFontSize()) / 2},
                {start.x, start.y, start.x + width, start.y + height}, ImGui::GetColorU32(ink)
            );
            if (fitted.truncated)
                text.ShowTooltip();
        }

        void RadioIndicator(
            ImVec2 center,
            float radius,
            const ThemeSelection& style,
            bool selected,
            const ChoiceInteraction& state,
            bool focused
        ) {
            const auto& [t, s] = style;
            auto& draw = *ImGui::GetWindowDrawList();
            const auto fill = selected        ? t.accent.resting.background
                              : state.hovered ? t.neutral.hovered
                                              : t.inputFill;
            draw.AddCircleFilled(center, radius, ImGui::GetColorU32(fill), CircleSegments);
            if (selected)
                draw.AddCircleFilled(
                    center, radius * .5f, ImGui::GetColorU32(t.accent.resting.foreground), CircleSegments
                );
            if (!selected || focused) {
                const auto border = state.invalid              ? t.destructive
                                    : focused || state.hovered ? t.focus
                                                               : t.inputBorder;
                const float stroke = std::min(radius, (focused ? 1.5f : t.metrics.borderWidth) * s);
                draw.AddCircle(
                    center, radius - stroke * .5f + .5f, ImGui::GetColorU32(border), CircleSegments, stroke
                );
            }
        }
    } // namespace

    bool ToggleControl(
        ToggleKind kind,
        std::string_view id,
        std::string_view label,
        CheckState& value,
        const ToggleOptions& options
    ) {
        const auto [theme, scale] = ThemeSelection::Current();
        const auto size = options.size.value_or(theme.controlSize);
        const auto& metrics = MetricsFor(theme.metrics, size);
        const bool isSwitch = kind == ToggleKind::Switch;
        const FontScope face(
            label.empty() ? nullptr : theme.mediumFont, CurrentStyle().fontSize ? 0.f : ButtonFontSize(size)
        );
        const Label text{label};
        float height = ControlHeight(metrics, scale);
        const float standard = theme.metrics.standard.height;
        const float glyphScale = scale * (standard > 0 ? metrics.height / standard : 1.f);
        const float side = theme.metrics.checkboxSize * glyphScale;
        const Track glyph = isSwitch ? TrackFor(theme.metrics, size, scale) : Track{side, side, 0};
        const float gap =
            text.Empty() ? 0.f : (isSwitch ? theme.metrics.switchGap : theme.metrics.checkboxGap) * scale;
        const float natural = std::ceil(glyph.width + gap + text.Width());
        const float available = std::max(1.f, ImGui::GetContentRegionAvail().x);
        const bool wrap = options.wrapLabel && !text.Empty();
        const float preferred = wrap ? available : natural;
        const float width =
            std::clamp(CurrentStyle().width ? *CurrentStyle().width * scale : preferred, 1.f, available);
        const float offset = glyph.width + gap;
        const float line = std::round(ImGui::GetFontSize() * 1.4f);
        const float textHeight = wrap ? TextBlock(label, width - offset, line, true).y : 0;
        if (wrap)
            height = std::max(height, textHeight + 2 * metrics.paddingY * scale);

        const ControlScope scope{id, theme.metrics.radius * scale, {}, options.disabled, 0.5f};
        const auto state = Submit(isSwitch ? "##ImGidaSwitch" : "##ImGidaCheckbox", {width, height}, options);
        if (state.changed)
            value = value == CheckState::Checked ? CheckState::Unchecked : CheckState::Checked;
        if (!state.visible)
            return state.changed;

        auto input = Behavior::LastItem(state.changed);
        input.selected = value != CheckState::Unchecked;
        input.invalid = state.invalid;
        StateOpacity opacity(CurrentStyle().Resolve(input));
        if (options.render) {
            options.render({input, Draw{}, label, scale, isSwitch ? Component::Switch : Component::Checkbox});
            return state.changed;
        }

        const auto min = ImGui::GetItemRectMin();
        if (glyph.width > 0 && glyph.height > 0) {
            const float fit = std::min({1.f, width / glyph.width, height / glyph.height});
            const ImVec2 top{min.x, min.y + (height - glyph.height * fit) / 2};
            if (isSwitch)
                DrawSwitch(
                    top, {glyph.width * fit, glyph.height * fit, glyph.inset * fit}, scale * fit, theme,
                    value == CheckState::Checked, state
                );
            else
                DrawCheckbox(
                    top, {top.x + side * fit, top.y + side * fit}, glyphScale * fit, theme, value, state
                );
        }
        const auto ink = state.invalid ? theme.destructive : theme.text;
        if (wrap)
            TextBlock(
                label, width - offset, line, true, {min.x + offset, min.y + (height - textHeight) / 2},
                ImGui::GetColorU32(ink)
            );
        else
            DrawLabel(text, {min.x + offset, min.y}, width - offset, height, ink);
        return state.changed;
    }

    bool ToggleBoolean(
        ToggleKind kind,
        std::string_view id,
        std::string_view label,
        bool& checked,
        const ToggleOptions& options
    ) {
        CheckState value = checked ? CheckState::Checked : CheckState::Unchecked;
        if (!ToggleControl(kind, id, label, value, options))
            return false;
        checked = value == CheckState::Checked;
        return true;
    }

    bool ChoiceField(
        FieldKind kind,
        std::string_view id,
        std::string_view label,
        bool& on,
        const SwitchFieldOptions& options
    ) {
        const bool radio = kind == FieldKind::Radio;
        const auto [theme, scale] = ThemeSelection::Current();
        const float available = std::max(1.f, ImGui::GetContentRegionAvail().x);
        const float requested = CurrentStyle().width.value_or(options.width);
        const float width = requested > 0 ? std::clamp(requested * scale, 1.f, available) : available;
        const float padding = options.card ? std::min(11 * scale, width / 4) : 0;
        const auto size = options.control.size.value_or(theme.controlSize);
        auto track = radio ? Track{16 * scale, 16 * scale, 0} : TrackFor(theme.metrics, size, scale);
        if (track.width > width - 2 * padding) {
            const float fit = (width - 2 * padding) / track.width;
            track = {track.width * fit, track.height * fit, track.inset * fit};
        }
        const float column = width - 2 * padding - track.width;
        const float gap = theme.metrics.switchGap * scale;
        const float textWidth = std::max(0.f, column - gap);
        // The helper starts below the track, so it needs less horizontal separation.
        const float helperWidth = std::max(0.f, column - gap / 2);
        const float line = std::round(ImGui::GetFontSize() * 1.5f);
        const float titleLine = std::round(ImGui::GetFontSize() * 20 / 14);
        const bool wrap = options.control.wrapLabel && textWidth > 0 && !label.empty();
        float titleHeight = titleLine;
        if (wrap) {
            FontScope face(theme.mediumFont);
            titleHeight = TextBlock(label, textWidth, titleLine, true).y;
        }
        const float header = std::max(track.height, titleHeight);
        const bool hasDescription = !options.description.empty() && textWidth > 0;
        const float offset = header + (hasDescription ? 2 * scale : 0);
        const float body = (options.card || options.fullRow) && hasDescription
                               ? TextBlock(options.description, helperWidth, line, true).y
                               : 0;
        const float natural = 2 * padding + offset + body;
        const float minimum = options.fullRow && !radio ? MetricsFor(theme.metrics, size).height : 0.f;
        const float height = std::max(natural, CurrentStyle().height.value_or(minimum) * scale);
        const float rounding = theme.metrics.radius * scale;
        const ControlScope scope{id, rounding, {}, options.control.disabled, 0.5f};

        // A plain field keeps its helper text outside the hit target. Cards include the full body.
        const bool separate = hasDescription && !options.card && !options.fullRow;
        if (separate) {
            ImGui::BeginGroup();
            ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 0);
        }
        const auto state = Submit(radio ? "##radio" : "##ImGidaSwitch", {width, height}, options.control);
        if (state.changed)
            on = radio || !on;
        if (state.visible && options.render) {
            auto input = Behavior::LastItem(state.changed);
            input.selected = on;
            input.invalid = state.invalid;
            options.render({input, Draw{}, label, scale, Component::SwitchField});
        } else if (state.visible) {
            const auto min = ImGui::GetItemRectMin(), max = ImGui::GetItemRectMax();
            if (options.card) {
                auto* draw = ImGui::GetWindowDrawList();
                const auto fill = state.pressed         ? theme.neutral.pressed
                                  : state.hovered && on ? theme.neutral.hovered
                                  : on || state.hovered ? theme.neutral.resting.background
                                                        : Color{};
                const auto edge = state.invalid ? theme.destructive : on ? theme.focus : theme.border;
                draw->AddRectFilled(min, max, ImGui::GetColorU32(fill), rounding);
                draw->AddRect(
                    min, max, ImGui::GetColorU32(edge), rounding, 0, theme.metrics.borderWidth * scale
                );
            }
            const ImVec2 start{min.x + padding, min.y + padding + (height - natural) / 2};
            const float right = max.x - padding;
            if (radio) {
                const float r = track.width / 2;
                RadioIndicator({right - r, start.y + header / 2}, r, {theme, scale}, on, state, false);
                if (KeyboardFocusVisible())
                    FocusBorder(min, max, rounding, state.invalid ? theme.destructive : theme.focus, scale);
            } else {
                DrawSwitch(
                    {right - track.width,
                     start.y + (header + (options.fullRow ? body : 0) - track.height) / 2},
                    track, scale, theme, on, state
                );
            }
            {
                FontScope face(theme.mediumFont);
                const auto ink = state.invalid ? theme.destructive : theme.text;
                if (wrap)
                    TextBlock(
                        label, textWidth, titleLine, true, {start.x, start.y + (header - titleHeight) / 2},
                        ImGui::GetColorU32(ink)
                    );
                else
                    DrawLabel(Label(label), start, textWidth, header, ink);
            }
            if ((options.card || options.fullRow) && hasDescription)
                TextBlock(
                    options.description, helperWidth, line, true, {start.x, start.y + offset},
                    ImGui::GetColorU32(theme.mutedText)
                );
        }
        if (separate) {
            ImGui::PopStyleVar();
            ImGui::Dummy(TextBlock(
                options.description, helperWidth, line, true, ImGui::GetCursorScreenPos(),
                ImGui::GetColorU32(theme.mutedText)
            ));
            ImGui::EndGroup();
        }
        return state.changed;
    }

    bool RadioItem(const Option& option, bool selected, const RadioGroupOptions& group, bool card) {
        const ToggleOptions control{.disabled = group.disabled || option.disabled, .invalid = group.invalid};
        const std::string_view description = option.description ? option.description : "";
        if (card)
            return ChoiceField(
                FieldKind::Radio, option.id, option.label, selected,
                {.description = description, .card = true, .width = 0, .control = control}
            );

        const auto [t, s] = ThemeSelection::Current();
        const float room = std::max(1.f, ImGui::GetContentRegionAvail().x);
        const float diameter = std::min(room, 16 * s);
        const float inset = std::min(room, diameter + std::max(0.f, group.labelGap) * s);
        const float textWidth = std::max(0.f, room - inset);
        const float line = std::round(ImGui::GetFontSize() * 1.5f);
        const auto helper = TextBlock(description, textWidth, line, true);
        const bool described = helper.y > 0;
        auto* regular = ImGui::GetFont();
        const FontScope face(described ? t.mediumFont : nullptr);
        const Label label(option.label);
        const float width = std::min(room, inset + std::max(label.Width(), helper.x));
        const float header = std::max(16 * s, ImGui::GetFontSize());
        const float offset = header + (described ? 5 * s : 0);
        const ControlScope scope{option.id, 0, {}, control.disabled, .5f};
        const auto state = Submit("##radio", {width, offset + helper.y}, control);
        if (state.visible) {
            const auto a = ImGui::GetItemRectMin();
            RadioIndicator(
                {a.x + diameter / 2, a.y + header / 2}, diameter / 2, {t, s}, selected, state,
                KeyboardFocusVisible()
            );
            DrawLabel(label, {a.x + inset, a.y}, textWidth, header, state.invalid ? t.destructive : t.text);
            if (described) {
                const FontScope body(regular);
                TextBlock(
                    description, textWidth, line, true, {a.x + inset, a.y + offset},
                    ImGui::GetColorU32(t.mutedText)
                );
            }
        }
        return state.changed;
    }
} // namespace ImGida::Detail
