#include <ImGida/Menubar.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Tooltip.hpp>
#include "detail/Icons.hpp"
#include "detail/MenuSurface.hpp"
#include "detail/Popup.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <string>

namespace ImGida {
    namespace {
        constexpr float barInset = 4, triggerPadding = 6, triggerGap = 2;
        constexpr float mainInset = 6, mainTriggerPadding = 10, mainGap = 3;
        constexpr float dividerWidth = 11;

        struct BarLayout {
            float gap;
            Size actionSize;
            bool main = false;
            float menuLimit = std::numeric_limits<float>::max();
        };

        float ActionHeight(Size size) {
            const ComponentScope button(Component::Button, {}, false);
            const Detail::FontScope face(
                button.GetTheme().mediumFont, CurrentStyle().fontSize ? 0.f : Detail::ButtonFontSize(size)
            );
            return Detail::ControlHeight(Detail::MetricsFor(button.GetTheme().metrics, size), button.Scale());
        }

        float BarHeight(Size size) {
            const float s = CurrentScale();
            const float minimum = size == Size::Standard ? 32 * s : 0;
            const float height = std::max({minimum, ImGui::GetFontSize() + 12 * s, ActionHeight(size)});
            // The same button can inherit a different font inside the overflow trigger.
            const ComponentScope dropdown(Component::DropdownMenu, {}, false);
            return std::max(height, ActionHeight(size));
        }

        float OverflowWidth(Icon icon, Size size) {
            const ComponentScope dropdown(Component::DropdownMenu, {}, false);
            return ButtonWidth("", {.size = size, .variant = ButtonVariant::Outline, .icon = icon});
        }

        // Measure and paint the selector with the same font and spacing. Only its value may truncate.
        float DropdownContent(const MenubarAction& action, Size size, const RenderContext* slot = nullptr) {
            const auto& theme = CurrentTheme();
            const float s = CurrentScale();
            const auto caption = theme.typography.caption;
            Detail::FontScope face(caption.font ? caption.font : theme.mediumFont, Detail::RoleSize(caption));
            const Detail::Label prefix(action.menu.prefix), value(action.label);
            const bool compact = size == Size::Compact || size == Size::ExtraSmall;
            const float gap = (compact ? 5 : 7) * s;
            const float padding = Detail::MetricsFor(theme.metrics, size).paddingX * s;
            const float chevron = (compact ? 12 : 13) * s;
            const float icon = Detail::ButtonIconSize(size, false) * s;
            const float end = padding + chevron + gap;
            const float leading = padding + (action.icon ? icon + gap : 0);
            const float start = leading + (prefix.Empty() ? 0 : prefix.Width() + gap);
            if (!slot)
                return (start + value.Width() + end) / s;

            const auto [a, b] = slot->bounds;
            const auto center = slot->bounds.Center();
            const auto ink = ImGui::GetColorU32(slot->disabled ? theme.disabled.foreground : theme.text);
            const auto muted =
                ImGui::GetColorU32(slot->disabled ? theme.disabled.foreground : theme.mutedText);
            const auto y = center.y - ImGui::GetFontSize() / 2;
            const ImVec4 clip{a.x, a.y, b.x - end, b.y};
            if (action.icon)
                action.icon(slot->draw.Native(), {a.x + padding + icon / 2, center.y}, icon, ink);
            if (!prefix.Empty())
                prefix.Fit(prefix.Width()).Draw({a.x + leading, y}, clip, muted);
            const auto fitted = value.Fit(std::max(0.f, slot->bounds.Width() - start - end));
            fitted.Draw({a.x + start, y}, clip, ink);
            Detail::Icons::Expand(
                slot->draw.Native(), {b.x - padding - chevron / 2, center.y}, chevron, muted
            );
            if (fitted.truncated)
                value.ShowTooltip();
            return 0;
        }

        ButtonOptions ActionButton(const MenubarAction& action, const BarLayout& layout, bool compact) {
            ButtonOptions options{.size = layout.actionSize,
                                  .variant = action.selected.value_or(false) ? ButtonVariant::Secondary
                                                                             : action.variant,
                                  .state = action.enabled ? ButtonState::Ready : ButtonState::Disabled,
                                  .icon = action.icon};
            if (layout.main) {
                options.radius = 7.f;
                if (compact && layout.actionSize == Size::Standard)
                    options.style.height = 30;
            }
            if (!compact && action.menu.items)
                options.width = std::min(layout.menuLimit, DropdownContent(action, layout.actionSize));
            return options;
        }

