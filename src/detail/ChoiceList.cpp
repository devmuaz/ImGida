#include "ChoiceList.hpp"
#include <ImGida/Behavior.hpp>
#include "Icons.hpp"
#include <algorithm>
#include <cctype>

namespace ImGida::Detail {
    namespace {
        bool Matches(std::string_view text, std::string_view query) {
            return query.empty() ||
                   std::search(
                       text.begin(), text.end(), query.begin(), query.end(),
                       [](unsigned char a, unsigned char b) { return std::tolower(a) == std::tolower(b); }
                   ) != text.end();
        }
    } // namespace

    bool Match(const Option& o, std::string_view query) {
        return Matches(o.label, query) || (*o.group && Matches(o.group, query));
    }

    int Next(Options options, int from, int direction, std::string_view query) {
        // Walk the original list once so a filtered result keeps its caller-facing index.
        int count = static_cast<int>(options.size());
        if (from < 0 && direction < 0)
            from = 0;
        for (int step = 0; step < count; ++step) {
            from = (from + direction + count) % count;
            if (!options[from].disabled && Match(options[from], query))
                return from;
        }
        return -1;
    }

    bool ChoiceRow(
        const Option& option,
        bool highlight,
        bool checked,
        bool command,
        float scale,
        const Theme& theme,
        float inset,
        bool stacked,
        const Renderer& render,
        Component component
    ) {
        Skin row(option.id);
        row.Var(ImGuiStyleVar_ItemSpacing, {0, 0});
        row.Color(ImGuiCol_HeaderHovered, {});
        row.Color(ImGuiCol_HeaderActive, {});
        row.Color(ImGuiCol_NavCursor, {});
        ImGui::BeginDisabled(option.disabled);
        float height = std::max(
            (command ? theme.metrics.commandHeight : theme.metrics.optionHeight) * scale,
            ImGui::GetFontSize() + 6 * scale
        );
        if (stacked)
            height += 18 * scale;
        const bool clicked =
            ImGui::Selectable("##row", false, ImGuiSelectableFlags_NoAutoClosePopups, {0, height});
        bool hover = ImGui::IsItemHovered(), focus = ImGui::IsItemFocused();
        auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        auto input = Behavior::LastItem(clicked);
        input.selected = checked;
        input.focused = input.focused || highlight;
        const auto paint = CurrentStyle().Resolve(input);
        StateOpacity opacity(paint);
        if (input.visible && render) {
            render({input, Draw{}, option.label, scale, component});
        } else if (input.visible) {
            auto* draw = ImGui::GetWindowDrawList();
            const bool highlighted = highlight || (!command && hover) || (focus && ImGui::GetIO().NavVisible);
            if (highlighted || paint.background)
                draw->AddRectFilled(
                    a, b, ImGui::GetColorU32(paint.background.value_or(theme.menuHighlight)),
                    CurrentStyle().radius.value_or(command ? 10 : 8) * scale
                );
            float leading = option.icon ? (command ? 24 : 22) * scale : 0;
            if (option.dotColor) {
                leading = ChoiceDotWidth(theme) * scale;
                draw->AddCircleFilled(
                    {a.x + (inset + ChoiceDotRadius) * scale, (a.y + b.y) / 2}, ChoiceDotRadius * scale,
                    ImGui::GetColorU32(*option.dotColor)
                );
            } else if (option.icon)
                option.icon(
                    *draw, {a.x + 16 * scale, (a.y + b.y) / 2}, 16 * scale,
                    ImGui::GetColorU32(command ? theme.text : theme.mutedText)
                );
            float space = checked ? 22 * scale : 0;
            if (!checked && *option.shortcut)
                space = Shortcut(
                            *draw, {b.x - 8 * scale, (a.y + b.y) / 2}, option.shortcut,
                            command && highlighted ? theme.text : theme.mutedText
                        ) +
                        12 * scale;
            const float left = a.x + inset * scale + leading;
            if (stacked) {
                const auto clip = ImVec4{a.x, a.y, b.x, b.y};
                const float room = std::max(0.f, b.x - inset * scale - space - left);
                {
                    FontScope title(theme.mediumFont);
                    Label(option.label)
                        .Fit(room)
                        .Draw(
                            {left, a.y + 6 * scale}, clip,
                            ImGui::GetColorU32(paint.foreground.value_or(theme.text))
                        );
                }
                FontScope subtitle(nullptr, ImGui::GetStyle().FontSizeBase * 12 / 14);
                Label(option.description)
                    .Fit(room)
                    .Draw(
                        {left, b.y - 7 * scale - ImGui::GetFontSize()}, clip,
                        ImGui::GetColorU32(theme.mutedText)
                    );
            } else {
                Label text(option.label);
                auto fit = text.Fit(std::max(0.f, b.x - a.x - 2 * inset * scale - space - leading));
                float y = (a.y + b.y - ImGui::GetFontSize()) / 2;
                fit.Draw(
                    {left, y}, {a.x, a.y, b.x, b.y}, ImGui::GetColorU32(paint.foreground.value_or(theme.text))
                );
                if (!command && option.description && *option.description && !fit.truncated) {
                    const float x = left + 8 * scale + fit.width;
                    const float room = b.x - inset * scale - space - x;
                    if (room > 0)
                        Label(option.description)
                            .Fit(room)
                            .Draw(
                                {x, y}, {a.x, a.y, b.x, b.y},
                                ImGui::GetColorU32(highlighted ? theme.text : theme.mutedText)
                            );
                }
            }
            if (checked)
                Icons::Selected(
                    *draw, {b.x - 16 * scale, (a.y + b.y) / 2}, 16 * scale,
                    ImGui::GetColorU32(paint.foreground.value_or(theme.text))
                );
        }
        ImGui::EndDisabled();
        return clicked;
    }

