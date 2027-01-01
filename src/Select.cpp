#include <ImGida/Select.hpp>
#include <ImGida/Forms.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Menu.hpp>
#include "detail/MenuSurface.hpp"
#include "detail/ChoiceList.hpp"
#include "detail/Typeahead.hpp"
#include <algorithm>
#include <cmath>

namespace ImGida {
    namespace {
        bool Valid(Options choices, int index) {
            return index >= 0 && static_cast<std::size_t>(index) < choices.size();
        }

        float TriggerWidth(Options choices, int selected, const char* hint, const ComponentScope& scope) {
            const auto* value = Valid(choices, selected) ? &choices[selected] : nullptr;
            const auto* label = value ? value->label : hint;
            const float prefix = value && value->dotColor ? Detail::ChoiceDotWidth(scope.GetTheme()) : 0;
            const float scale = scope.Scale();
            return (Detail::Label(label ? label : "").Width() +
                    (Detail::PickerInsets(scope.GetTheme()) + prefix) * scale) /
                   scale;
        }

        // Keep the native popup's wheel and keyboard scrolling. Reserve a hover target
        // only at edges with more rows, clipping both drawing and pointer hits beneath it.
        void PushListClip(const Detail::ThemeSelection& style) {
            const auto& [theme, scale] = style;
            const auto pos = ImGui::GetWindowPos(), size = ImGui::GetWindowSize();
            const float scroll = ImGui::GetScrollY(), limit = ImGui::GetScrollMaxY();
            const float band = std::min(16 * scale, size.y / 4);
            auto edge = [&](float y, float direction) {
                const ImVec2 center{pos.x + size.x / 2, y};
                const ImVec2 lo{pos.x, y - band / 2}, hi{pos.x + size.x, y + band / 2};
                if (ImGui::IsWindowHovered() && ImGui::IsMouseHoveringRect(lo, hi))
                    ImGui::SetScrollY(scroll + direction * 320 * scale * ImGui::GetIO().DeltaTime);
                const float dy = direction * 2 * scale;
                const ImVec2 points[] = {
                    {center.x - 4 * scale, y - dy}, {center.x, y + dy}, {center.x + 4 * scale, y - dy}};
                ImGui::GetWindowDrawList()->AddPolyline(
                    points, 3, ImGui::GetColorU32(theme.text), ImDrawFlags_None, 1.4f * scale
                );
            };
            float top = pos.y, bottom = pos.y + size.y;
            if (scroll > 0) {
                edge(top + band / 2, -1);
                top += band;
            }
            if (scroll < limit) {
                edge(bottom - band / 2, 1);
                bottom -= band;
            }
            ImGui::PushClipRect({pos.x, top}, {pos.x + size.x, bottom}, true);
        }

        // Native navigation scrolls to the window edge, which includes our arrow bands.
        // Adjust only on a focus change so wheel scrolling remains independent.
        void RevealSelectRow(int index) {
            if (!ImGui::IsItemFocused() || ImGui::GetScrollMaxY() <= 0)
                return;
            auto* storage = ImGui::GetStateStorage();
            const auto key = ImGui::GetID("##focusedRow");
            if (!ImGui::IsWindowAppearing() && storage->GetInt(key, -2) == index)
                return;
            storage->SetInt(key, index);
            if (!ImGui::GetIO().NavVisible)
                return;
            const auto* draw = ImGui::GetWindowDrawList();
            const float above = ImGui::GetItemRectMin().y - draw->GetClipRectMin().y;
            const float below = ImGui::GetItemRectMax().y - draw->GetClipRectMax().y;
            if (above < 0 || below > 0)
                ImGui::SetScrollY(ImGui::GetScrollY() + (above < 0 ? above : below));
        }

