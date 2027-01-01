#include <ImGida/Menu.hpp>
#include <ImGida/Behavior.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Icons.hpp"
#include "detail/MenuSurface.hpp"
#include "detail/Typeahead.hpp"
#include <algorithm>
#include <cmath>

namespace ImGida {
    namespace {
        constexpr float descriptionGap = 8;
        constexpr float dotRadius = 3;

        float TrailingSpace(const MenuItemOptions& options, float scale) {
            if (options.trailing)
                return (std::max(0.f, options.trailingWidth) + 6) * scale;
            return options.dotColor ? (2 * dotRadius + 6) * scale : 0;
        }

        enum class Mark { None, Unchecked, Check, Submenu };

        using Detail::MenuKind;

        // A submenu inherits its parent's presentation. A separate popup opened by a menu
        // action gets its own scope, even when submitted inside the same callback.
        class MenuPanel {
          public:
            explicit MenuPanel(MenuKind kind) : m_Kind(kind) {
                m_Current = this;
            }

            ~MenuPanel() {
                m_Current = m_Previous;
            }

            MenuPanel(const MenuPanel&) = delete;
            MenuPanel& operator=(const MenuPanel&) = delete;

            static MenuKind Kind() {
                return m_Current && m_Current->m_Draw == ImGui::GetWindowDrawList() ? m_Current->m_Kind
                                                                                    : MenuKind::Dropdown;
            }

            // The native hit targets have hidden labels. Give auto-sizing the width of the painted rows.
            static void IncludeRow(float width) {
                if (m_Current && m_Current->m_Draw == ImGui::GetWindowDrawList() &&
                    m_Current->m_Kind == MenuKind::Dropdown)
                    m_Current->m_ContentWidth = std::max(m_Current->m_ContentWidth, width);
            }

            float ContentWidth() const {
                return m_ContentWidth;
            }

          private:
            inline static thread_local MenuPanel* m_Current = nullptr;
            MenuPanel* m_Previous = m_Current;
            ImDrawList* m_Draw = ImGui::GetWindowDrawList();
            MenuKind m_Kind;
            float m_ContentWidth = 0;
        };

        struct RowLayout {
            Detail::Label text, description;
            bool leadingCheck, trailingCheck;
            float leading, trailing;
        };

        RowLayout MeasureRow(
            const char* label,
            const char* shortcut,
            Mark mark,
            const MenuItemOptions& opts,
            float s
        ) {
            const auto kind = MenuPanel::Kind();
            const bool dropdown = kind == MenuKind::Dropdown;
            const bool checkable = mark == Mark::Check || mark == Mark::Unchecked;
            const bool leadingCheck = checkable && kind == MenuKind::Menubar;
            // Reserve the check column even when unchecked so the dropdown stays the same width.
            const bool trailingCheck =
                !leadingCheck && (mark == Mark::Check || (dropdown && checkable && !shortcut));
            const float leading =
                (6 + (leadingCheck + (opts.icon || (opts.inset && !leadingCheck))) * 22) * s;
            float trailing = 6 * s + TrailingSpace(opts, s);
            if (mark == Mark::Submenu)
                trailing += (dropdown ? 20 : 24) * s;
            else if (trailingCheck)
                trailing += (dropdown ? 22 : 24) * s;
            else if (shortcut && *shortcut)
                trailing += Detail::ShortcutWidth(shortcut) + 8 * s;
            const Detail::Label text(Detail::VisibleMenuLabel(label)), description(opts.description);
            // Include clipped rows too, so scrolling the widest one out of view cannot resize the panel.
            const float extra = description.Empty() ? 0 : description.Width() + descriptionGap * s;
            MenuPanel::IncludeRow(leading + text.Width() + extra + trailing);
            return {text, description, leadingCheck, trailingCheck, leading, trailing};
        }