        struct BarWidths {
            float sections = 0;
            // Both widths include the gap between the navigation and first visible action.
            float full = 0;
            float compact = 0;
        };

        BarWidths MeasureBar(
            std::span<const MenuSection> menus,
            const MenubarOptions& options,
            const BarLayout& layout
        ) {
            const auto [theme, scale] = Detail::ThemeSelection::Current();
            BarWidths widths;
            {
                Detail::FontScope face(
                    layout.main ? nullptr : theme.mediumFont,
                    layout.main ? Detail::RoleSize({nullptr, 13}) : 0
                );
                widths.sections = layout.main ? 0 : 2 * barInset;
                if (!layout.main && !menus.empty())
                    widths.sections += triggerGap * static_cast<float>(menus.size() - 1);
                for (const auto& menu : menus)
                    widths.sections += Detail::Label(Detail::VisibleMenuLabel(menu.label)).Width() / scale +
                                       2 * (layout.main ? mainTriggerPadding : triggerPadding);
            }
            for (const auto& action : options.actions) {
                if (!action.visible)
                    continue;
                const bool iconOnly = action.iconOnly && action.icon;
                const float full =
                    ButtonWidth(iconOnly ? "" : action.label, ActionButton(action, layout, iconOnly));
                const float gap =
                    layout.gap + (action.separatorBefore && widths.full > 0 ? dividerWidth + layout.gap : 0);
                widths.full += gap + full;
                widths.compact +=
                    gap +
                    (action.icon && !iconOnly ? ButtonWidth("", ActionButton(action, layout, true)) : full);
            }
            return widths;
        }

        void DrawMenubarTriggers(
            std::span<const MenuSection> menus,
            float height,
            float offset = 0,
            bool main = false
        ) {
            Detail::Skin triggers("triggers");
            Detail::MenuSurface(triggers);
            triggers.Var(ImGuiStyleVar_PopupBorderSize, 0);
            Detail::HideNativeMenu(triggers);
            const auto& [t, s] = triggers.style;
            const float inset = (main ? mainInset : barInset) * s;
            const float padding = (main ? mainTriggerPadding : triggerPadding) * s;
            const float spacing = main ? padding : 2 * inset;
            const auto origin = ImGui::GetWindowPos();
            const auto limit = ImGui::GetMainViewport()->WorkSize;
            auto* draw = ImGui::GetWindowDrawList();
            const ImVec2 clipMin = draw->GetClipRectMin(), clipMax = draw->GetClipRectMax();
            // ImGui avoids the menubar clip bounds when placing a popup. Extend those bounds
            // for placement only, preserving the parent's drawing clip in scrolling windows.
            ImGui::PushClipRect(
                {clipMin.x, origin.y - inset}, {clipMax.x, origin.y + height + barInset * s}, false
            );
            draw->PushClipRect(clipMin, clipMax, true);
            // Horizontal BeginMenu expands its target across the item spacing and offsets
            // the popup by half the spacing plus one ImGui unit.
            triggers.Var(ImGuiStyleVar_ItemSpacing, {spacing, height - 2 * inset - ImGui::GetFontSize()});
            float x = origin.x + (main ? offset : inset);
            for (const auto& menu : menus) {
                bool opened;
                {
                    Detail::FontScope face(
                        main ? nullptr : t.mediumFont, main ? Detail::RoleSize({nullptr, 13}) : 0
                    );
                    const Detail::Label text(Detail::VisibleMenuLabel(menu.label));
                    const ImVec2 a{x, origin.y + inset};
                    const ImVec2 b{x + text.Width() + 2 * padding, origin.y + height - inset};
                    ImGui::SetCursorScreenPos(
                        {x - (main ? 0 : inset) + std::floor(spacing / 2) + 1, origin.y}
                    );
                    ImGui::SetNextWindowSizeConstraints(
                        {std::min(std::max(1.f, menu.width) * s, limit.x), 0}, limit
                    );
                    opened = ImGui::BeginMenu(menu.label);
                    if (opened || ImGui::IsItemHovered() || Detail::KeyboardFocusVisible())
                        draw->AddRectFilled(
                            a, b, ImGui::GetColorU32(t.neutral.resting.background), (main ? 7 : 6) * s
                        );
                    text.Fit(text.Width())
                        .Draw(
                            {x + padding, origin.y + (height - ImGui::GetFontSize()) / 2},
                            {a.x, a.y, b.x, b.y}, ImGui::GetColorU32(t.text), draw
                        );
                    x = b.x + (main ? 0 : triggerGap * s);
                }
                if (opened) {
                    Detail::MenuContents(
                        menu.items, main ? Detail::MenuKind::Dropdown : Detail::MenuKind::Menubar
                    );
                    ImGui::EndMenu();
                }
            }
            draw->PopClipRect();
            ImGui::PopClipRect();
        }