        void PlaceSelectPopup(
            const SelectOptions& options,
            float desiredWidth,
            ImVec2 pos,
            ImVec2 trigger,
            float s,
            float row,
            float total,
            float offset,
            bool opening
        ) {
            const auto* vp = ImGui::GetMainViewport();
            const float top = vp->WorkPos.y, bottom = top + vp->WorkSize.y;
            const float cap = options.maxPopupHeight > 0 ? options.maxPopupHeight * s : vp->WorkSize.y;
            float height = std::min({total, std::max(cap, row + 32 * s), vp->WorkSize.y});
            const float aligned = pos.y + (trigger.y - row) / 2 - offset;
            float y = aligned;
            if (options.alignSelected && total > height) {
                // Crop the visible slice at either end of a long list. Moving the whole
                // popup instead would move the first or last item away from its trigger.
                const float visible = std::min(bottom, aligned + total) - std::max(top, aligned);
                height = std::min(height, std::max(3 * row, visible));
            } else if (!options.alignSelected) {
                const float below = bottom - pos.y - trigger.y - 4 * s, above = pos.y - top - 4 * s;
                const bool flip = height > below && above > below;
                height = std::min(height, std::max(row + 32 * s, flip ? above : below));
                y = flip ? pos.y - height - 4 * s : pos.y + trigger.y + 4 * s;
            }
            y = std::clamp(y, top, std::max(top, bottom - height));
            // ImGui snaps window sizes down to whole pixels. Preserve the last glyph at fractional DPI.
            const float popupWidth =
                std::min(desiredWidth > 0 ? std::ceil(desiredWidth * s) : trigger.x, vp->WorkSize.x);
            const float x = std::clamp(pos.x, vp->WorkPos.x, vp->WorkPos.x + (vp->WorkSize.x - popupWidth));
            ImGui::SetNextWindowPos({x, y}, ImGuiCond_Appearing);
            ImGui::SetNextWindowSize({popupWidth, height});
            ImGui::SetNextWindowContentSize({0, total - 8 * s});
            if (opening) {
                const float scroll = options.alignSelected ? y - aligned : offset - (height - row) / 2;
                ImGui::SetNextWindowScroll({0, std::clamp(scroll, 0.f, total - height)});
            }
        }

        bool SelectPopup(
            Detail::Skin& skin,
            Options choices,
            int& selected,
            const char* hint,
            const SelectOptions& options,
            bool opening,
            bool disabled
        ) {
            const auto [t, s] = Detail::ThemeSelection::Current();
            const bool hasValue = Valid(choices, selected);
            Detail::MenuSurface(skin);
            skin.Color(ImGuiCol_PopupBg, t.surface);
            skin.Color(ImGuiCol_Text, t.text);
            skin.Color(ImGuiCol_Border, t.border);
            skin.Var(ImGuiStyleVar_PopupRounding, CurrentStyle().radius.value_or(t.metrics.popupRadius) * s);
            skin.Var(ImGuiStyleVar_PopupBorderSize, 0);
            const int first = options.clearable && hint && *hint ? -1 : 0;
            const Option empty{"##empty", hint ? hint : "", false,
                               choices.empty() ? "" : choices.front().group};
            const float row = std::max(CurrentTheme().metrics.optionHeight * s, ImGui::GetFontSize() + 6 * s);
            const float gap = (options.groupSeparators ? 16 : 8) * s;
            // Measurement and painting must agree on where the placeholder and headers go.
            auto rows = [&](auto visit) {
                std::string_view group;
                for (int i = first; i < static_cast<int>(choices.size()); ++i) {
                    const auto& opt = i < 0 ? empty : choices[i];
                    const bool changed = group != opt.group;
                    group = opt.group;
                    visit(i, opt, changed && i != first, changed && !group.empty());
                }
            };
            float total = 4 * s, offset = total;
            float popupWidth = options.popupWidth;
            const bool measure = options.fitPopup && popupWidth <= 0;
            rows([&](int i, const Option& opt, bool separate, bool heading) {
                if (measure) {
                    const float label = Detail::Label(opt.label).Width();
                    const float extra = opt.description && *opt.description
                                            ? Detail::Label(opt.description).Width() + 8 * s
                                            : 0;
                    const float shortcut =
                        opt.shortcut && *opt.shortcut ? Detail::ShortcutWidth(opt.shortcut) / s + 12 : 0;
                    const float prefix = opt.dotColor ? Detail::ChoiceDotWidth(t) : (opt.icon ? 22 : 0);
                    popupWidth =
                        std::max(popupWidth, (label + extra) / s + 20 + prefix + std::max(22.f, shortcut));
                    if (heading)
                        popupWidth = std::max(popupWidth, Detail::Label(opt.group).Width() / s + 24);
                }
                if (separate)
                    total += gap;
                if (heading)
                    total += 24 * s;
                if (i == (hasValue ? selected : first))
                    offset = total;
                total += row;
            });
            total += 4 * s;
            if (options.footer)
                total += std::max(0.f, options.footerHeight) * s;
            PlaceSelectPopup(
                options, popupWidth, ImGui::GetItemRectMin(), ImGui::GetItemRectSize(), s, row, total, offset,
                opening
            );
            if (!ImGui::BeginPopup("list", ImGuiWindowFlags_NoScrollbar))
                return false;
            int pick = selected;
            if (disabled) {
                ImGui::CloseCurrentPopup();
            } else {
                Detail::MenuShadow();
                Detail::Typeahead typing;
                PushListClip(skin.style);
                rows([&](int i, const Option& opt, bool separate, bool heading) {
                    if (separate) {
                        ImGui::Dummy({1, gap});
                        if (options.groupSeparators) {
                            const float line = ImGui::GetItemRectMin().y + gap / 2;
                            const float left = ImGui::GetWindowPos().x;
                            const ImVec2 end{left + ImGui::GetWindowWidth(), line + s};
                            ImGui::GetWindowDrawList()->AddRectFilled(
                                {left, line}, end, ImGui::GetColorU32(t.border)
                            );
                        }
                    }
                    if (heading)
                        MenuLabel(opt.group);
                    const bool checked = i == (hasValue ? selected : -1);
                    if (Detail::ChoiceRow(opt, false, checked, false, s, t, 6, false, options.item)) {
                        pick = i;
                        ImGui::CloseCurrentPopup();
                    }
                    Detail::Typeahead::Item(opt.label, !opt.disabled, opt.description ? opt.description : "");
                    if (checked && !opt.disabled)
                        ImGui::SetItemDefaultFocus();
                    RevealSelectRow(i);
                });
                if (options.footer)
                    options.footer();
                ImGui::PopClipRect();
            }
            ImGui::EndPopup();
            if (pick == selected)
                return false;
            selected = pick;
            return true;
        }
    } // namespace