        void PaintRow(
            ImDrawList& draw,
            ImVec2 a,
            ImVec2 b,
            const Detail::ThemeSelection& selection,
            const RowLayout& row,
            const char* shortcut,
            bool highlight,
            bool pressed,
            bool enabled,
            Mark mark,
            const MenuItemOptions& opts = {},
            bool wrap = false,
            bool activated = false
        ) {
            const auto& [t, s] = selection;
            const bool destructive = opts.variant == MenuVariant::Destructive;
            ImVec4 fg = destructive ? t.destructive : t.text;
            ImVec4 muted = highlight ? t.text : t.mutedText;
            if (!enabled) {
                fg.w *= .5f;
                muted.w *= .5f;
            }
            if (highlight && enabled) {
                auto bg = destructive ? t.destructive : t.menuHighlight;
                if (destructive)
                    bg.w = t.destructiveOpacity;
                if (pressed && !destructive)
                    bg = t.neutral.pressed;
                draw.AddRectFilled(a, b, ImGui::GetColorU32(bg), 8 * s);
            }
            const float center = (a.y + b.y) / 2, left = a.x + row.leading, right = b.x - row.trailing;
            ImU32 ink = ImGui::GetColorU32(fg);
            if (row.leadingCheck && mark == Mark::Check)
                Detail::Icons::Selected(draw, {a.x + 14 * s, center}, 16 * s, ink);
            if (opts.icon)
                opts.icon(draw, {a.x + (row.leadingCheck ? 36 : 14) * s, center}, 16 * s, ink);
            if (mark == Mark::Submenu)
                Detail::Icons::Submenu(draw, {b.x - 14 * s, center}, 16 * s, ink);
            else if (row.trailingCheck) {
                if (mark == Mark::Check)
                    Detail::Icons::Selected(draw, {b.x - 16 * s, center}, 16 * s, ink);
            } else if (shortcut && *shortcut)
                Detail::Shortcut(draw, {b.x - 6 * s, center}, shortcut, muted);
            if (opts.trailing) {
                const float end = right + TrailingSpace(opts, s);
                const float width =
                    std::min(std::max(0.f, opts.trailingWidth * s), std::max(0.f, end - left));
                if (width > 0) {
                    auto state = Behavior::LastItem(activated);
                    state.bounds = {{end - width, a.y}, {end, b.y}};
                    state.selected = mark == Mark::Check;
                    state.disabled = !enabled;
                    Draw paint(draw);
                    paint.Clip(state.bounds, [&] {
                        opts.trailing({state, paint, row.text.Text(), s, Component::Menu});
                    });
                }
            } else if (opts.dotColor) {
                const float x = right + TrailingSpace(opts, s) - dotRadius * s;
                draw.AddCircleFilled({x, center}, dotRadius * s, ImGui::GetColorU32(*opts.dotColor));
            }
            if (wrap) {
                Detail::TextBlock(
                    row.text.Text(), right - left, std::max(20 * s, ImGui::GetFontSize()), true,
                    {left, a.y + 4 * s}, ink
                );
                return;
            }
            const float y = center - ImGui::GetFontSize() / 2;
            const ImVec4 clip{a.x, a.y, b.x, b.y};
            row.text.Fit(std::max(0.f, right - left)).Draw({left, y}, clip, ink, &draw);
            const float detail = left + row.text.Width() + descriptionGap * s;
            if (!row.description.Empty() && detail < right)
                row.description.Fit(right - detail).Draw({detail, y}, clip, ImGui::GetColorU32(muted), &draw);
        }

