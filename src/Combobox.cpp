#include <ImGida/Combobox.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/DropdownMenu.hpp>
#include "detail/Icons.hpp"
#include "detail/MenuSurface.hpp"
#include "detail/ChoiceList.hpp"
#include "detail/TextEditor.hpp"
#include <algorithm>

namespace ImGida {
    namespace {
        struct Selection {
            Options choices;
            int index;
            std::span<std::uint8_t> chips;
            bool multiple;

            bool HasValue() const {
                return index >= 0 && static_cast<std::size_t>(index) < choices.size();
            }

            bool Checked(int i) const {
                return multiple ? chips[i] != 0 : index == i;
            }
        };

        // Measure and paint with the same line breaks. Reserve room for a caret even
        // when the last chip reaches the right edge.
        struct ChipLayout {
            ImVec2 editor;
            int last = -1;
            int remove = -1;
        };

        ChipLayout LayoutChips(
            const Selection& selection,
            const Detail::ThemeSelection& style,
            ImVec2 origin,
            float right,
            bool paint
        ) {
            const auto& [t, s] = style;
            if (selection.chips.empty())
                return {origin};
            Detail::FontScope face(t.mediumFont, ImGui::GetStyle().FontSizeBase * 12 / 14);
            auto pos = origin;
            ChipLayout layout{};
            for (int i = 0; i < static_cast<int>(selection.chips.size()); ++i) {
                if (!selection.chips[i])
                    continue;
                const auto& item = selection.choices[i];
                if (!item.disabled)
                    layout.last = i;
                const auto label = Detail::Label(item.label).Fit(std::max(0.f, right - origin.x - 28 * s));
                const float width = std::min(label.width + 28 * s, std::max(1.f, right - origin.x));
                if (pos.x > origin.x && pos.x + width > right)
                    pos = {origin.x, pos.y + 24 * s};
                if (paint) {
                    ImGui::SetCursorScreenPos(pos);
                    ImGui::BeginDisabled(item.disabled);
                    ImGui::PushID(item.id);
                    if (ImGui::InvisibleButton("##remove", {width, 20 * s}, ImGuiButtonFlags_EnableNav))
                        layout.remove = i;
                    const auto end = ImGui::GetItemRectMax();
                    auto* draw = ImGui::GetWindowDrawList();
                    const bool hover = ImGui::IsItemHovered() || Detail::KeyboardFocusVisible();
                    draw->AddRectFilled(
                        pos, end,
                        ImGui::GetColorU32(hover ? t.neutral.hovered : t.neutral.resting.background), 5 * s
                    );
                    label.Draw(
                        {pos.x + 6 * s, pos.y + (20 * s - ImGui::GetFontSize()) / 2},
                        {pos.x, pos.y, end.x, end.y}, ImGui::GetColorU32(t.text)
                    );
                    if (width >= 18 * s)
                        Detail::Icons::Clear(
                            *draw, {end.x - 10 * s, pos.y + 10 * s}, 12 * s, ImGui::GetColorU32(t.mutedText)
                        );
                    ImGui::PopID();
                    ImGui::EndDisabled();
                }
                pos.x += width + 4 * s;
            }
            if (pos.x > origin.x && pos.x + 40 * s > right)
                pos = {origin.x, pos.y + 24 * s};
            layout.editor = pos;
            return layout;
        }

        struct Entry {
            bool activate = false;
            bool typing = false;
            bool edited = false;
            bool clear = false;
            bool toggle = false;
            int remove = -1;
        };

        enum class EntryMode { Closed, Frame, Editor };

