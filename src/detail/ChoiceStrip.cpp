#include "ChoiceStrip.hpp"
#include "Counter.hpp"
#include <ImGida/Behavior.hpp>
#include "MenuSurface.hpp"
#include "ChoiceList.hpp"
#include "ChoiceControl.hpp"
#include <ImGida/RadioGroup.hpp>
#include <ImGida/ToggleGroup.hpp>
#include "Icons.hpp"
#include <algorithm>

namespace ImGida::Detail {
    namespace {
        float TabPadding(StripKind kind) {
            if (CurrentStyle().padding)
                return std::max(0.f, CurrentStyle().padding->x);
            return kind == StripKind::Tab ? 6.f : 5.f;
        }

        void TabShadow(ImDrawList& draw, ImVec2 a, ImVec2 b, float radius, float s) {
            // A small downward shadow stays inside the track's three-pixel inset.
            for (int i = 2; i >= 0; --i) {
                const float spread = i * s;
                draw.AddRectFilled(
                    {a.x - spread, a.y + s - spread}, {b.x + spread, b.y + s + spread},
                    ImGui::GetColorU32(ImVec4{0, 0, 0, .02f * (3 - i)}), radius + spread
                );
            }
        }
    } // namespace

    Segment DrawSegment(
        std::string_view id,
        std::string_view textValue,
        bool disabled,
        bool selected,
        StripKind kind,
        ButtonVariant variant,
        ImDrawFlags corners,
        Size size,
        Icon icon,
        Orientation orientation,
        const ToggleGroupOptions* group,
        int index,
        float tabWidth,
        const Renderer* render,
        std::string_view badge
    ) {
        Skin skin(id);
        const auto& [t, s] = skin.style;
        const auto& metrics = MetricsFor(t.metrics, size);
        const bool tab = (kind == StripKind::Tab || kind == StripKind::LineTab);
        const bool action = kind == StripKind::Action;
        const bool toggle = kind == StripKind::Toggle;
        const bool outline = variant == ButtonVariant::Outline && !tab;
        const bool button = action || toggle;
        FontScope face(t.mediumFont, button ? ButtonFontSize(size) : 0);
        const float h = group && group->itemSize.y > 0
                            ? group->itemSize.y * s
                            : ControlHeight(metrics, s) - (kind == StripKind::Tab ? 6 * s : 0);
        const float diameter = (button ? ButtonIconSize(size, !group && textValue.empty())
                                : tab  ? t.metrics.iconSize
                                       : 16.f) *
                               s;
        const float gap = (toggle ? std::min(t.metrics.gap, 4.f) : 6.f) * s;
        const float leading = icon ? diameter + (textValue.empty() ? 0.f : gap) : 0;
        const bool iconOnly = button && icon && textValue.empty();
        float inset = toggle && icon ? metrics.paddingX : tab ? TabPadding(kind) : 10.f;
        if (group)
            inset = (group->spacing <= 0 ? 8.f : metrics.paddingX) + (outline ? t.metrics.borderWidth : 0.f);
        const float pad = iconOnly && !group ? (h - leading) * .5f : inset * s;
        const Label label(textValue, group ? Label::Rounding::Down : Label::Rounding::Up);
        const float count = tab ? Counter(badge) : 0;
        const float trailing = count > 0 ? count + gap : 0;
        float width = tabWidth > 0 ? tabWidth : label.Width() + 2 * pad + leading + trailing;
        if (group) {
            disabled |= group->disabled;
            width = group->itemSize.x > 0 ? group->itemSize.x * s : std::max(width, metrics.height * s);
        }
        if (toggle && !group && CurrentStyle().width)
            width = *CurrentStyle().width * s;
        const float w = std::min(skin.Width(0), std::max(1.f, width));
        skin.Color(ImGuiCol_NavCursor, {});
        skin.Var(ImGuiStyleVar_FrameRounding, 8 * s);
        skin.Var(ImGuiStyleVar_DisabledAlpha, .5f);
        ImGui::PushItemFlag(ImGuiItemFlags_ButtonRepeat, false);
        ImGui::BeginDisabled(disabled);
        auto expected = ImGui::GetID("##segment");
        bool activated = ImGui::InvisibleButton("##segment", {w, h}, ImGuiButtonFlags_EnableNav);
        if (toggle && activated)
            selected = !selected;
        bool focused = ImGui::GetItemID() == expected && ImGui::IsItemFocused() &&
                       !(ImGui::GetItemFlags() & ImGuiItemFlags_Disabled);
        if (ImGui::GetItemID() == expected && ImGui::IsItemVisible()) {
            auto input = Behavior::LastItem(activated);
            input.selected = selected;
            StateOpacity opacity(CurrentStyle().Resolve(input));
            if (render && *render) {
                (*render)({input, Draw{}, textValue, s, tab ? Component::Tabs : Component::Toggle});
                ImGui::EndDisabled();
                ImGui::PopItemFlag();
                return {activated, focused};
            }
            const auto paint = CurrentStyle().Resolve(input);
            auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            auto* draw = ImGui::GetWindowDrawList();
            const bool hover = ImGui::IsItemHovered(ImGuiHoveredFlags_NoNavOverride);
            const bool held = ImGui::IsItemActive() && ImGui::IsItemHovered();
            ImVec4 bg{}, fg = tab && !selected && !hover ? t.mutedText : t.text;
            if (action) {
                const auto palette = VariantColors(t, variant);
                bg = held                  ? palette.pressed
                     : (hover || selected) ? palette.hovered
                                           : palette.resting.background;
                fg = palette.resting.foreground;
            } else if (tab) {
                if (kind == StripKind::Tab && selected)
                    bg = t.canvas.x < .5f ? t.neutral.hovered : t.surface;
            } else if (held) {
                bg = t.neutral.pressed;
            } else if (hover) {
                bg = toggle && !selected ? t.neutral.resting.background : t.neutral.hovered;
            } else if (selected) {
                bg = t.neutral.resting.background;
            } else if (outline) {
                bg = t.inputFill;
            }
            bg = paint.background.value_or(bg);
            fg = paint.foreground.value_or(fg);
            const float radius = CurrentStyle().radius         ? *CurrentStyle().radius
                                 : group && group->radius >= 0 ? group->radius
                                 : button                      ? ButtonRadius(size, t.metrics.radius)
                                                               : 8.f;
            const float rounding = std::min(radius * s, std::min(w, h) * .5f);
            if (kind == StripKind::Tab && selected)
                TabShadow(*draw, a, b, rounding, s);
            draw->AddRectFilled(a, b, ImGui::GetColorU32(bg), rounding, corners);
            if (kind == StripKind::LineTab && selected) {
                if (orientation == Orientation::Horizontal)
                    draw->AddRectFilled({a.x, b.y - 2 * s}, b, ImGui::GetColorU32(t.text));
                else
                    draw->AddRectFilled(a, {a.x + 2 * s, b.y}, ImGui::GetColorU32(t.text));
            }
            if (outline || paint.border) {
                // Paint the joining border over the preceding edge without overlapping hit targets.
                auto edge = a;
                if (orientation == Orientation::Horizontal && !(corners & ImDrawFlags_RoundCornersLeft))
                    edge.x -= s;
                if (orientation == Orientation::Vertical && !(corners & ImDrawFlags_RoundCornersTop))
                    edge.y -= s;
                draw->AddRect(
                    edge, b, ImGui::GetColorU32(paint.border.value_or(t.inputBorder)), rounding, corners,
                    t.metrics.borderWidth * s
                );
            }
            if (!action && KeyboardFocusVisible())
                FocusBorder(a, b, rounding, t.focus, s, corners);
            if (group && group->drawItem) {
                draw->PushClipRect(a, b, true);
                group->drawItem(index, selected);
                draw->PopClipRect();
            } else {
                const float room = std::max(0.f, w - 2 * pad - leading);
                const float reserve = room >= trailing + 12 * s ? trailing : 0;
                auto text = label.Fit(room - reserve);
                const float start = (group || (tabWidth > 0 && orientation == Orientation::Horizontal))
                                        ? std::max(0.f, (w - text.width - leading - reserve) / 2)
                                        : pad;
                if (icon && w >= diameter) {
                    const float x = a.x + std::min(start + diameter / 2, w / 2);
                    icon(*draw, {x, (a.y + b.y) / 2}, diameter, ImGui::GetColorU32(fg));
                }
                text.Draw(
                    {a.x + start + leading, (a.y + b.y - ImGui::GetFontSize()) / 2}, {a.x, a.y, b.x, b.y},
                    ImGui::GetColorU32(fg)
                );
                if (reserve > 0) {
                    const Rect area{a, {a.x + start + leading + text.width + reserve, b.y}};
                    Counter(badge, &area);
                }
                if (text.truncated)
                    label.ShowTooltip();
            }
        }
        ImGui::EndDisabled();
        ImGui::PopItemFlag();
        return {activated, focused};
    }

