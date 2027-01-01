#include "Modal.hpp"
#include "MenuSurface.hpp"
#include "Icons.hpp"
#include <algorithm>
#include <cfloat>
#include <cstdio>

namespace ImGida::Detail {
    namespace {
        void PopupStyle(Skin& skin) {
            skin.Surface();
            float s = skin.style.scale;
            skin.Var(ImGuiStyleVar_WindowPadding, {8 * s, 8 * s});
            skin.Var(ImGuiStyleVar_ItemSpacing, {8 * s, 5 * s});
            skin.Var(ImGuiStyleVar_PopupRounding, 10 * s);
        }

        // Keep the grab point in the caller's ID scope so we can position the popup before Begin.
        // Only the header captures a drag, leaving controls and scrollable panes independent.
        struct HeaderDrag {
            ImGuiStorage* state = ImGui::GetStateStorage();
            ImGuiID moved = ImGui::GetID("moved"), dragging = ImGui::GetID("dragging");
            ImGuiID x = ImGui::GetID("left"), y = ImGui::GetID("top"), height = ImGui::GetID("height");

            void Place(const ImGuiViewport& viewport, ImVec2 size, bool shown, bool movable) const {
                if (movable && !shown)
                    state->SetBool(moved, false);
                if (!movable || !state->GetBool(moved)) {
                    ImGui::SetNextWindowPos(viewport.GetWorkCenter(), ImGuiCond_Always, {.5f, .5f});
                    return;
                }
                const auto delta = state->GetBool(dragging) ? ImGui::GetMouseDragDelta(0, 0) : ImVec2{};
                const auto min = viewport.WorkPos;
                const auto room = viewport.WorkSize;
                if (size.y <= 0)
                    size.y = state->GetFloat(height);
                ImGui::SetNextWindowPos(
                    {std::clamp(state->GetFloat(x) + delta.x, min.x, min.x + std::max(0.f, room.x - size.x)),
                     std::clamp(state->GetFloat(y) + delta.y, min.y, min.y + std::max(0.f, room.y - size.y))}
                );
            }

            void Capture(float headerHeight, float rightInset) const {
                const auto pos = ImGui::GetWindowPos();
                const auto size = ImGui::GetWindowSize();
                ImGui::SetCursorScreenPos(pos);
                ImGui::InvisibleButton("drag", {std::max(1.f, size.x - rightInset), headerHeight});
                const bool active = ImGui::IsItemActive();
                if (ImGui::IsItemActivated())
                    state->SetBool(moved, true);
                if (!active || ImGui::IsItemActivated()) {
                    state->SetFloat(x, pos.x);
                    state->SetFloat(y, pos.y);
                }
                state->SetBool(dragging, active);
                state->SetFloat(height, size.y);
            }
        };

