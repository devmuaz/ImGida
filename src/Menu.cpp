#include <ImGida/Menu.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Icons.hpp"
#include "detail/MenuSurface.hpp"
#include "detail/Typeahead.hpp"
#include <algorithm>
#include <cmath>

namespace ImGida {
    namespace {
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

        void PaintRow(
            ImDrawList& draw,
            ImVec2 a,
            ImVec2 b,
            const Detail::ThemeSelection& selection,
            std::string_view label,
            const char* shortcut,
            bool highlight,
            bool pressed,
            bool enabled,
            Mark mark,
            const MenuItemOptions& opts = {},
            bool wrap = false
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
            float center = (a.y + b.y) / 2, left = a.x + 6 * s, right = b.x - 6 * s;
            ImU32 ink = ImGui::GetColorU32(fg);
            const bool checkable = mark == Mark::Check || mark == Mark::Unchecked;
            const bool leadingCheck = checkable && MenuPanel::Kind() == MenuKind::Menubar;
            if (leadingCheck) {
                if (mark == Mark::Check)
                    Detail::Icons::Selected(draw, {left + 8 * s, center}, 16 * s, ink);
                left += 22 * s;
            }
            if (opts.icon)
                opts.icon(draw, {left + 8 * s, center}, 16 * s, ink);
            if (opts.icon || (opts.inset && !leadingCheck))
                left += 22 * s;
            const bool dropdown = MenuPanel::Kind() == MenuKind::Dropdown;
            if (mark == Mark::Submenu) {
                Detail::Icons::Submenu(draw, {b.x - 14 * s, center}, 16 * s, ink);
                right -= (dropdown ? 20 : 24) * s;
            } else if (!leadingCheck && (mark == Mark::Check || (dropdown && checkable && !shortcut))) {
                // Reserve the check column even when unchecked so the dropdown stays the same width.
                if (mark == Mark::Check)
                    Detail::Icons::Selected(draw, {b.x - 16 * s, center}, 16 * s, ink);
                right -= (dropdown ? 22 : 24) * s;
            } else if (shortcut && *shortcut) {
                right -= Detail::Shortcut(draw, {right, center}, shortcut, muted) + 8 * s;
            }
            if (wrap) {
                Detail::TextBlock(
                    label, right - left, std::max(20 * s, ImGui::GetFontSize()), true, {left, a.y + 4 * s},
                    ink
                );
                return;
            }
            Detail::Label text(label);
            MenuPanel::IncludeRow((left - a.x) + text.Width() + (b.x - right));
            text.Fit(std::max(0.f, right - left))
                .Draw({left, center - ImGui::GetFontSize() / 2}, {a.x, a.y, b.x, b.y}, ink, &draw);
        }

        bool MenuRow(
            const char* label,
            const char* shortcut,
            bool enabled,
            bool checked,
            bool keepOpen,
            const MenuItemOptions& opts
        ) {
            Detail::Skin skin(label);
            const float s = skin.style.scale;
            float h = std::max(CurrentTheme().metrics.optionHeight * s, ImGui::GetFontSize() + 6 * s);
            bool wrap = false;
            if (MenuPanel::Kind() == MenuKind::Menubar) {
                const float leading = (keepOpen + (opts.icon || (opts.inset && !keepOpen))) * 22 * s;
                const float trailing = shortcut && *shortcut ? Detail::ShortcutWidth(shortcut) + 8 * s : 0;
                const float room = ImGui::GetContentRegionAvail().x - 12 * s - leading - trailing;
                if (room > ImGui::GetFontSize() &&
                    Detail::Label(Detail::VisibleMenuLabel(label)).Width() > room) {
                    wrap = true;
                    const float line = std::max(20 * s, ImGui::GetFontSize());
                    h = Detail::TextBlock(Detail::VisibleMenuLabel(label), room, line, true).y + 8 * s;
                }
            }
            Detail::HideNativeMenu(skin);
            skin.Var(ImGuiStyleVar_ItemSpacing, {0, 0});
            ImGui::BeginDisabled(!enabled);
            bool pressed = ImGui::Selectable(
                "##action", false, keepOpen ? ImGuiSelectableFlags_NoAutoClosePopups : 0, {0, h}
            );
            bool disabled = (ImGui::GetItemFlags() & ImGuiItemFlags_Disabled) != 0;
            bool active = ImGui::IsItemActive(),
                 highlighted = ImGui::IsItemHovered() || Detail::KeyboardFocusVisible();
            ImGui::EndDisabled();
            Detail::Typeahead::Item(Detail::VisibleMenuLabel(label), !disabled);
            if (ImGui::IsItemVisible()) {
                const Mark mark = checked ? Mark::Check : keepOpen ? Mark::Unchecked : Mark::None;
                PaintRow(
                    *ImGui::GetWindowDrawList(), ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), skin.style,
                    Detail::VisibleMenuLabel(label), shortcut, highlighted, active, !disabled, mark, opts,
                    wrap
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
        if (!MenuRow(label, nullptr, enabled, selected == value, true, opts) || selected == value)
            return false;
        selected = value;
        return true;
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
        PaintRow(
            *parent, a, {a.x + width, a.y + h}, style, Detail::VisibleMenuLabel(label), nullptr, highlight,
            false, enabled, Mark::Submenu, {.icon = icon}
        );
        ImGui::SetCursorScreenPos({a.x, a.y + h - s});
        ImGui::Dummy({0, s});
    }
} // namespace ImGida