    int Strip(
        std::string_view id,
        Options choices,
        int selected,
        Orientation orientation,
        StripKind kind,
        ButtonVariant variant,
        std::span<std::uint8_t> multi,
        StripOptions options
    ) {
        const auto* more = options.more;
        Skin skin(id);
        const auto& [t, s] = skin.style;
        const bool horizontal = orientation == Orientation::Horizontal;
        const auto* toggles = options.toggles;
        const bool joined = kind == StripKind::Action || (toggles && toggles->spacing <= 0);
        const bool tab = kind == StripKind::Tab || kind == StripKind::LineTab;
        float gap = toggles ? toggles->spacing : 4;
        if (options.radio) {
            if (options.radio->spacing >= 0)
                gap = options.radio->spacing;
            else if (!horizontal)
                gap = options.radioCards ? 8 : 11;
        }
        int picked = -1;
        // Size the track before drawing. This avoids a draw-list channel allocation per tab list.
        const bool track = kind == StripKind::Tab && !choices.empty();
        ImVec2 origin = ImGui::GetCursorScreenPos(), trackSize{};
        float tabWidth = 0;
        if (tab && !choices.empty()) {
            FontScope face(t.mediumFont);
            const float pad = track ? 3 * s : 0;
            const float available = std::max(1.f, skin.Width(0) - 2 * pad);
            const float rowHeight = ControlHeight(MetricsFor(t.metrics, options.size), s) - 2 * pad;
            const float count = static_cast<float>(choices.size());
            gap = std::max(0.f, CurrentStyle().gap.value_or(track ? 0.f : 6.f));
            if (horizontal)
                gap = std::min(gap, available / (2 * count * s));
            const float gaps = (count - 1) * gap * s;
            for (const auto& choice : choices) {
                const float icon = choice.icon ? t.metrics.iconSize + (*choice.label ? 6.f : 0.f) : 0.f;
                const float countWidth = Counter(choice.badge);
                const float width = Label(choice.label).Width() + (2 * TabPadding(kind) + icon) * s +
                                    (countWidth > 0 ? countWidth + 6 * s : 0.f);
                trackSize.x = horizontal ? trackSize.x + width : std::max(trackSize.x, width);
            }
            // Vertical triggers span the widest label. Give every horizontal tab
            // a hit target even when the labels cannot fit at their natural widths.
            if (options.fillWidth)
                trackSize.x = available;
            if (!horizontal)
                tabWidth = std::min(available, trackSize.x);
            else if (options.fillWidth || trackSize.x + gaps > available)
                tabWidth = (available - gaps) / count;
            trackSize.x = std::min(available, trackSize.x) + 2 * pad;
            trackSize.y = (horizontal ? rowHeight : rowHeight * count + gaps) + 2 * pad;
        }
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, joined ? ImVec2{} : ImVec2{gap * s, gap * s});
        if (track) {
            ImGui::GetWindowDrawList()->AddRectFilled(
                origin, {origin.x + trackSize.x, origin.y + trackSize.y},
                ImGui::GetColorU32(t.neutral.resting.background), t.metrics.radius * s
            );
            ImGui::SetCursorScreenPos({origin.x + 3 * s, origin.y + 3 * s});
        }
        ImGui::BeginGroup();