        void ModalHeader(
            std::string_view title,
            std::string_view description,
            const ThemeSelection& style,
            bool& open,
            const DialogOptions& options,
            const HeaderDrag& drag
        ) {
            const auto& [t, s] = style;
            const auto origin = ImGui::GetWindowPos();
            const auto padding = ImGui::GetStyle().WindowPadding;
            const float width = ImGui::GetWindowWidth();
            const bool separate = options.showHeaderSeparator;
            const float inset = (separate ? 12 : 8) * s;
            const float compact = ControlHeight(t.metrics.compact, s);
            const float closeSize = options.showCloseButton ? compact : 0;
            const float side = 16 * s;
            const float right = side - padding.x;
            ImGui::SetCursorPos({side, separate ? inset : side});
            ImGui::BeginGroup();
            ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 8 * s);
            if (options.showCloseButton) {
                // The close target extends into the padding without sizing the title line.
                const auto start = ImGui::GetCursorScreenPos();
                ImGui::SetCursorScreenPos({origin.x + width - inset - closeSize, origin.y + inset});
                if (ButtonInRegion(
                        "close", "",
                        {.size = Size::Compact,
                         .variant = ButtonVariant::Ghost,
                         .radius = 8.f,
                         .icon = Icons::Close},
                        closeSize
                    ))
                    open = false;
                ImGui::SetCursorScreenPos(start);
            }
            {
                FontScope face(t.mediumFont, ImGui::GetStyle().FontSizeBase * 16 / 14);
                const float pad = separate ? std::max(0.f, (compact - ImGui::GetFontSize()) / 2) : 0;
                Text(title, t.text, {.tight = true, .rightInset = right + closeSize, .paddingY = pad});
            }
            Text(description, t.mutedText, {.rightInset = right + (title.empty() ? closeSize : 0.f)});
            if (title.empty() && description.empty())
                ImGui::Dummy({});
            ImGui::PopStyleVar();
            ImGui::EndGroup();
            float bottom = ImGui::GetItemRectMax().y;
            if (separate)
                bottom += inset;
            if (options.movable)
                drag.Capture(bottom - origin.y, options.showCloseButton ? inset + compact : 0);
            if (separate) {
                ImGui::GetWindowDrawList()->AddRectFilled(
                    {origin.x, bottom}, {origin.x + width, bottom + s}, ImGui::GetColorU32(t.border)
                );
                bottom += s;
            }
            if (separate || options.movable || padding.y != side) {
                ImGui::SetCursorScreenPos({origin.x + padding.x, bottom + padding.y});
                ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 0);
                ImGui::Dummy({});
                ImGui::PopStyleVar();
            }
        }

        void ScrollableBody(const Content& body, const DialogOptions& options, float scale) {
            // Reserve two viewport margins and the panel's bottom padding. Until the
            // footer has been measured, allow for a divider, padding and one button row.
            const float buttonHeight = CurrentTheme().ControlDimensions().height;
            const float footer = options.footer ? ImGui::GetStateStorage()->GetFloat(
                                                      ImGui::GetID("##footer-height"), 33.f + buttonHeight
                                                  ) * scale
                                                : 0;
            const float limit = options.height > 0 ? ImGui::GetWindowHeight()
                                                   : ImGui::GetMainViewport()->WorkSize.y - 32 * scale;
            const float room = limit - ImGui::GetStyle().WindowPadding.y - ImGui::GetCursorPosY() - footer;
            float height = std::max(1.f, room);
            ImGuiChildFlags childFlags = ImGuiChildFlags_None;
            if (options.height <= 0 && options.scrollHeight > 0) {
                height = std::clamp(options.scrollHeight * scale, 1.f, height);
            } else if (options.height <= 0) {
                const float cap = std::clamp(options.maxBodyHeight * scale, 1.f, height);
                ImGui::SetNextWindowSizeConstraints({0, 1}, {FLT_MAX, cap});
                childFlags = ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysAutoResize;
                height = 0;
            }
            const bool appearing = ImGui::IsWindowAppearing();
            if (appearing || options.resetScroll)
                ImGui::SetNextWindowScroll({0, 0});
            if (appearing) {
                // Focus the region itself so Page Up/Down also work with text-only content.
                ImGui::SetNextWindowFocus();
            }
            ImGuiWindowFlags flags = ImGuiWindowFlags_NoBackground;
            if (options.horizontalBodyScroll)
                flags |= ImGuiWindowFlags_HorizontalScrollbar;
            else if (!options.showBodyScrollbar)
                flags |= ImGuiWindowFlags_NoScrollbar;
            if (ImGui::BeginChild("##body", {0, height}, childFlags, flags)) {
                if (appearing)
                    ImGui::SetKeyboardFocusHere();
                body();
            }
            ImGui::EndChild();
        }
    } // namespace

    void Modal(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        bool& open,
        const Content& body,
        const DialogOptions& options,
        ModalKind kind,
        bool dismissOnEscape
    ) {
        const bool alert = kind == ModalKind::Alert;
        const bool command = kind == ModalKind::Command;
        Skin skin(id);
        PopupStyle(skin);
        const auto& [t, s] = skin.style;
        skin.Var(ImGuiStyleVar_WindowRounding, 14 * s);
        skin.Var(ImGuiStyleVar_WindowBorderSize, 0);
        if (command)
            skin.Var(ImGuiStyleVar_PopupRounding, 14 * s);
        else
            skin.Var(
                ImGuiStyleVar_WindowPadding,
                {std::max(0.f, options.bodyPadding.x) * s, std::max(0.f, options.bodyPadding.y) * s}
            );
        skin.Color(ImGuiCol_WindowBg, t.surface);
        const bool darkBackdrop = t.canvas.x < .5f;
        const float dim = darkBackdrop ? .55f : command ? .20f : .10f;
        skin.Color(ImGuiCol_ModalWindowDimBg, {0, 0, 0, dim});
        skin.Var(ImGuiStyleVar_ItemSpacing, {8 * s, 16 * s});
        char name[40];
        std::snprintf(name, sizeof(name), "###ImGidaModal%08X", ImGui::GetID("modal"));
        const bool shown = ImGui::IsPopupOpen(name);
        const bool disabled = InDisabledGroup();
        // A disabled dialog may have been displaced by a sibling confirmation.
        // Keep its request pending instead of taking the popup slot back every frame.
        if (!shown && (!open || disabled))
            return;
        if (open && !shown)
            ImGui::OpenPopup(name);
        auto* vp = ImGui::GetMainViewport();
        const auto extent = [s](float requested, float available) {
            return std::clamp(requested * s, 1.f, std::max(1.f, available - 32 * s));
        };
        const ImVec2 requested{extent(options.width, vp->WorkSize.x),
                               options.height > 0 ? extent(options.height, vp->WorkSize.y) : 0};
        const HeaderDrag drag;
        drag.Place(*vp, requested, shown, options.movable);
        ImGui::SetNextWindowSize(requested);
        if (kind == ModalKind::Dialog) {
            // The footer can measure beyond the previous right edge without widening the scroll area.
            const float innerWidth = requested.x - 2 * ImGui::GetStyle().WindowPadding.x;
            ImGui::SetNextWindowContentSize({std::max(1.f, innerWidth), 0});
        }
        ImGui::SetNextWindowSizeConstraints({1, 1}, {vp->WorkSize.x, vp->WorkSize.y});
        const bool scrolling =
            body && (options.scrollHeight > 0 || options.height > 0 || options.maxBodyHeight > 0);
        ImGuiWindowFlags flags = ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar |
                                 ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings;
        // The body owns scrolling. Don't let its previous height add a second scrollbar
        // to the entire panel while the viewport or the body shrinks.
        if (scrolling)
            flags |= ImGuiWindowFlags_NoScrollbar;
        if (!ImGui::BeginPopupModal(name, nullptr, flags))
            return;
        if (open) {
            if (command) {
                MenuShadow(true);
            } else {
                const auto pos = ImGui::GetWindowPos(), size = ImGui::GetWindowSize();
                auto* draw = ImGui::GetWindowDrawList();
                draw->PushClipRectFullScreen();
                draw->AddRect(
                    {pos.x - s, pos.y - s}, {pos.x + size.x + s, pos.y + size.y + s},
                    ImGui::GetColorU32(ImGuiCol_Text, .1f), 15 * s, 0, s
                );
                draw->PopClipRect();

                if (!alert) {
                    // Keep built-in controls separate from caller IDs such as a footer's "close".
                    ImGui::PushID("##ImGidaDialogHeader");
                    ModalHeader(title, description, skin.style, open, options, drag);
                    ImGui::PopID();
                }
            }
            if (body || options.footer) {
                auto compact = t;
                compact.metrics.fieldLabelPaddingY = 0;
                ThemeScope scope(compact, s);
                if (scrolling) {
                    ScrollableBody(body, options, s);
                } else {
                    if (!alert && ImGui::IsWindowAppearing())
                        ImGui::SetKeyboardFocusHere();
                    if (body)
                        body();
                }
                if (options.footer) {
                    const float start = ImGui::GetCursorPosY();
                    ModalFooter(options.footer, 0, options.footerAlign);
                    const float height = (ImGui::GetCursorPosY() - start) / s;
                    ImGui::GetStateStorage()->SetFloat(ImGui::GetID("##footer-height"), height);
                }
            }

            // A nested popup may already have closed this frame. Keep its Escape press
            // from also dismissing the dialog underneath.
            auto childKey = ImGui::GetID("child-popup");
            bool nested = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId);
            bool childHadFocus = ImGui::GetStateStorage()->GetBool(childKey);
            ImGui::GetStateStorage()->SetBool(childKey, nested);
            const bool top = !disabled && ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows);
            if (dismissOnEscape && top && !nested && !childHadFocus &&
                ImGui::IsKeyPressed(ImGuiKey_Escape, false))
                open = false;
            if (!alert && options.dismissOnBackdrop && top && !nested && !childHadFocus &&
                !ImGui::IsWindowAppearing() && ImGui::IsMouseClicked(0) &&
                !ImGui::IsWindowHovered(
                    ImGuiHoveredFlags_RootAndChildWindows | ImGuiHoveredFlags_AllowWhenBlockedByActiveItem
                ))
                open = false;
        }
        if (!open)
            ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }

    void ModalFooter(const Content& actions, float actionWidth, DialogFooterAlign align) {
        const auto [t, s] = ThemeSelection::Current();
        auto* store = ImGui::GetStateStorage();
        auto key = ImGui::GetID("##footer-width");
        float room = ImGui::GetContentRegionAvail().x;
        const float groupWidth = actionWidth > 0 ? actionWidth : store->GetFloat(key, room);
        const float offset = align == DialogFooterAlign::Start ? 0.f : std::max(0.f, room - groupWidth);
        auto pos = ImGui::GetCursorScreenPos(), win = ImGui::GetWindowPos();
        auto* draw = ImGui::GetWindowDrawList();
        float right = win.x + ImGui::GetWindowWidth();
        const float divider = s;
        ImVec4 bg = t.neutral.resting.background;
        bg.w = .5f;
        const float bottom = win.y + ImGui::GetWindowHeight();
        if (pos.y < bottom) {
            draw->PushClipRect(win, {right, bottom}, false);
            draw->AddRectFilled(
                {win.x, pos.y}, {right, bottom}, ImGui::GetColorU32(bg), 14 * s,
                ImDrawFlags_RoundCornersBottom
            );
            draw->AddRectFilled({win.x, pos.y}, {right, pos.y + divider}, ImGui::GetColorU32(t.border));
            draw->PopClipRect();
        }
        ImGui::SetCursorScreenPos({pos.x + offset, pos.y + divider + 16 * s});
        const bool measure = align == DialogFooterAlign::End && actionWidth <= 0;
        const float width = ActionGroup("##footer", actions, measure ? room : 0);
        if (actionWidth <= 0)
            store->SetFloat(key, width);
    }
} // namespace ImGida::Detail
