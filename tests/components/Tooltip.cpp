#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Tooltip.hpp>

#include <algorithm>

namespace ImGida::Tests {
    void TooltipInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {400 * scale, 240 * scale};
        host.io.DeltaTime = .05f;
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        TooltipOptions options{.delay = .2f, .maxWidth = 128};
        ButtonOptions button{.width = 96};
        bool visible = false;
        int clicks = 0;
        ImVec2 pos{150 * scale, 100 * scale};
        const Content body = [&] {
            ThemeScope scope(scale == 1.5f ? DarkTheme() : LightTheme(), scale);
            ImGui::SetCursorScreenPos(pos);
            if (Button("hint", "Invite", button))
                ++clicks;
            const auto cursor = ImGui::GetCursorScreenPos();
            const auto id = ImGui::GetItemID();
            Check(!Tooltip(""), "empty tooltip stays hidden");
            visible = Tooltip("Invite a new team member", options);
            const auto after = ImGui::GetCursorScreenPos();
            Check(
                ImGui::GetItemID() == id && cursor.x == after.x && cursor.y == after.y,
                "tooltip preserves the trigger and layout"
            );
        };
        host.Frame(body);
        host.io.AddMousePosEvent(pos.x + 10, pos.y + 10);
        host.Frame(body);
        Check(!visible, "pointer tooltip waits for its delay");
        for (int i = 0; i < 6; ++i)
            host.Frame(body);
        Check(visible, "sustained hover shows tooltip");
        host.Key(ImGuiKey_Escape, body);
        for (int i = 0; i < 6; ++i)
            host.Frame(body);
        Check(!visible, "Escape suppresses tooltip until hover ends");
        host.io.AddMousePosEvent(1, 1);
        host.Frame(body);
        options.delay = 0;
        button.width = 28; // Force an ellipsis. The caller's hint must still take priority.
        host.Click({pos.x + 10, pos.y + 10}, body);
        Check(visible && clicks == 1, "tooltip reopens without blocking activation");
        for (int i = 0; i < 10; ++i)
            host.Frame(body);
        Check(visible, "custom tooltip wins over a truncated label");
        button.width = 96;
        button.state = ButtonState::Disabled;
        options.colors = ColorPair{{.2f, .3f, .8f, 1}, {1, 1, 1, 1}};
        pos = {8 * scale, 8 * scale};
        host.Click({pos.x + 10, pos.y + 10}, body);
        Check(visible && clicks == 1, "disabled trigger explains its state without activating");
        const auto fill = ImGui::ColorConvertFloat4ToU32(options.colors->background);
        ImVec2 low = host.io.DisplaySize, high{};
        for (const auto* list : ImGui::GetDrawData()->CmdLists)
            for (const auto& vertex : list->VtxBuffer)
                if (vertex.col == fill) {
                    low = {std::min(low.x, vertex.pos.x), std::min(low.y, vertex.pos.y)};
                    high = {std::max(high.x, vertex.pos.x), std::max(high.y, vertex.pos.y)};
                }
        Check(
            low.y > pos.y + 32 * scale && high.y > low.y && low.x >= 0 &&
                high.x - low.x <= options.maxWidth * scale + 1,
            "custom tooltip flips below the trigger and wraps inside the viewport"
        );
        button.state = ButtonState::Ready;
        options.delay = 100;
        host.io.AddMousePosEvent(1, 1);
        host.Frame(body);
        Check(!visible, "leaving the trigger hides tooltip");
        host.Key(ImGuiKey_Tab, body);
        Check(visible, "keyboard focus shows tooltip without pointer delay");

        auto theme = LightTheme();
        theme.tooltip = *options.colors;
        const Content truncated = [&] {
            ThemeScope scope(theme, scale);
            ImGui::SetCursorScreenPos(pos);
            (void)Button("short", "A longer label", {.width = 40});
        };
        host.io.AddMousePosEvent(pos.x + 10, pos.y + 10);
        for (int i = 0; i < 10; ++i)
            host.Frame(truncated);
        bool themed = false;
        for (const auto* list : ImGui::GetDrawData()->CmdLists)
            for (const auto& vertex : list->VtxBuffer)
                themed |= vertex.col == fill;
        Check(themed, "truncated labels use the theme tooltip colors");
    }

    void PassiveTooltips(float scale) {
        Host host;
        host.io.DisplaySize = {480 * scale, 240 * scale};
        host.io.DeltaTime = .05f;
        bool left = false, right = false;
        const Content body = [&] {
            ThemeScope scope(DarkTheme(), scale);
            ImGui::SetCursorScreenPos({40 * scale, 80 * scale});
            ImGui::Dummy({32 * scale, 32 * scale});
            left = Tooltip("Left item", {.side = TooltipSide::Right, .delay = .1f, .shortcut = "⌘L"});
            if (left)
                Check(!Tooltip("Duplicate", {.delay = 0}), "one trigger shows only one tooltip per frame");
            ImGui::SetCursorScreenPos({360 * scale, 80 * scale});
            ImGui::Dummy({32 * scale, 32 * scale});
            right = Tooltip(
                "Right item", {.side = TooltipSide::Left,
                               .delay = .1f,
                               .maxWidth = 80,
                               .arrow = false,
                               .shortcut = "Ctrl+Shift+R"}
            );
        };
        const auto hover = [&](float x) {
            host.io.AddMousePosEvent(x * scale, 96 * scale);
            host.Frame(body);
            Check(!left && !right, "each passive item starts with its own hover delay");
            for (int i = 0; i < 4; ++i)
                host.Frame(body);
        };
        host.Frame(body);
        hover(56);
        Check(left && !right, "passive item without a widget ID can own a tooltip");
        hover(376);
        Check(right && !left, "moving directly to another passive item transfers hover");
        host.Key(ImGuiKey_Escape, body);
        Check(!left && !right, "Escape dismisses the second passive tooltip");
        hover(56);
        Check(left && !right, "dismissal does not carry to another item without a widget ID");
    }
} // namespace ImGida::Tests
