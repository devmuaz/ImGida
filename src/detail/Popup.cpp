#include "Popup.hpp"
#include "MenuSurface.hpp"
#include <algorithm>

namespace ImGida::Detail {
    void AnchoredPopup(
        Skin& skin,
        bool activated,
        const Content& body,
        bool menu,
        const PopoverOptions& options
    ) {
        if (activated)
            ImGui::OpenPopup("content");
        if (!ImGui::IsPopupOpen("content"))
            return;
        const float s = skin.style.scale;
        if (menu) {
            MenuSurface(skin);
        } else {
            skin.Surface();
            skin.Var(ImGuiStyleVar_WindowPadding, {10 * s, 10 * s});
            skin.Var(ImGuiStyleVar_ItemSpacing, {8 * s, 8 * s});
        }
        skin.Var(ImGuiStyleVar_PopupRounding, std::max(0.f, options.radius) * s);
        skin.Var(ImGuiStyleVar_PopupBorderSize, 0);
        const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        const auto* vp = ImGui::GetMainViewport();
        const float edge = menu ? 4 * s : 0;
        const float maxWidth = std::max(1.f, vp->WorkSize.x - 2 * edge);
        const float width = std::clamp(options.width * s, 1.f, maxWidth);
        // Dropdowns can grow beyond their minimum width. Use the previous layout to
        // keep the full panel in view without submitting its actions twice.
        auto* store = ImGui::GetStateStorage();
        const auto widthKey = ImGui::GetID("panel-width"), heightKey = ImGui::GetID("panel-height");
        const float panelWidth = menu ? std::clamp(store->GetFloat(widthKey, width), width, maxWidth) : width;
        const float pivot = options.align == PopoverAlign::End     ? 1.f
                            : options.align == PopoverAlign::Start ? 0.f
                                                                   : .5f;
        const float anchor = a.x + (b.x - a.x - panelWidth) * pivot + options.alignOffset * s;
        const float left = vp->WorkPos.x + edge;
        const float x = std::clamp(anchor, left, left + (maxWidth - panelWidth));
        const float gap = options.sideOffset * s;
        const float below = vp->WorkPos.y + vp->WorkSize.y - b.y;
        const float above = a.y - vp->WorkPos.y;
        const float needed = store->GetFloat(heightKey, 140 * s) + gap + edge;
        const bool flip = below < needed && above > below;
        const float maxHeight = std::max(1.f, (flip ? above : below) - gap - edge);
        ImGui::SetNextWindowPos(
            {x + panelWidth * pivot, flip ? a.y - gap : b.y + gap}, ImGuiCond_Always,
            {pivot, flip ? 1.f : 0.f}
        );
        ImGui::SetNextWindowSizeConstraints({width, 0}, {menu ? maxWidth : width, maxHeight});
        if (ImGui::BeginPopup("content")) {
            if (menu) {
                MenuBody(body);
                store->SetFloat(widthKey, ImGui::GetWindowWidth());
                store->SetFloat(heightKey, ImGui::GetCursorPosY() + ImGui::GetStyle().WindowPadding.y);
            } else {
                MenuShadow();
                if (body)
                    body();
                const auto& style = ImGui::GetStyle();
                store->SetFloat(
                    heightKey, ImGui::GetCursorPosY() - style.ItemSpacing.y + style.WindowPadding.y
                );
            }
            ImGui::EndPopup();
        }
    }

    void PopupTrigger(
        std::string_view id,
        std::string_view label,
        const Content& body,
        bool menu,
        PopoverOptions placement,
        ButtonOptions trigger
    ) {
        Skin skin(id);
        if (GroupCorners() == ImDrawFlags_RoundCornersRight) {
            placement.align = PopoverAlign::End;
            if (menu && label.empty())
                trigger.width = 36;
        }
        bool activated;
        {
            ComponentScope button(Component::Button, trigger.style);
            activated = ButtonInRegion(
                "trigger", label, trigger, ImGui::GetContentRegionAvail().x, ImGui::IsPopupOpen("content")
            );
        }
        AnchoredPopup(skin, activated, body, menu, placement);
    }

    void PanelHeader(std::string_view title, std::string_view description, bool muted) {
        const auto [theme, scale] = ThemeSelection::Current();
        ImGui::BeginGroup();
        ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 4 * scale);
        Text(title, theme.text, {.medium = true});
        Text(description, muted ? theme.mutedText : theme.text);
        ImGui::PopStyleVar();
        ImGui::EndGroup();
    }
} // namespace ImGida::Detail