        void DrawBar(std::span<const MenuSection> menus, Size size) {
            Detail::Skin bar("navigation");
            const auto& [t, s] = bar.style;
            const float height = BarHeight(size);
            bar.Color(ImGuiCol_MenuBarBg, {});
            bar.Color(ImGuiCol_ChildBg, {});
            bar.Color(ImGuiCol_Border, t.border);
            bar.Color(ImGuiCol_BorderShadow, {});
            bar.Var(ImGuiStyleVar_ChildRounding, t.metrics.radius * s);
            bar.Var(ImGuiStyleVar_ChildBorderSize, s);
            bar.Var(ImGuiStyleVar_FrameBorderSize, 0);
            bar.Var(ImGuiStyleVar_FramePadding, {0, (height - ImGui::GetFontSize()) / 2});
            bar.Var(ImGuiStyleVar_WindowPadding, {0, 0});
            if (ImGui::BeginChild(
                    "bar", {0, height}, ImGuiChildFlags_Borders,
                    ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoScrollbar
                ) &&
                ImGui::BeginMenuBar()) {
                DrawMenubarTriggers(menus, height);
                ImGui::EndMenuBar();
            }
            ImGui::EndChild();
        }

        void Overflow(std::span<const MenuSection> menus, std::span<const MenubarAction> actions) {
            for (const auto& section : menus)
                Submenu(section.label, section.items);
            bool first = true;
            for (const auto& action : actions) {
                if (!action.visible)
                    continue;
                if (first ? !menus.empty() : action.separatorBefore)
                    MenuSeparator();
                first = false;
                Detail::Skin row(action.id);
                if (action.menu.items) {
                    const std::string label(action.menu.prefix.empty() ? action.label : action.menu.prefix);
                    Submenu(label.c_str(), action.menu.items, action.enabled, action.icon);
                    continue;
                }
                auto selected = action.selected;
                const auto variant = action.variant == ButtonVariant::Destructive ? MenuVariant::Destructive
                                                                                  : MenuVariant::Default;
                if (MenuItem(
                        action.label, nullptr, action.enabled, selected ? &*selected : nullptr,
                        {.icon = action.icon, .variant = variant, .closeOnActivate = true}
                    ) &&
                    action.onActivate)
                    action.onActivate();
            }
        }

        struct BarFit {
            bool compact;
            Icon overflow;
            float navigationWidth;
            float actionsWidth;
        };

        BarFit FitBar(const BarWidths& widths, float room, Icon overflowIcon, const BarLayout& layout) {
            const bool compact = room < widths.sections + widths.full;
            const bool collapse = room < widths.sections + widths.compact;
            const Icon overflow =
                collapse ? (overflowIcon ? overflowIcon : Detail::Icons::Overflow) : nullptr;
            const float navigation = collapse ? OverflowWidth(overflow, layout.actionSize) : widths.sections;
            const bool fold = collapse && room < navigation + widths.compact;
            const float actions =
                fold ? 0 : std::max(0.f, (compact ? widths.compact : widths.full) - layout.gap);
            return {compact, overflow, navigation, actions};
        }