        Entry DrawEntry(
            Detail::Skin& skin,
            const Selection& selection,
            std::string& query,
            const char* hint,
            float width,
            const ComboboxOptions& opt,
            EntryMode mode,
            bool filtering = false,
            bool refocus = false
        ) {
            const auto& [t, s] = skin.style;
            const auto a = ImGui::GetCursorScreenPos();
            const float w = skin.Width(width), h = ImGui::GetFrameHeight();
            const bool multi = selection.multiple;
            const bool chips =
                multi && std::any_of(selection.chips.begin(), selection.chips.end(), [](auto value) {
                    return value != 0;
                });
            const float left = a.x + (opt.leadingIcon ? 31 : chips ? 6 : 10) * s;
            const float right = a.x + w - (multi ? 6 : 30) * s;
            const ImVec2 start{left, a.y + (h - 20 * s) / 2};
            const auto layout = LayoutChips(selection, skin.style, start, right, false);
            const ImVec2 b{a.x + w, a.y + h + layout.editor.y - start.y};
            const float radius = t.metrics.radius * s;
            auto* draw = ImGui::GetWindowDrawList();
            Entry entry;
            ImGui::BeginDisabled(opt.disabled);
            ImGui::BeginGroup();
            // While open, the parent owns the frame and its layout. Only the editor
            // contents are drawn in the transparent part of the suggestions popup.
            if (mode != EntryMode::Editor)
                draw->AddRectFilled(
                    a, b, ImGui::GetColorU32(opt.disabled ? t.neutral.resting.background : t.inputFill),
                    radius
                );
            if (mode == EntryMode::Frame) {
                ImGui::Dummy({w, b.y - a.y});
                Detail::FocusBorder(a, b, radius, opt.invalid ? t.destructive : t.inputFocusBorder, s);
                ImGui::EndGroup();
                ImGui::EndDisabled();
                return entry;
            }
            if (chips)
                entry.remove = LayoutChips(selection, skin.style, start, right, true).remove;
            const float cy = a.y + h / 2;
            if (opt.leadingIcon)
                opt.leadingIcon(*draw, {a.x + 17 * s, cy}, 16 * s, ImGui::GetColorU32(t.mutedText));
            const bool showClear = opt.showClear && selection.HasValue();
            if (!multi) {
                const ImVec2 center{b.x - 16 * s, cy};
                ImGui::SetCursorScreenPos({center.x - 11 * s, cy - 11 * s});
                if (ImGui::InvisibleButton("##action", {22 * s, 22 * s})) {
                    entry.clear = showClear;
                    entry.toggle = entry.activate = !showClear;
                }
                if (ImGui::IsItemHovered())
                    draw->AddRectFilled(
                        ImGui::GetItemRectMin(), ImGui::GetItemRectMax(),
                        ImGui::GetColorU32(t.neutral.resting.background), 6 * s
                    );
                (showClear ? Detail::Icons::Clear
                           : Detail::Icons::Expand)(*draw, center, 16 * s, ImGui::GetColorU32(t.mutedText));
            }
            // The selected label is editable but does not filter the list until changed.
            const bool preview = selection.HasValue() && !filtering && query.empty();
            std::string value;
            if (preview)
                value = selection.choices[selection.index].label;
            const bool empty = query.empty();
            const bool clicked = ImGui::IsWindowHovered() && ImGui::IsMouseClicked(0) &&
                                 ImGui::IsMouseHoveringRect(a, b) && !ImGui::IsAnyItemHovered();
            const ImVec2 pos{layout.editor.x, a.y + layout.editor.y - start.y};
            ImGui::SetCursorScreenPos(pos);
            if (!opt.disabled &&
                (refocus || entry.activate || (clicked && !ImGui::IsMouseHoveringRect(pos, {right, b.y}))))
                ImGui::SetKeyboardFocusHere();
            entry.edited = Detail::InlineEditor(
                preview ? value : query,
                {.placeholder = chips ? "" : hint,
                 .width = std::max(1.f, right - pos.x) / s,
                 .disabled = opt.disabled},
                preview
            );
            if (preview && entry.edited)
                query = value;
            entry.typing = Detail::FilterHasFocus();
            entry.activate |= clicked || ImGui::IsItemActivated() || entry.edited ||
                              (entry.typing && (ImGui::IsKeyPressed(ImGuiKey_DownArrow) ||
                                                ImGui::IsKeyPressed(ImGuiKey_UpArrow)));
            if (empty && ImGui::IsItemActive() && ImGui::IsKeyPressed(ImGuiKey_Backspace))
                entry.remove = layout.last;
            const bool invalid = opt.invalid && !opt.disabled;
            if (mode == EntryMode::Closed) {
                if (ImGui::IsItemActive() || Detail::KeyboardFocusVisible())
                    Detail::FocusBorder(a, b, radius, invalid ? t.destructive : t.inputFocusBorder, s);
                else
                    draw->AddRect(
                        a, b, ImGui::GetColorU32(invalid ? t.destructive : t.inputBorder), radius, 0, s
                    );
            }
            ImGui::SetCursorScreenPos(a);
            ImGui::Dummy({w, b.y - a.y});
            ImGui::EndGroup();
            ImGui::EndDisabled();
            return entry;
        }

