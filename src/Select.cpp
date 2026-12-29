#include <ImGida/Select.hpp>
#include <ImGida/Menu.hpp>
#include "detail/MenuSurface.hpp"
#include "detail/ChoiceList.hpp"
#include "detail/Typeahead.hpp"
#include <algorithm>

namespace ImGida {
    namespace {
        bool Valid(Options choices, int index) {
            return index >= 0 && static_cast<std::size_t>(index) < choices.size();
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
            const float popupWidth =
                std::min(options.popupWidth > 0 ? options.popupWidth * s : trigger.x, vp->WorkSize.x);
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
            const auto& [t, s] = skin.style;
            const bool hasValue = Valid(choices, selected);
            Detail::MenuSurface(skin);
            skin.Var(ImGuiStyleVar_PopupBorderSize, 0);
            const int first = options.clearable && hint && *hint ? -1 : 0;
            const Option empty{"##empty", hint ? hint : "", false,
                               choices.empty() ? "" : choices.front().group};
            const float row = std::max(28 * s, ImGui::GetFontSize() + 6 * s);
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
            rows([&](int i, const Option&, bool separate, bool heading) {
                if (separate)
                    total += gap;
                if (heading)
                    total += 24 * s;
                if (i == (hasValue ? selected : first))
                    offset = total;
                total += row;
            });
            total += 4 * s;
            PlaceSelectPopup(
                options, ImGui::GetItemRectMin(), ImGui::GetItemRectSize(), s, row, total, offset, opening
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
                    if (Detail::ChoiceRow(opt, false, checked, false, s, t, 6)) {
                        pick = i;
                        ImGui::CloseCurrentPopup();
                    }
                    const char* name = opt.description && *opt.description ? opt.description : opt.label;
                    Detail::Typeahead::Item(name, !opt.disabled);
                    if (checked && !opt.disabled)
                        ImGui::SetItemDefaultFocus();
                    RevealSelectRow(i);
                });
                ImGui::PopClipRect();
            }
            ImGui::EndPopup();
            if (pick == selected)
                return false;
            selected = pick;
            return true;
        }
    } // namespace

    bool Select(
        std::string_view id,
        Options choices,
        int& selected,
        const char* hint,
        float width,
        const SelectOptions& options
    ) {
        Detail::Skin skin(id);
        skin.Surface();
        const bool open = ImGui::IsPopupOpen("list");
        const bool hasValue = Valid(choices, selected);
        const bool pressed = Detail::PickerTrigger(
            skin, hasValue ? choices[selected].label : hint, !hasValue, width, options.disabled,
            options.invalid, false
        );
        if (!open && !pressed)
            return false;
        if (!open)
            ImGui::OpenPopup("list");
        const bool disabled = (ImGui::GetItemFlags() & ImGuiItemFlags_Disabled) != 0;
        return SelectPopup(skin, choices, selected, hint, options, !open, disabled);
    }
} // namespace ImGida
