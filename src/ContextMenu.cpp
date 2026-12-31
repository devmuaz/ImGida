#include <ImGida/ContextMenu.hpp>
#include <ImGida/Theme.hpp>
#include "detail/MenuSurface.hpp"
#include <algorithm>

namespace ImGida {
    namespace {
        ImVec2 ContextPosition(
            ImVec2 a,
            ImVec2 b,
            ImVec2 size,
            const ContextMenuOptions& options,
            float scale
        ) {
            const auto* vp = ImGui::GetMainViewport();
            const ImVec2 lo = vp->WorkPos, hi{lo.x + vp->WorkSize.x, lo.y + vp->WorkSize.y};
            const float gap = options.sideOffset * scale;
            const auto place =
                [gap](float start, float end, float before, float after, float length, bool forward) {
                    const float roomBefore = start - before - gap, roomAfter = after - end - gap;
                    if ((forward ? roomAfter : roomBefore) < length)
                        forward = roomAfter > roomBefore;
                    return forward ? end + gap : start - gap - length;
                };
            const auto align = [&](float start, float end, float before, float after, float length) {
                if (options.align == ContextMenuAlign::Center)
                    return (start + end - length) / 2;
                if (options.align == ContextMenuAlign::End)
                    return end - length < before ? start : end - length;
                return start + length > after ? end - length : start;
            };
            const auto side = options.side;
            const bool vertical = side == ContextMenuSide::Top || side == ContextMenuSide::Bottom;
            const float x = vertical ? align(a.x, b.x, lo.x, hi.x, size.x)
                                     : place(a.x, b.x, lo.x, hi.x, size.x, side == ContextMenuSide::Right);
            const float y = vertical ? place(a.y, b.y, lo.y, hi.y, size.y, side == ContextMenuSide::Bottom)
                                     : align(a.y, b.y, lo.y, hi.y, size.y);
            return {std::clamp(x, lo.x, std::max(lo.x, hi.x - size.x)),
                    std::clamp(y, lo.y, std::max(lo.y, hi.y - size.y))};
        }
    } // namespace

    void ContextMenu(std::string_view id, const Content& items, float width) {
        ContextMenu(id, items, {.width = width});
    }

    void ContextMenu(std::string_view id, const Content& items, const ContextMenuOptions& options) {
        ComponentScope componentScope(Component::ContextMenu, options.style, false);
        const bool keyboard =
            ImGui::IsItemFocused() && (ImGui::IsKeyPressed(ImGuiKey_Menu, false) ||
                                       (ImGui::GetIO().KeyShift && ImGui::IsKeyPressed(ImGuiKey_F10, false)));
        bool pointer = ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup) &&
                       ImGui::IsMouseClicked(ImGuiMouseButton_Right);
        Detail::Skin skin(id);
        Detail::MenuSurface(skin);
        skin.Var(ImGuiStyleVar_PopupBorderSize, 0);
        float s = skin.style.scale;
        auto* store = ImGui::GetStateStorage();
        const auto xKey = ImGui::GetID("anchor-x"), yKey = ImGui::GetID("anchor-y");
        const auto rightKey = ImGui::GetID("anchor-right"), bottomKey = ImGui::GetID("anchor-bottom");
        const auto hKey = ImGui::GetID("height");

        // Capture the click point or the keyboard target's bounds once. Moving the
        // pointer into the menu must leave its anchor in place.
        if (pointer || keyboard) {
            const auto a = pointer ? ImGui::GetMousePos() : ImGui::GetItemRectMin();
            const auto b = pointer ? a : ImGui::GetItemRectMax();
            if (!pointer)
                ImGui::SetNavCursorVisible(true);
            store->SetFloat(xKey, a.x);
            store->SetFloat(yKey, a.y);
            store->SetFloat(rightKey, b.x);
            store->SetFloat(bottomKey, b.y);
            ImGui::OpenPopup("context");
        }
        if (!ImGui::IsPopupOpen("context"))
            return;

        auto* vp = ImGui::GetMainViewport();
        const float w = std::clamp(options.width * s, 1.f, std::max(1.f, vp->WorkSize.x));
        const float h = std::min(vp->WorkSize.y, store->GetFloat(hKey, 0));
        const ImVec2 a{store->GetFloat(xKey), store->GetFloat(yKey)};
        const ImVec2 b{store->GetFloat(rightKey), store->GetFloat(bottomKey)};
        ImGui::SetNextWindowPos(ContextPosition(a, b, {w, h}, options, s));
        ImGui::SetNextWindowSizeConstraints({w, 0}, {w, vp->WorkSize.y});
        if (ImGui::BeginPopup("context")) {
            Detail::MenuBody(items, Detail::MenuKind::Context);
            store->SetFloat(hKey, ImGui::GetCursorPosY() + ImGui::GetStyle().WindowPadding.y);
            ImGui::EndPopup();
        }
    }

    void ContextMenuArea(
        std::string_view id,
        std::string_view label,
        const Content& items,
        ImVec2 size,
        float width
    ) {
        ContextMenuArea(id, label, items, size, {.width = width});
    }

    void ContextMenuArea(
        std::string_view id,
        std::string_view label,
        const Content& items,
        ImVec2 size,
        const ContextMenuOptions& options
    ) {
        ComponentScope componentScope(Component::ContextMenu, options.style);
        Detail::Skin skin(id);
        const auto& [t, s] = skin.style;
        skin.Color(ImGuiCol_NavCursor, {});
        ImGui::InvisibleButton(
            "target", {skin.Width(size.x), std::max(1.f, size.y * s)}, ImGuiButtonFlags_EnableNav
        );
        if (ImGui::IsItemVisible()) {
            auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            Detail::DashedRect(*ImGui::GetWindowDrawList(), a, b, 14 * s, ImGui::GetColorU32(t.border), s);
            if (Detail::KeyboardFocusVisible())
                Detail::FocusBorder(a, b, 14 * s, t.focus, s);
            const float width = std::max(0.f, b.x - a.x - 12 * s);
            const float line = std::max(20 * s, ImGui::GetFontSize());
            const auto ink = ImGui::GetColorU32(t.text);
            const auto block = Detail::TextBlock(label, width, line, true);
            if (width >= ImGui::GetFontSize() && block.y <= b.y - a.y - 12 * s) {
                Detail::TextBlock(
                    label, width, line, true, {a.x + 6 * s, (a.y + b.y - block.y) / 2}, ink, true
                );
            } else {
                auto fitted = Detail::Label(label).Fit(width);
                fitted.Draw(
                    {(a.x + b.x - fitted.width) / 2, (a.y + b.y - ImGui::GetFontSize()) / 2},
                    {a.x, a.y, b.x, b.y}, ink
                );
            }
        }
        ContextMenu("menu", items, options);
    }
} // namespace ImGida