    bool PickerButton(std::string_view id, std::string_view value, const PickerButtonOptions& options) {
        ComponentScope scope(Component::Select, options.style);
        Detail::Skin skin(id);
        skin.Surface();
        return Detail::PickerTrigger(
            skin, value.empty() ? options.placeholder : value, value.empty(), options.width, options.disabled,
            options.invalid, false, {}, Component::Select, options.icon, options.trailingIcon
        );
    }

    float SelectTriggerWidth(Options choices, int selected, const char* hint, const SelectOptions& options) {
        const ComponentScope scope(Component::Select, options.style, false);
        const float requested = scope.GetStyle().width.value_or(0);
        return requested > 0 ? requested : TriggerWidth(choices, selected, hint, scope);
    }

    bool Select(
        std::string_view id,
        Options choices,
        int& selected,
        const char* hint,
        float width,
        const SelectOptions& options
    ) {
        ComponentScope componentScope(Component::Select, options.style);
        Detail::Skin skin(id);
        skin.Surface();
        const bool open = ImGui::IsPopupOpen("list");
        const bool hasValue = Valid(choices, selected);
        const auto* label = hasValue ? choices[selected].label : hint;
        if (options.fitContent && width <= 0)
            width = TriggerWidth(choices, selected, hint, componentScope);
        const bool pressed = Detail::PickerTrigger(
            skin, label ? label : "", !hasValue, width, options.disabled, options.invalid, false,
            options.trigger, Component::Select, nullptr, nullptr,
            hasValue ? choices[selected].dotColor : std::nullopt
        );
        if (!open && !pressed)
            return false;
        if (!open)
            ImGui::OpenPopup("list");
        const bool disabled = (ImGui::GetItemFlags() & ImGuiItemFlags_Disabled) != 0;
        ComponentScope popup(Component::Menu, options.popupStyle, false);
        return SelectPopup(skin, choices, selected, hint, options, !open, disabled);
    }

    bool SelectField(
        std::string_view id,
        std::string_view title,
        Options choices,
        int& selected,
        const SelectFieldOptions& options
    ) {
        float width = 0;
        bool changed = false;
        FormRow(
            id, title,
            [&] {
                changed = Select("value", choices, selected, options.placeholder, width, options.control);
            },
            {.description = options.description,
             .minLabelWidth = options.minLabelWidth,
             .disabled = options.control.disabled,
             .style = options.style,
             .measureControl = [&] {
                 width = SelectTriggerWidth(choices, selected, options.placeholder, options.control);
                 return width;
             }}
        );
        return changed;
    }
} // namespace ImGida