        struct Suggestions {
            const Selection& selection;
            const ComboboxOptions& opt;
            std::string_view filter;
            float scale;

            // Share the filtered group boundaries and row sizes between sizing and rendering.
            template <typename Visit> float Rows(Visit visit) const {
                float height = 0;
                const float row =
                    std::max(CurrentTheme().metrics.optionHeight * scale, ImGui::GetFontSize() + 6 * scale);
                std::string_view group;
                for (int i = 0; i < static_cast<int>(selection.choices.size()); ++i) {
                    const auto& item = selection.choices[i];
                    if (!Detail::Match(item, filter))
                        continue;
                    const bool changed = group != item.group;
                    group = item.group;
                    const bool divider = changed && height > 0 && opt.groupSeparators;
                    const bool heading = changed && !group.empty();
                    const bool stacked = item.description && *item.description;
                    visit(i, divider, heading, stacked);
                    height += row + ((divider ? 9 : 0) + (heading ? 24 : 0) + (stacked ? 18 : 0)) * scale;
                }
                return height;
            }

            int Draw(ImVec2 size, bool typing, bool reset, bool edited) const {
                const auto& choices = selection.choices;
                const auto& theme = Detail::ThemeSelection::Current().theme;
                auto* store = ImGui::GetStateStorage();
                const auto key = ImGui::GetID("highlight");
                int index = reset ? -1 : store->GetInt(key, -1);
                if (index >= 0 && (index >= static_cast<int>(choices.size()) || choices[index].disabled ||
                                   !Detail::Match(choices[index], filter)))
                    index = -1;
                if (reset && !edited && (!opt.popup || selection.multiple)) {
                    for (int i = 0; i < static_cast<int>(choices.size()); ++i)
                        if (selection.Checked(i) && !choices[i].disabled &&
                            Detail::Match(choices[i], filter)) {
                            index = i;
                            break;
                        }
                }
                const int first = Detail::Next(choices, -1, 1, filter);
                if (edited && opt.autoHighlight && !filter.empty())
                    index = first;
                const bool down = typing && ImGui::IsKeyPressed(ImGuiKey_DownArrow);
                const bool up = typing && ImGui::IsKeyPressed(ImGuiKey_UpArrow);
                if (down || up) {
                    if (index == -1 && !filter.empty())
                        index = first;
                    index = Detail::Next(choices, index, down ? 1 : -1, filter);
                }
                int picked = -1;
                if (typing && (ImGui::IsKeyPressed(ImGuiKey_Enter, false) ||
                               ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false)))
                    picked = index < 0 ? first : index;
                if (reset)
                    ImGui::SetNextWindowScroll({0, 0});
                if (ImGui::BeginChild(
                        "results", size, ImGuiChildFlags_NavFlattened, ImGuiWindowFlags_NoScrollbar
                    )) {
                    const float content = Rows([&](int i, bool divider, bool heading, bool stacked) {
                        const auto& item = choices[i];
                        if (divider)
                            MenuSeparator();
                        if (heading)
                            MenuLabel(item.group);
                        if (Detail::ChoiceRow(
                                item, i == index, selection.Checked(i), false, scale, theme, 6, stacked,
                                opt.item, Component::Combobox
                            ))
                            picked = i;
                        const auto delta = ImGui::GetIO().MouseDelta;
                        if (!item.disabled && ImGui::IsItemHovered() && (delta.x != 0 || delta.y != 0))
                            index = i;
                        if ((up || down || reset) && i == index)
                            ImGui::SetScrollHereY();
                    });
                    if (content == 0) {
                        const auto a = ImGui::GetCursorScreenPos();
                        const auto label = Detail::Label("No results found.").Fit(size.x);
                        label.Draw(
                            {a.x + (size.x - label.width) / 2, a.y + (size.y - ImGui::GetFontSize()) / 2},
                            {a.x, a.y, a.x + size.x, a.y + size.y}, ImGui::GetColorU32(theme.mutedText)
                        );
                        ImGui::Dummy(size);
                    }
                }
                ImGui::EndChild();
                store->SetInt(key, index);
                return picked;
            }
        };

