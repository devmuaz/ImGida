#include <ImGida/Menubar.hpp>
#include <ImGida/Theme.hpp>
#include "detail/MenuSurface.hpp"
#include <algorithm>
#include <cmath>

namespace ImGida {
    namespace {
        void DrawMenubarTriggers(std::span<const MenuSection> menus, float height) {
            Detail::Skin triggers("triggers");
            Detail::MenuSurface(triggers);
            triggers.Var(ImGuiStyleVar_PopupBorderSize, 0);
            Detail::HideNativeMenu(triggers);
            const auto& [t, s] = triggers.style;
            const float inset = 4 * s;
            const auto origin = ImGui::GetWindowPos();
            const auto limit = ImGui::GetMainViewport()->WorkSize;
            auto* draw = ImGui::GetWindowDrawList();
            const ImVec2 clipMin = draw->GetClipRectMin(), clipMax = draw->GetClipRectMax();
            // ImGui avoids the menubar clip bounds when placing a popup. Extend those bounds
            // for placement only, preserving the parent's drawing clip in scrolling windows.
            ImGui::PushClipRect({clipMin.x, origin.y - inset}, {clipMax.x, origin.y + height + inset}, false);
            draw->PushClipRect(clipMin, clipMax, true);
            // Horizontal BeginMenu expands its target across the item spacing and offsets
            // the popup by half the spacing plus one ImGui unit.
            triggers.Var(ImGuiStyleVar_ItemSpacing, {2 * inset, height - 2 * inset - ImGui::GetFontSize()});
            float x = origin.x + inset;
            for (const auto& menu : menus) {
                bool opened;
                {
                    Detail::FontScope medium(t.mediumFont);
                    const Detail::Label text(Detail::VisibleMenuLabel(menu.label));
                    const ImVec2 a{x, origin.y + inset};
                    const ImVec2 b{x + text.Width() + 12 * s, origin.y + height - inset};
                    ImGui::SetCursorScreenPos({x - inset + std::floor(inset) + 1, origin.y});
                    ImGui::SetNextWindowSizeConstraints(
                        {std::min(std::max(1.f, menu.width) * s, limit.x), 0}, limit
                    );
                    opened = ImGui::BeginMenu(menu.label);
                    if (opened || ImGui::IsItemHovered() || Detail::KeyboardFocusVisible())
                        draw->AddRectFilled(a, b, ImGui::GetColorU32(t.neutral.resting.background), 6 * s);
                    text.Fit(text.Width())
                        .Draw(
                            {x + 6 * s, origin.y + (height - ImGui::GetFontSize()) / 2}, {a.x, a.y, b.x, b.y},
                            ImGui::GetColorU32(t.text), draw
                        );
                    x = b.x + 2 * s;
                }
                if (opened) {
                    Detail::MenuContents(menu.items, Detail::MenuKind::Menubar);
                    ImGui::EndMenu();
                }
            }
            draw->PopClipRect();
            ImGui::PopClipRect();
        }
    } // namespace

    void Menubar(std::string_view id, std::span<const MenuSection> menus) {
        ComponentScope componentScope(Component::Menubar);
        Detail::Skin bar(id);
        const auto& [t, s] = bar.style;
        const float height = std::max(32 * s, ImGui::GetFontSize() + 12 * s);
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
} // namespace ImGida
