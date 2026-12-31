#include <ImGida/HoverCard.hpp>
#include <ImGida/Theme.hpp>
#include "detail/MenuSurface.hpp"
#include "detail/Popup.hpp"
#include <algorithm>

namespace ImGida {
    namespace {
        void PositionHoverCard(
            ImVec2 a,
            ImVec2 b,
            const HoverCardOptions& options,
            float scale,
            float height
        ) {
            const auto* vp = ImGui::GetMainViewport();
            const float edge = 4 * scale;
            const ImVec2 lo{vp->WorkPos.x + edge, vp->WorkPos.y + edge};
            const ImVec2 hi{vp->WorkPos.x + vp->WorkSize.x - edge, vp->WorkPos.y + vp->WorkSize.y - edge};
            const float width = std::clamp(options.width * scale, 1.f, std::max(1.f, hi.x - lo.x));
            const float gap = std::max(0.f, options.sideOffset * scale);
            const float shift = options.alignOffset * scale;
            const float left = a.x - lo.x - gap, right = hi.x - b.x - gap;
            const bool lateral = options.side == HoverCardSide::Left || options.side == HoverCardSide::Right;
            // Prefer the opposite side before falling back to vertical placement on narrow screens.
            if (lateral && std::max(left, right) >= width) {
                const bool before = options.side == HoverCardSide::Left ? left >= width : right < width;
                const float y =
                    std::clamp((a.y + b.y - height) / 2 + shift, lo.y, std::max(lo.y, hi.y - height));
                ImGui::SetNextWindowPos({before ? a.x - gap - width : b.x + gap, y});
                ImGui::SetNextWindowSizeConstraints({width, 0}, {width, std::max(1.f, hi.y - lo.y)});
            } else {
                const float above = a.y - lo.y - gap, below = hi.y - b.y - gap;
                bool top = options.side == HoverCardSide::Top;
                if ((top ? above : below) < height)
                    top = above > below;
                const float x =
                    std::clamp((a.x + b.x - width) / 2 + shift, lo.x, std::max(lo.x, hi.x - width));
                ImGui::SetNextWindowPos(
                    {x, top ? a.y - gap : b.y + gap}, ImGuiCond_Always, {0, top ? 1.f : 0.f}
                );
                ImGui::SetNextWindowSizeConstraints({width, 0}, {width, std::max(1.f, top ? above : below)});
            }
        }
    } // namespace

    void HoverCard(std::string_view id, const Content& preview, float width) {
        HoverCard(id, preview, {.width = width});
    }

    void HoverCard(std::string_view id, const Content& preview, const HoverCardOptions& options) {
        ComponentScope componentScope(Component::HoverCard, options.style, false);
        const bool hover = ImGui::IsItemHovered(ImGuiHoveredFlags_NoNavOverride);
        const bool focus = Detail::KeyboardFocusVisible();
        const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
        Detail::Skin skin(id);
        auto* store = ImGui::GetStateStorage();
        const auto startKey = ImGui::GetID("start"), lastKey = ImGui::GetID("last");
        const auto frameKey = ImGui::GetID("frame"), dismissed = ImGui::GetID("dismissed");
        const int frame = ImGui::GetFrameCount();
        const float now = static_cast<float>(ImGui::GetTime());

        // A trigger that skipped a frame starts a new hover. Escape suppresses reopening
        // until both the pointer and keyboard focus leave the trigger.
        const bool fresh = store->GetInt(frameKey, -1) < frame - 1;
        store->SetInt(frameKey, frame);
        const bool escape = ImGui::IsKeyPressed(ImGuiKey_Escape, false);
        if (fresh || escape) {
            store->SetBool(dismissed, escape);
            store->SetFloat(lastKey, -1);
            store->SetFloat(startKey, -1);
        }
        if (store->GetBool(dismissed)) {
            if (hover || focus)
                return;
            store->SetBool(dismissed, false);
        }

        const float last = store->GetFloat(lastKey, -1);
        const bool open = last >= 0 && now - last <= std::max(0.f, options.closeDelay);
        float start = store->GetFloat(startKey, -1);
        if (hover || focus) {
            if (start < 0)
                store->SetFloat(startKey, start = now);
            // Returning from the card during the grace period keeps the same preview open.
            if (!open && !focus && now - start < options.openDelay)
                return;
            store->SetFloat(lastKey, now);
        } else {
            if (start >= 0)
                store->SetFloat(startKey, -1);
            if (!open)
                return;
        }

        const float s = skin.style.scale;
        skin.Surface();
        skin.Var(ImGuiStyleVar_WindowPadding, {10 * s, 10 * s});
        skin.Var(ImGuiStyleVar_ItemSpacing, {8 * s, 4 * s});
        skin.Var(ImGuiStyleVar_PopupBorderSize, 0);
        const auto heightKey = ImGui::GetID("preview-height");
        PositionHoverCard(a, b, options, s, store->GetFloat(heightKey, 104 * s));
        // A normal window falls behind its host when the trigger takes focus.
        // The tooltip layer stays above it without stealing keyboard focus.
        const auto card = ImGui::GetID("card");
        if (ImGui::BeginTooltip()) {
            ImGui::PushID(static_cast<int>(card));
            Detail::MenuShadow();
            if (preview)
                preview();
            const auto& style = ImGui::GetStyle();
            store->SetFloat(heightKey, ImGui::GetCursorPosY() - style.ItemSpacing.y + style.WindowPadding.y);
            // Tooltip windows ignore input, so check the actual card bounds.
            const auto pos = ImGui::GetWindowPos(), size = ImGui::GetWindowSize();
            if (ImGui::IsMouseHoveringRect(pos, {pos.x + size.x, pos.y + size.y}, false))
                store->SetFloat(lastKey, now);
            ImGui::PopID();
            ImGui::EndTooltip();
        }
    }

    void HoverCardContent(std::string_view title, std::string_view description, std::string_view caption) {
        ComponentScope componentScope(Component::HoverCard);
        Detail::PanelHeader(title, description, false);
        if (!caption.empty()) {
            Detail::FontScope small(nullptr, ImGui::GetStyle().FontSizeBase * 12 / 14);
            ImGui::Dummy(
                Detail::TextBlock(
                    caption, ImGui::GetContentRegionAvail().x, ImGui::GetFontSize() * 4 / 3, true,
                    ImGui::GetCursorScreenPos(), ImGui::GetColorU32(ImGuiCol_TextDisabled)
                )
            );
        }
    }
} // namespace ImGida