        bool DrawCombobox(
            std::string_view id,
            Selection& selection,
            std::string& query,
            const char* hint,
            float width,
            const ComboboxOptions& opt
        ) {
            Detail::Skin skin(id);
            skin.Surface();
            skin.Var(ImGuiStyleVar_DisabledAlpha, .5f);
            const float s = skin.style.scale;
            const bool popup = opt.popup && !selection.multiple;
            const bool open = ImGui::IsPopupOpen("suggestions");
            auto* store = ImGui::GetStateStorage();
            const auto wasOpen = ImGui::GetID("open");
            const auto filtering = ImGui::GetID("filtering");
            const auto focus = ImGui::GetID("focus");
            if (!open && store->GetBool(wasOpen)) {
                query.clear();
                store->SetBool(filtering, false);
                store->SetBool(wasOpen, false);
            }
            const bool refocus = store->GetBool(focus);
            if (refocus)
                store->SetBool(focus, false);
            // A focused popup owns both the editor and the list. Keeping the active
            // text widget in the parent would raise that window over a reused popup.
            Entry entry;
            if (popup) {
                const auto* text = selection.HasValue() ? selection.choices[selection.index].label : hint;
                entry.activate = Detail::PickerTrigger(
                    skin, text ? text : "", !selection.HasValue(), width, opt.disabled, opt.invalid, open,
                    opt.trigger, Component::Combobox
                );
            } else {
                entry = DrawEntry(
                    skin, selection, query, hint, width, opt, open ? EntryMode::Frame : EntryMode::Closed
                );
            }
            const bool disabled = opt.disabled || (ImGui::GetItemFlags() & ImGuiItemFlags_Disabled);
            auto applyActions = [&] {
                if (disabled)
                    return false;
                if (entry.remove >= 0) {
                    selection.chips[entry.remove] = 0;
                    return true;
                }
                if (entry.clear) {
                    selection.index = -1;
                    query.clear();
                    return true;
                }
                return false;
            };
            if (!open && (disabled || !entry.activate))
                return applyActions();
            if (!open) {
                ImGui::OpenPopup("suggestions");
                store->SetBool(wasOpen, true);
            }
            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            Detail::MenuSurface(skin);
            skin.Var(ImGuiStyleVar_PopupBorderSize, 0);
            const auto* vp = ImGui::GetMainViewport();
            const float below = vp->WorkPos.y + vp->WorkSize.y - b.y, above = a.y - vp->WorkPos.y;
            const float chrome = 8 * s + (popup ? ImGui::GetFrameHeight() + 4 * s : 0);
            const float content = Suggestions{selection, opt, query, s}.Rows([](int, bool, bool, bool) {});
            const float desired =
                std::max(CurrentTheme().metrics.optionHeight * s, std::min(content, opt.maxListHeight * s));
            const bool flip = below < desired + chrome + 5 * s && above > below;
            const float height = std::max(1.f, std::min(desired, (flip ? above : below) - chrome - 5 * s));
            const float w = std::min(opt.popupWidth > 0 ? opt.popupWidth * s : b.x - a.x, vp->WorkSize.x);
            const float x = std::clamp(a.x, vp->WorkPos.x, vp->WorkPos.x + (vp->WorkSize.x - w));
            const ImVec2 list{x, flip ? a.y - 5 * s - height - chrome : b.y + 5 * s};
            const ImVec2 origin = popup ? list : ImVec2{std::min(x, a.x), std::min(list.y, a.y)};
            const float windowWidth = popup ? w : std::max(x + w, b.x) - origin.x;
            skin.Var(ImGuiStyleVar_WindowPadding, {0, 0});
            ImGui::SetNextWindowPos(origin);
            ImGui::SetNextWindowSize({windowWidth, height + chrome + (popup ? 0 : b.y - a.y + 5 * s)});
            if (!ImGui::BeginPopup(
                    "suggestions", ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse |
                                       ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove
                ))
                return false;
            ImGui::GetWindowDrawList()->AddRectFilled(
                list, {x + w, list.y + height + chrome}, ImGui::GetColorU32(skin.style.theme.surface), 10 * s
            );
            Detail::MenuShadow(list, {w, height + chrome});
            // A pointer pick transfers focus to the results child. Move it back to
            // the popup before requesting keyboard focus on the editor.
            if (refocus)
                ImGui::SetWindowFocus();
            if (popup) {
                ImGui::SetCursorScreenPos({x + 4 * s, list.y + 4 * s});
                if (ImGui::IsWindowAppearing() || refocus)
                    ImGui::SetKeyboardFocusHere();
                entry.edited = Input("search", query, {.placeholder = "Search", .width = w / s - 8});
                entry.typing = Detail::FilterHasFocus();
            } else {
                ImGui::SetCursorScreenPos(a);
                entry = DrawEntry(
                    skin, selection, query, hint, (b.x - a.x) / s, opt, EntryMode::Editor,
                    store->GetBool(filtering), !open || refocus
                );
            }
            bool changed = applyActions();
            if (entry.remove >= 0 && !entry.typing)
                store->SetBool(focus, true);
            if (entry.edited)
                store->SetBool(filtering, true);
            const bool cancel = disabled || entry.clear || entry.toggle ||
                                ImGui::IsKeyPressed(ImGuiKey_Escape, false) ||
                                ImGui::IsKeyPressed(ImGuiKey_Tab, false);
            if (cancel) {
                query.clear();
                ImGui::CloseCurrentPopup();
            } else {
                ImGui::SetCursorScreenPos({x + 4 * s, list.y + chrome - 4 * s});
                const int pick = Suggestions{selection, opt, query, s}.Draw(
                    {std::max(1.f, w - 8 * s), height}, entry.typing, !open || entry.edited || refocus,
                    entry.edited
                );
                if (pick < 0 && entry.typing &&
                    (ImGui::IsKeyPressed(ImGuiKey_Enter, false) ||
                     ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false)))
                    store->SetBool(focus, true);
                if (pick >= 0) {
                    query.clear();
                    if (selection.multiple) {
                        selection.chips[pick] = !selection.chips[pick];
                        store->SetBool(focus, true);
                        changed = true;
                    } else {
                        changed = selection.index != pick;
                        selection.index = pick;
                        ImGui::CloseCurrentPopup();
                    }
                }
            }
            ImGui::EndPopup();
            return changed;
        }
    } // namespace

    bool Combobox(
        std::string_view id,
        Options choices,
        int& selected,
        std::string& query,
        const char* hint,
        float width,
        const ComboboxOptions& options
    ) {
        ComponentScope componentScope(Component::Combobox, options.style);
        Selection selection{choices, selected, {}, false};
        const bool changed = DrawCombobox(id, selection, query, hint, width, options);
        selected = selection.index;
        return changed;
    }

    bool Combobox(
        std::string_view id,
        Options choices,
        std::span<std::uint8_t> selected,
        std::string& query,
        const char* hint,
        float width,
        const ComboboxOptions& options
    ) {
        ComponentScope componentScope(Component::Combobox, options.style);
        if (selected.size() != choices.size())
            return false;
        Selection selection{choices, -1, selected, true};
        return DrawCombobox(id, selection, query, hint, width, options);
    }
} // namespace ImGida