        // Moving backward can target an item already submitted this frame.
        // Apply focus on the next pass so both directions behave the same way.
        int pendingFocus = -1;
        ImGuiStorage* store = ImGui::GetStateStorage();
        auto focusKey = ImGui::GetID("nextFocus");
        int focusTarget = store->GetInt(focusKey, -1);

        for (int i = 0; i < static_cast<int>(choices.size()); ++i) {
            if (horizontal && i > 0)
                ImGui::SameLine();
            if (i == focusTarget && !choices[i].disabled && !(options.radio && options.radio->disabled))
                ImGui::SetKeyboardFocusHere();
            ImDrawFlags corners = ImDrawFlags_RoundCornersAll;
            if (joined && (choices.size() > 1 || more)) {
                corners = ImDrawFlags_RoundCornersNone;
                if (i == 0)
                    corners = horizontal ? ImDrawFlags_RoundCornersLeft : ImDrawFlags_RoundCornersTop;
                if (i + 1 == static_cast<int>(choices.size()) && !more)
                    corners = horizontal ? ImDrawFlags_RoundCornersRight : ImDrawFlags_RoundCornersBottom;
            }
            const auto& choice = choices[i];
            const auto item =
                options.radio
                    ? Segment{RadioItem(choice, selected == i, *options.radio, options.radioCards),
                              !options.radio->disabled && !choice.disabled && ImGui::IsItemFocused() &&
                                  !(ImGui::GetItemFlags() & ImGuiItemFlags_Disabled)}
                    : DrawSegment(
                          choice.id, choice.label, choice.disabled,
                          multi.empty() ? selected == i : multi[i] != 0, kind, variant, corners, options.size,
                          choice.icon, orientation, toggles, i, tabWidth, options.render, choice.badge
                      );
            if (options.separator && i > 0 && variant != ButtonVariant::Outline && ImGui::IsItemVisible()) {
                const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
                const ImVec2 end = horizontal ? ImVec2{a.x + s, b.y} : ImVec2{b.x, a.y + s};
                ImGui::GetWindowDrawList()->AddRectFilled(a, end, ImGui::GetColorU32(t.border));
            }
            if (item.activated)
                picked = i;
            if (item.focused && kind != StripKind::Action) {
                if (ImGui::IsKeyPressed(horizontal ? ImGuiKey_RightArrow : ImGuiKey_DownArrow))
                    pendingFocus = Next(choices, i, 1);
                if (ImGui::IsKeyPressed(horizontal ? ImGuiKey_LeftArrow : ImGuiKey_UpArrow))
                    pendingFocus = Next(choices, i, -1);
                if (ImGui::IsKeyPressed(ImGuiKey_Home))
                    pendingFocus = Next(choices, -1, 1);
                if (ImGui::IsKeyPressed(ImGuiKey_End))
                    pendingFocus = Next(choices, 0, -1);
                if (pendingFocus >= 0 && kind != StripKind::Toggle)
                    picked = pendingFocus;
            }
        }
        if (more) {
            if (!choices.empty())
                ImGui::SameLine();
            const auto corners =
                choices.empty() ? ImDrawFlags_RoundCornersAll : ImDrawFlags_RoundCornersRight;
            const auto trigger = DrawSegment(
                "##more", "", false, ImGui::IsPopupOpen("content"), kind, variant, corners, options.size,
                Icons::Overflow
            );
            DropdownAtAnchor(skin, trigger.activated, *more, true);
        }
        ImGui::PopStyleVar(); // EndGroup advances by the caller's spacing.
        ImGui::EndGroup();
        if (track) {
            ImGui::SetCursorScreenPos(origin);
            ImGui::Dummy(trackSize);
        }
        if (focusTarget >= 0 || pendingFocus >= 0)
            store->SetInt(focusKey, pendingFocus);
        return picked;
    }

    bool UpdateSelection(int& selected, int pick) {
        if (pick < 0 || selected == pick)
            return false;
        selected = pick;
        return true;
    }
} // namespace ImGida::Detail