        bool MenuRow(
            const char* label,
            const char* shortcut,
            bool enabled,
            bool checked,
            bool checkable,
            const MenuItemOptions& opts
        ) {
            Detail::Skin skin(label);
            const float s = skin.style.scale;
            const Mark mark = checked ? Mark::Check : checkable ? Mark::Unchecked : Mark::None;
            const auto row = MeasureRow(label, shortcut, mark, opts, s);
            float h = std::max(CurrentTheme().metrics.optionHeight * s, ImGui::GetFontSize() + 6 * s);
            bool wrap = false;
            if (MenuPanel::Kind() == MenuKind::Menubar) {
                const float room = ImGui::GetContentRegionAvail().x - row.leading - row.trailing;
                if (room > ImGui::GetFontSize() && row.text.Width() > room) {
                    wrap = true;
                    const float line = std::max(20 * s, ImGui::GetFontSize());
                    h = Detail::TextBlock(row.text.Text(), room, line, true).y + 8 * s;
                }
            }
            Detail::HideNativeMenu(skin);
            skin.Var(ImGuiStyleVar_ItemSpacing, {0, 0});
            ImGui::BeginDisabled(!enabled);
            const bool keepOpen = checkable && !opts.closeOnActivate;
            bool pressed = ImGui::Selectable(
                "##action", false, keepOpen ? ImGuiSelectableFlags_NoAutoClosePopups : 0, {0, h}
            );
            bool disabled = (ImGui::GetItemFlags() & ImGuiItemFlags_Disabled) != 0;
            bool active = ImGui::IsItemActive(),
                 highlighted = ImGui::IsItemHovered() || Detail::KeyboardFocusVisible();
            ImGui::EndDisabled();
            Detail::Typeahead::Item(row.text.Text(), !disabled, opts.description);
            if (ImGui::IsItemVisible()) {
                PaintRow(
                    *ImGui::GetWindowDrawList(), ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), skin.style,
                    row, shortcut, highlighted, active, !disabled, mark, opts, wrap, pressed
                );
            }
            return pressed;
        }
    } // namespace

    namespace Detail {
        void MenuBody(const Content& items, MenuKind kind, bool submenu) {
            MenuPanel panel(kind);
            Typeahead typing;
            MenuShadow(submenu && kind != MenuKind::Context);
            if (items)
                items();
            if (panel.ContentWidth() > 0)
                ImGui::Dummy({panel.ContentWidth(), 0});
        }
    } // namespace Detail

    bool MenuItem(
        const char* label,
        const char* shortcut,
        bool enabled,
        bool* checked,
        const MenuItemOptions& opts
    ) {
        ComponentScope componentScope(Component::Menu, opts.style);
        if (!MenuRow(label, shortcut, enabled, checked && *checked, checked != nullptr, opts))
            return false;
        if (checked)
            *checked = !*checked;
        if (opts.onActivate)
            opts.onActivate();
        return true;
    }

    bool MenuRadioItem(
        const char* label,
        int& selected,
        int value,
        bool enabled,
        const MenuItemOptions& opts
    ) {
        ComponentScope componentScope(Component::Menu, opts.style);
        if (!MenuRow(label, nullptr, enabled, selected == value, true, opts))
            return false;
        const bool changed = selected != value;
        selected = value;
        if (opts.onActivate)
            opts.onActivate();
        return changed;
    }

    void MenuLabel(std::string_view text, bool inset) {
        ComponentScope componentScope(Component::Menu);
        auto [t, s] = Detail::ThemeSelection::Current();
        const bool inBar = MenuPanel::Kind() == MenuKind::Menubar;
        Detail::FontScope face(t.mediumFont, inBar ? 0 : ImGui::GetStyle().FontSizeBase * 12 / 14);
        ImGui::Dummy({std::max(1.f, ImGui::GetContentRegionAvail().x), (inBar ? 28 : 24) * s});
        auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        const Detail::Label label(text);
        const float padding = (inset ? 34 : 12) * s;
        MenuPanel::IncludeRow(label.Width() + padding);
        if (ImGui::IsItemVisible())
            label.Fit(std::max(0.f, b.x - a.x - padding))
                .Draw(
                    {a.x + (inset ? 28 : 6) * s, (a.y + b.y - ImGui::GetFontSize()) / 2},
                    {a.x, a.y, b.x, b.y}, ImGui::GetColorU32(inBar ? t.text : t.mutedText)
                );
    }

    void MenuSeparator() {
        ComponentScope componentScope(Component::Menu);
        const auto [t, s] = Detail::ThemeSelection::Current();
        ImGui::Dummy({1, 9 * s});
        float y = ImGui::GetItemRectMin().y + 4 * s;
        auto a = ImGui::GetWindowPos();
        auto* draw = ImGui::GetWindowDrawList();
        draw->PushClipRect(a, {a.x + ImGui::GetWindowWidth(), a.y + ImGui::GetWindowHeight()}, false);
        draw->AddRectFilled({a.x, y}, {a.x + ImGui::GetWindowWidth(), y + s}, ImGui::GetColorU32(t.border));
        draw->PopClipRect();
    }

    void Submenu(const char* label, const Content& items, bool enabled, Icon icon) {
        ComponentScope componentScope(Component::Menu);
        const auto style = Detail::ThemeSelection::Current();
        float s = style.scale;
        auto a = ImGui::GetCursorScreenPos();
        float width = ImGui::GetContentRegionAvail().x;
        float h = std::max(CurrentTheme().metrics.optionHeight * s, ImGui::GetFontSize() + 6 * s);
        auto* parent = ImGui::GetWindowDrawList();
        const auto kind = MenuPanel::Kind();
        const bool inBar = kind == MenuKind::Menubar;
        const bool context = kind == MenuKind::Context;
        bool opened;
        bool childHovered = false;
        {
            // BeginMenu provides keyboard and pointer navigation, including the diagonal
            // crossing into a submenu. Its invisible label still supplies the stable ID.
            Detail::Skin native(label);
            Detail::HideNativeMenu(native);
            native.Var(ImGuiStyleVar_PopupBorderSize, 0);
            native.Var(ImGuiStyleVar_ChildBorderSize, 0);
            native.Var(ImGuiStyleVar_ItemInnerSpacing, {4 * s, 0});
            // BeginMenu subtracts the panel padding (4 px) from the native label's top.
            // Dropdown and Menubar align at -3 px, ContextMenu at +4 px.
            const float inset = context ? 8 * s : s;
            native.Var(ImGuiStyleVar_ItemSpacing, {0, 2 * inset});
            ImGui::SetCursorScreenPos({a.x, a.y + inset});
            const auto limit = ImGui::GetMainViewport()->WorkSize;
            const float minWidth =
                context ? std::min(176 * s, ImGui::GetWindowWidth()) : (inBar ? 128 : 96) * s;
            ImGui::SetNextWindowSizeConstraints({std::min(minWidth, limit.x), 0}, limit);
            {
                const float labelScale = (h - 2 * inset) / ImGui::GetFontSize();
                Detail::FontScope hitArea(nullptr, ImGui::GetStyle().FontSizeBase * labelScale);
                opened = ImGui::BeginMenu("##submenu", enabled);
            }
            if (opened) {
                childHovered = ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows);
                Detail::MenuContents(items, kind, true);
                ImGui::EndMenu();
            }
        }
        Detail::Typeahead::Item(Detail::VisibleMenuLabel(label), enabled);
        const bool highlight = (opened && !(context && childHovered)) || ImGui::IsItemHovered() ||
                               Detail::KeyboardFocusVisible();
        const MenuItemOptions options{.icon = icon};
        const auto row = MeasureRow(label, nullptr, Mark::Submenu, options, s);
        const ImVec2 end{a.x + width, a.y + h};
        if (ImGui::IsRectVisible(a, end))
            PaintRow(*parent, a, end, style, row, nullptr, highlight, false, enabled, Mark::Submenu, options);
        ImGui::SetCursorScreenPos({a.x, a.y + h - s});
        ImGui::Dummy({0, s});
    }
} // namespace ImGida
