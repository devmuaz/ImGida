#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Kbd.hpp>
#include <ImGida/Tooltip.hpp>

#include <cmath>
#include <string_view>

namespace ImGida::Tests {
    void KbdInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {540 * scale, 300 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        int clicks = 0;
        bool shown = false;
        ImVec2 target{};
        const Content body = [&] {
            ThemeScope scope(scale == 1.5f ? DarkTheme() : LightTheme(), scale);
            const ImVec2 cursor = ImGui::GetCursorScreenPos();
            Kbd("");
            Check(
                KbdWidth("") == 0 && ImGui::GetCursorScreenPos().y == cursor.y, "empty keys have no footprint"
            );
            Kbd("K");
            Check(
                ImGui::GetItemID() == 0 && ImGui::GetItemRectSize().x == 20 * scale &&
                    ImGui::GetItemRectSize().y == 20 * scale,
                "keycaps are passive and scale once"
            );
            KbdGroup({"⌘", "⇧", "⌥", "⌃", "↵", "⌫"});
            Check(ImGui::GetItemRectSize().x == 140 * scale, "modifier keys use one square per symbol");
            constexpr std::string_view keys[] = {"Ctrl", "", "P"};
            const KbdGroupOptions group{.gap = 6, .separator = "+"};
            const float width = KbdGroupWidth(keys, group) * scale;
            KbdGroup(keys, group);
            Check(
                std::abs(ImGui::GetItemRectSize().x - width) < .1f &&
                    std::abs(width - (KbdWidth("Ctrl") + 32) * scale - ImGui::CalcTextSize("+").x) < .1f,
                "key group measurement includes the separator and skips empty keys"
            );

            constexpr std::string_view enter[] = {"↵"};
            (void)Button("plain", "Accept", {.variant = ButtonVariant::Outline});
            const float plain = ImGui::GetItemRectSize().x;
            clicks += Button("accept", "Accept", {.variant = ButtonVariant::Outline, .keys = enter});
            const auto id = ImGui::GetItemID();
            const auto end = ImGui::GetItemRectMax();
            target = {end.x - 16 * scale, end.y - 16 * scale};
            Check(ImGui::GetItemRectSize().x == plain + 28 * scale, "button reserves space for its keycap");
            shown = Tooltip("Print Document", {.delay = 0, .keys = keys});
            Check(ImGui::GetItemID() == id, "keycap tooltip preserves its trigger");
            (void)Button("narrow", "OK", {.width = 48, .keys = keys});
            Check(ImGui::GetItemRectSize().x == 48 * scale, "optional keycaps respect explicit button width");
        };
        host.Frame(body);
        host.Click(target, body);
        Check(clicks == 1 && shown, "keycap shares the button hit target and tooltip");
        host.Key(ImGuiKey_Escape, body);
        Check(!shown, "Escape dismisses a tooltip with keys");
    }
} // namespace ImGida::Tests