    bool FilterHasFocus() {
        if (ImGui::IsItemActive()) {
            ImGui::SetItemKeyOwner(ImGuiKey_DownArrow);
            ImGui::SetItemKeyOwner(ImGuiKey_UpArrow);
        }
        // Enter can deactivate the editor before the list handles the same key press.
        return ImGui::IsItemActive() || ImGui::IsItemFocused() || ImGui::IsItemDeactivated();
    }

    float PickerInsets(const Theme& theme) {
        return 2 * theme.ControlDimensions().paddingX + theme.metrics.iconSize + 2;
    }

    bool PickerTrigger(
        Skin& skin,
        std::string_view value,
        bool muted,
        float width,
        bool locked,
        bool error,
        bool pressedFill,
        const Renderer& render,
        Component component,
        Icon leading,
        Icon trailing,
        std::optional<Color> dotColor
    ) {
        const auto& [t, s] = skin.style;
        const float w = skin.Width(width), h = ImGui::GetFrameHeight();
        const auto pos = ImGui::GetCursorScreenPos();
        const bool invalid = error && !locked;
        const auto border = invalid ? t.destructive : t.inputBorder;
        skin.Var(ImGuiStyleVar_DisabledAlpha, .5f);
        skin.Color(ImGuiCol_Button, pressedFill ? t.neutral.resting.background : t.inputFill);
        skin.Color(ImGuiCol_Border, border);
        skin.Color(ImGuiCol_NavCursor, {});
        const auto corners = GroupCorners();
        ImGui::BeginDisabled(locked);
        const bool pressed = (corners || render)
                                 ? ImGui::InvisibleButton("##trigger", {w, h}, ImGuiButtonFlags_EnableNav)
                                 : ImGui::Button("##trigger", {w, h});
        const bool disabled = (ImGui::GetItemFlags() & ImGuiItemFlags_Disabled) != 0;
        const bool activated =
            !disabled &&
            (pressed || (ImGui::IsItemFocused() && ImGui::IsKeyPressed(ImGuiKey_DownArrow, false)));
        if (render) {
            auto input = Behavior::LastItem(activated);
            input.invalid = invalid;
            input.selected = !muted;
            if (input.visible)
                render({input, Draw{}, value, s, component});
            ImGui::EndDisabled();
            return activated;
        }
        auto* draw = ImGui::GetWindowDrawList();
        if (corners) {
            const auto fill = ImGui::IsItemActive()    ? t.neutral.pressed
                              : ImGui::IsItemHovered() ? t.neutral.resting.background
                                                       : t.inputFill;
            JoinedFrame(pos, ImGui::GetItemRectMax(), t.metrics.radius * s, corners, fill, border, s);
        }
        Label label(value);
        const float inset = t.ControlDimensions().paddingX;
        const float icon = t.metrics.iconSize;
        const auto ink = ImGui::GetColorU32(t.mutedText);
        const float room = w - PickerInsets(t) * s;
        float prefix = 0;
        if (dotColor && room >= ChoiceDotWidth(t) * s) {
            prefix = ChoiceDotWidth(t) * s;
            draw->AddCircleFilled(
                {pos.x + (inset + ChoiceDotRadius) * s, pos.y + h / 2}, ChoiceDotRadius * s,
                ImGui::GetColorU32(*dotColor)
            );
        } else if (leading && room > (icon + t.metrics.gap) * s) {
            prefix = (icon + t.metrics.gap) * s;
            leading(*draw, {pos.x + (inset + icon / 2) * s, pos.y + h / 2}, icon * s, ink);
        }
        // Converting a measured width to logical pixels and back can lose a fraction of a pixel.
        auto fit = label.Fit(std::max(0.f, room - prefix + .001f));
        fit.Draw(
            {pos.x + inset * s + prefix, pos.y + (h - ImGui::GetFontSize()) / 2},
            {pos.x, pos.y, pos.x + w - (icon + 4) * s, pos.y + h},
            ImGui::GetColorU32(muted ? t.mutedText : t.text)
        );
        if (fit.truncated)
            label.ShowTooltip();
        if (w >= (icon + 8) * s) {
            const Icon glyph = trailing ? trailing : Icons::Expand;
            glyph(*draw, {pos.x + w - (icon / 2 + 8) * s, pos.y + h / 2}, icon * s, ink);
        }
        if (!disabled && KeyboardFocusVisible())
            FocusBorder(
                pos, ImGui::GetItemRectMax(), t.metrics.radius * s,
                invalid ? t.destructive : t.inputFocusBorder, s, corners
            );
        ImGui::EndDisabled();
        return activated;
    }
} // namespace ImGida::Detail