        void OverflowButton(
            std::span<const MenuSection> menus,
            const MenubarOptions& options,
            const BarFit& fit
        ) {
            DropdownMenu(
                "overflow", "",
                [&] {
                    Overflow(
                        menus, fit.actionsWidth == 0 ? options.actions : std::span<const MenubarAction>{}
                    );
                },
                {.width = 160, .align = PopoverAlign::Start},
                {.size = options.actionSize, .variant = ButtonVariant::Outline, .icon = fit.overflow}
            );
        }

        void DrawAction(const MenubarAction& action, const BarLayout& layout, bool iconOnly) {
            auto options = ActionButton(action, layout, iconOnly);
            const auto* label = iconOnly ? "" : action.label;
            if (action.menu.items) {
                if (!iconOnly)
                    options.content = [&action, &layout](const RenderContext& slot) {
                        DropdownContent(action, layout.actionSize, &slot);
                    };
                const ComponentScope scope(Component::DropdownMenu);
                Detail::PopupTrigger(
                    action.id, label, action.menu.items, true,
                    {.width = action.menu.width,
                     .align = PopoverAlign::End,
                     .sideOffset = layout.main ? 10.f : 4.f},
                    options
                );
            } else if (Button(action.id, label, options) && action.onActivate)
                action.onActivate();
            if (iconOnly)
                Tooltip(action.label, {.side = TooltipSide::Bottom});
        }

        void DrawActions(std::span<const MenubarAction> actions, const BarLayout& layout, bool compact) {
            const auto [theme, s] = Detail::ThemeSelection::Current();
            const float height = ActionHeight(layout.actionSize);
            const auto origin = ImGui::GetCursorScreenPos();
            bool first = true;
            for (const auto& action : actions) {
                if (!action.visible)
                    continue;
                const bool iconOnly = (compact || action.iconOnly) && action.icon;
                if (!first && action.separatorBefore) {
                    if (layout.main)
                        ImGui::SetCursorScreenPos({ImGui::GetCursorScreenPos().x, origin.y});
                    Spacer({dividerWidth, height / s});
                    const auto min = ImGui::GetItemRectMin();
                    const float x = min.x + 5 * s, y = min.y + height / 2;
                    Draw().RoundedRect({{x, y - 8 * s}, {x + s, y + 8 * s}}, theme.border);
                }
                if (layout.main) {
                    const bool inset = iconOnly && layout.actionSize == Size::Standard;
                    const float y = origin.y + (inset ? (height - 30 * s) / 2 : 0);
                    ImGui::SetCursorScreenPos({ImGui::GetCursorScreenPos().x, y});
                }
                DrawAction(action, layout, iconOnly);
                first = false;
            }
        }

        float DrawBrand(const MenubarBrand& brand, float left, float room) {
            const auto [theme, s] = Detail::ThemeSelection::Current();
            Detail::FontScope face(theme.mediumFont);
            const Detail::Label label(brand.label);
            const bool image = brand.image.GetTexID() != ImTextureID_Invalid;
            const float offset = image ? (label.Empty() ? 20 : 28) * s : 0;
            const float width = (offset + label.Width()) / s;
            constexpr float gap = 16;
            if (width == 0 || room < width + gap)
                return 0;

            const auto origin = ImGui::GetWindowPos();
            const float x = origin.x + left * s;
            const float center = origin.y + ImGui::GetWindowHeight() / 2;
            if (image)
                Draw().Image(brand.image, {{x, center - 10 * s}, {x + 20 * s, center + 10 * s}});
            if (!label.Empty())
                Draw().Text({x + offset, center - ImGui::GetFontSize() / 2}, brand.label, theme.text);
            return width + gap;
        }

