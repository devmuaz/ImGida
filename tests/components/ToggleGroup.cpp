#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Toggle.hpp>
#include <ImGida/ToggleGroup.hpp>

#include <cstdint>

namespace ImGida::Tests {
    void ToggleGroupInteractions(const Theme& theme, float scale) {
        Host host;
        constexpr Option formats[] = {
            {.id = "one", .label = "", .icon = TestIcon},
            {.id = "locked", .label = "", .disabled = true, .icon = TestIcon},
            {.id = "three", .label = "", .icon = TestIcon},
        };
        std::uint8_t pressed[] = {0, 1, 0};
        int selected = 1, changes = 0;
        bool disabled = false;
        ImVec2 icons{}, cards{};
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            icons = ImGui::GetCursorScreenPos();
            changes += ToggleGroup(
                "format", formats, pressed, Orientation::Vertical, {.spacing = 4, .disabled = disabled}
            );
            const auto size = ImGui::GetItemRectSize();
            Check(size.x == 36 * scale && size.y == 104 * scale, "vertical icon dimensions and spacing");

            cards = ImGui::GetCursorScreenPos();
            int drawn = 0;
            changes += ToggleGroup(
                "card", choices, selected, Orientation::Horizontal,
                {
                    .variant = ToggleVariant::Outline,
                    .itemSize = {64, 64},
                    .radius = 14,
                    .drawItem =
                        [&](int index, bool) {
                            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
                            Check(
                                index == drawn++ && a.x == cards.x + index * 72 * scale,
                                "card order and scaled gap"
                            );
                            Check(
                                b.x - a.x == 64 * scale && b.y - a.y == 64 * scale,
                                "custom toggle target scales once"
                            );
                            const auto* draw = ImGui::GetWindowDrawList();
                            Check(
                                draw->GetClipRectMin().x == a.x && draw->GetClipRectMax().x == b.x,
                                "custom drawing clips to its item"
                            );
                        },
                }
            );
            Check(drawn == 4, "one draw callback per visible card");
        };
        host.Frame(body);
        host.Click({icons.x + 12 * scale, icons.y + 16 * scale}, body);
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_DownArrow, body);
        host.Frame(body);
        Check(changes == 1 && pressed[0] && !pressed[2], "arrow keys only move toggle group focus");
        host.Key(ImGuiKey_Space, body);
        Check(
            changes == 2 && pressed[0] && pressed[1] && pressed[2],
            "Space toggles independently after skipping the disabled option"
        );
        host.Key(ImGuiKey_Home, body);
        host.Frame(body);
        host.Key(ImGuiKey_Enter, body);
        Check(changes == 3 && !pressed[0] && pressed[2], "Home and Enter toggle the first item");
        disabled = true;
        host.Click({icons.x + 12 * scale, icons.y + 88 * scale}, body);
        Check(changes == 3 && pressed[2], "disabled group blocks edits and preserves values");
        const ImVec2 third{cards.x + 176 * scale, cards.y + 32 * scale};
        host.Click(third, body);
        Check(selected == 2 && changes == 4, "custom card selects by index");
        host.Click(third, body);
        Check(selected == -1 && changes == 5, "activating selected card clears it");
        host.Frame([&] {
            ThemeScope scope(theme, scale);
            (void)ToggleGroup(
                "joined", formats, pressed, Orientation::Horizontal,
                {.variant = ToggleVariant::Outline, .spacing = 0}
            );
            Check(ImGui::GetItemRectSize().x == 102 * scale, "joined toggles have no gaps");
            const auto before = ImGui::GetCursorScreenPos();
            Check(
                !ToggleGroup("mismatch", choices, pressed) && before.y == ImGui::GetCursorScreenPos().y,
                "mismatched multi-selection span submits no items"
            );
        });
    }
} // namespace ImGida::Tests
