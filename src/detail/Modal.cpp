#include "Modal.hpp"
#include "MenuSurface.hpp"
#include "Icons.hpp"
#include <algorithm>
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

        void ModalHeader(
            std::string_view title,
            std::string_view description,
            const ThemeSelection& style,
            bool& open,
            bool showCloseButton
        ) {
            const auto& [t, s] = style;
            ImGui::BeginGroup();
            ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 8 * s);
            const float closeSize = showCloseButton ? ControlHeight(t.metrics.compact, s) : 0;
            if (showCloseButton) {
                // The close target extends into the padding without sizing the title line.
                const auto start = ImGui::GetCursorScreenPos();
                const float x = start.x + ImGui::GetContentRegionAvail().x + 8 * s - closeSize;
                ImGui::SetCursorScreenPos({x, start.y - 8 * s});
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
                Text(title, t.text, {.tight = true, .rightInset = closeSize});
            }
            Text(description, t.mutedText, {.rightInset = title.empty() ? closeSize : 0.f});
            ImGui::PopStyleVar();
            ImGui::EndGroup();
        }

        void ScrollableBody(const Content& body, const DialogOptions& options, float scale) {
            // Reserve two viewport margins and the panel's bottom padding. Until the
            // footer has been measured, allow for a divider, padding and one button row.
            const float footer =
                options.footer
                    ? ImGui::GetStateStorage()->GetFloat(ImGui::GetID("##footer-height"), 65.f) * scale
                    : 0;
            const float room =
                ImGui::GetMainViewport()->WorkSize.y - 48 * scale - ImGui::GetCursorPosY() - footer;
            const float height = std::clamp(options.scrollHeight * scale, 1.f, std::max(1.f, room));
            const bool appearing = ImGui::IsWindowAppearing();
            if (appearing) {
                // Focus the region itself so Page Up/Down also work with text-only content.
                ImGui::SetNextWindowScroll({0, 0});
                ImGui::SetNextWindowFocus();
            }
            if (ImGui::BeginChild(
                    "##body", {0, height}, ImGuiChildFlags_None,
                    ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar
                )) {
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
        ModalKind kind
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
            skin.Var(ImGuiStyleVar_WindowPadding, {16 * s, 16 * s});
        skin.Color(ImGuiCol_WindowBg, t.surface);
        const bool darkBackdrop = t.canvas.x < .5f;
        const float dim = darkBackdrop ? .55f : command ? .20f : .10f;
        skin.Color(ImGuiCol_ModalWindowDimBg, {0, 0, 0, dim});
        skin.Var(ImGuiStyleVar_ItemSpacing, {8 * s, 16 * s});
        char name[40];
        std::snprintf(name, sizeof(name), "###ImGidaModal%08X", ImGui::GetID("modal"));
        bool shown = ImGui::IsPopupOpen(name);
        if (!open && !shown)
            return;
        if (open && !shown)
            ImGui::OpenPopup(name);
        auto* vp = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(vp->GetWorkCenter(), ImGuiCond_Always, {0.5f, 0.5f});
        ImGui::SetNextWindowSize(
            {std::clamp(options.width * s, 1.f, std::max(1.f, vp->WorkSize.x - 32 * s)), 0}
        );
        ImGui::SetNextWindowSizeConstraints({1, 1}, {vp->WorkSize.x, vp->WorkSize.y});
        if (!ImGui::BeginPopupModal(
                name, nullptr,
                ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove |
                    ImGuiWindowFlags_NoSavedSettings
            ))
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
                    ModalHeader(title, description, skin.style, open, options.showCloseButton);
                    ImGui::PopID();
                }
            }
            if (body || options.footer) {
                auto compact = t;
                compact.metrics.fieldLabelPaddingY = 0;
                ThemeScope scope(compact, s);
                if (body && options.scrollHeight > 0) {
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
            const bool top = ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows);
            if (top && !nested && !childHadFocus && ImGui::IsKeyPressed(ImGuiKey_Escape, false))
                open = false;
            if (!alert && top && !ImGui::IsWindowAppearing() && ImGui::IsMouseClicked(0) &&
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
        ImGui::BeginGroup();
        if (actions)
            actions();
        ImGui::EndGroup();
        if (actionWidth <= 0)
            store->SetFloat(key, ImGui::GetItemRectSize().x);
    }
} // namespace ImGida::Detail