        void DrawMainBar(
            std::string_view id,
            std::span<const MenuSection> menus,
            const MenubarOptions& options,
            const MenubarBrand& brand
        ) {
            Detail::Skin bar(id);
            const auto& [theme, s] = bar.style;
            const auto origin = ImGui::GetWindowPos(), size = ImGui::GetWindowSize();
            const float bottom = origin.y + size.y;
            // Dear ImGui reserves the strip for the next frame. Publish it now, preserving any
            // existing bottom inset, so a new or rescaled bar never covers the first workspace row.
            auto* viewport = ImGui::GetMainViewport();
            viewport->WorkSize.y = std::max(0.f, viewport->WorkPos.y + viewport->WorkSize.y - bottom);
            viewport->WorkPos.y = bottom;
            Draw().RoundedRect({{origin.x, bottom - s}, {origin.x + size.x, bottom}}, theme.border);

            const float room = size.x / s;
            const BarLayout layout{mainGap, options.actionSize, true, std::max(110.f, room * .34f)};
            const auto widths = MeasureBar(menus, options, layout);
            const float left = std::clamp((room - 32) / 2, 0.f, 17.f);
            const float right = std::min(12.f, left);
            const float available = room - left - right;
            const float brandWidth = DrawBrand(brand, left, available - widths.sections - widths.compact);
            const float start = left + brandWidth;
            const auto fit = FitBar(widths, available - brandWidth, options.overflowIcon, layout);
            const float y = origin.y + (size.y - ActionHeight(layout.actionSize)) / 2;
            if (fit.overflow) {
                ImGui::SetCursorScreenPos({origin.x + start * s, y});
                OverflowButton(menus, options, fit);
            } else
                DrawMenubarTriggers(menus, size.y, start * s, true);

            if (fit.actionsWidth > 0) {
                bar.Var(ImGuiStyleVar_ItemSpacing, {mainGap * s, 0});
                ImGui::SetCursorScreenPos({origin.x + size.x - (right + fit.actionsWidth) * s, y});
                DrawActions(options.actions, layout, fit.compact);
            }
        }
    } // namespace

    float MenubarWidth(std::span<const MenuSection> menus, const MenubarOptions& options) {
        const ComponentScope scope(Component::Menubar, {}, false);
        const auto widths = MeasureBar(menus, options, {scope.GetTheme().spacing.medium, options.actionSize});
        return widths.sections + widths.full;
    }

    float MenubarHeight(Size actionSize) {
        const ComponentScope scope(Component::Menubar, {}, false);
        return BarHeight(actionSize) / scope.Scale();
    }

    void Menubar(std::string_view id, std::span<const MenuSection> menus) {
        Menubar(id, menus, {});
    }

    void Menubar(std::string_view id, std::span<const MenuSection> menus, const MenubarOptions& options) {
        const ComponentScope scope(Component::Menubar);
        Detail::Skin bar(id);
        const float room = ImGui::GetContentRegionAvail().x / scope.Scale();
        const BarLayout layout{scope.GetTheme().spacing.medium, options.actionSize};
        const auto widths = MeasureBar(menus, options, layout);
        const auto fit = FitBar(widths, room, options.overflowIcon, layout);
        const auto navigation = [&] {
            if (fit.overflow)
                OverflowButton(menus, options, fit);
            else
                DrawBar(menus, options.actionSize);
        };
        if (fit.actionsWidth == 0) {
            navigation();
            return;
        }
        const auto buttons = [&] {
            Row({.gap = layout.gap}, [&] { DrawActions(options.actions, layout, fit.compact); });
        };
        Flex(
            "contents", {{.content = navigation}, {.width = fit.actionsWidth, .content = buttons}},
            {.gap = layout.gap, .minWidth = fit.navigationWidth}
        );
    }

    void MainMenubar(
        std::string_view id,
        std::span<const MenuSection> menus,
        const MenubarOptions& options,
        const MenubarBrand& brand
    ) {
        const ComponentScope scope(Component::Menubar, {}, false);
        Detail::Skin host("main menubar");
        const float height = std::ceil(BarHeight(options.actionSize) + 2 * mainInset * scope.Scale());
        host.Color(ImGuiCol_MenuBarBg, scope.GetTheme().canvas);
        host.Color(ImGuiCol_WindowBg, scope.GetTheme().canvas);
        host.Var(ImGuiStyleVar_WindowPadding, {0, 0});
        host.Var(ImGuiStyleVar_WindowBorderSize, 0);
        host.Var(ImGuiStyleVar_FrameBorderSize, 0);
        host.Var(ImGuiStyleVar_FramePadding, {0, (height - ImGui::GetFontSize()) / 2});
        if (ImGui::BeginMainMenuBar()) {
            DrawMainBar(id, menus, options, brand);
            ImGui::EndMainMenuBar();
        }
    }
} // namespace ImGida
