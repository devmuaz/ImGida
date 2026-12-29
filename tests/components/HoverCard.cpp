#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/HoverCard.hpp>

#include <cmath>

namespace ImGida::Tests {
    void HoverCardInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {900 * scale, 600 * scale};
        host.io.DeltaTime = .05f;
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        HoverCardOptions options{.openDelay = 0};
        ImVec2 trigger{400, 250}, pos{}, size{};
        ImDrawList* previewDraw = nullptr;
        bool visible = false, caption = false;
        const Content body = [&] {
            ThemeScope scope(scale == 1.5f ? DarkTheme() : LightTheme(), scale);
            ImGui::SetCursorScreenPos({trigger.x * scale, trigger.y * scale});
            (void)Button("trigger", "Hover Here", {.variant = ButtonVariant::Link, .width = 100});
            visible = false;
            HoverCard(
                "preview",
                [&] {
                    visible = true;
                    previewDraw = ImGui::GetWindowDrawList();
                    pos = ImGui::GetWindowPos();
                    size = ImGui::GetWindowSize();
                    HoverCardContent("Hover Card", "First line\nSecond line", caption ? "C++20" : "");
                },
                options
            );
        };
        auto move = [&](float x, float y, int frames = 5) {
            host.io.AddMousePosEvent(x * scale, y * scale);
            for (int i = 0; i < frames; ++i)
                host.Frame(body);
        };
        auto at = [&](float x, float y) {
            return visible && std::abs(pos.x - x * scale) <= 1 && std::abs(pos.y - y * scale) <= 1;
        };
        auto checkSide = [&](HoverCardSide side, float x, float y) {
            options.side = side;
            move(trigger.x + 50, trigger.y + 16);
            Check(at(x, y), "hover card follows preferred side or flips away from the viewport edge");
        };
        checkSide(HoverCardSide::Bottom, 326, 286);
        Check(size.x == 256 * scale && size.y == 84 * scale, "hover card wraps content with compact padding");
        // The preview callback can still run even when the host entirely covers it.
        auto onTop = [&] {
            return visible && ImGui::GetDrawData()->CmdLists.back() == previewDraw;
        };
        host.Click({450 * scale, 266 * scale}, body);
        Check(onTop(), "clicking the trigger keeps the hover card above its host");
        host.Click({450 * scale, 315 * scale}, body);
        move(450, 315);
        Check(onTop(), "clicking inside the preview keeps it visible");
        move(10, 10);
        Check(!visible, "leaving the clicked preview closes it");
        options.openDelay = .35f;
        move(450, 266, 10);
        Check(onTop(), "hovering again after a click restores the visible preview");
        options.openDelay = 0;
        checkSide(HoverCardSide::Top, 326, 162);
        checkSide(HoverCardSide::Left, 140, 228);
        checkSide(HoverCardSide::Right, 504, 228);
        move(502, 266, 1);
        Check(visible, "hover card stays visible across the gap");
        move(520, 266, 10);
        Check(visible, "pointer inside the card keeps it open beyond the grace period");
        options.openDelay = .35f;
        move(450, 266);
        Check(visible, "returning to the trigger does not restart the open delay");
        move(10, 10);
        Check(!visible, "leaving the card closes it after the grace period");

        options.openDelay = 0;
        host.io.DisplaySize.x = 360 * scale;
        trigger = {130, 250};
        checkSide(HoverCardSide::Right, 56, 286);
        host.io.DisplaySize.x = 900 * scale;
        trigger = {10, 250};
        checkSide(HoverCardSide::Left, 114, 228);
        trigger = {790, 250};
        checkSide(HoverCardSide::Right, 530, 228);
        trigger = {400, 550};
        checkSide(HoverCardSide::Bottom, 326, 462);
        caption = true;
        trigger = {400, 10};
        options = {.width = 200, .sideOffset = 8, .alignOffset = 0, .openDelay = 0};
        checkSide(HoverCardSide::Top, 350, 50);
        Check(size.x == 200 * scale && size.y == 104 * scale, "custom width and optional caption");
        move(10, 10);
        options.openDelay = 100;
        host.Key(ImGuiKey_Tab, body);
        Check(visible, "keyboard focus opens a hover card immediately");
        host.Key(ImGuiKey_Escape, body);
        Check(!visible, "Escape dismisses a keyboard preview");
    }
} // namespace ImGida::Tests
