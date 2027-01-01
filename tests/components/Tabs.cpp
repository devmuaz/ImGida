#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Tabs.hpp>

namespace ImGida::Tests {
    void TabsInteractions(const Theme& theme, float scale) {
        Host host;
        host.io.DisplaySize = {500 * scale, 400 * scale};
        ImGui::GetStyle().FontScaleDpi = scale;
        constexpr Option tabs[] = {
            {"a", "Account"},
            {"b", "Disabled", true},
            {"c", "Notifications"},
        };
        int selected = 2, changes = 0;
        ImVec2 origin{}, extent{};
        Orientation orientation = Orientation::Horizontal;
        TabVariant variant = TabVariant::Default;
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            origin = ImGui::GetCursorScreenPos();
            changes += Tabs("preferences", tabs, selected, orientation, variant);
            extent = ImGui::GetItemRectSize();
        };
        host.Frame(body);
        Check(extent.y == 32 * scale, "horizontal tabs reserve the full track height");
        host.Click({origin.x + 12 * scale, origin.y + 16 * scale}, body);
        Check(selected == 0 && changes == 1, "click selects a tab");
        host.Key(ImGuiKey_RightArrow, body);
        host.Frame(body);
        Check(selected == 2 && changes == 2, "Right skips the disabled tab");
        host.Key(ImGuiKey_Home, body);
        host.Frame(body);
        Check(selected == 0 && changes == 3, "Home selects the first enabled tab");
        host.Key(ImGuiKey_End, body);
        host.Frame(body);
        Check(selected == 2 && changes == 4, "End selects the last enabled tab");

        orientation = Orientation::Vertical;
        host.Frame(body);
        Check(extent.y == 84 * scale, "vertical tabs share a three-pixel inset without inter-row gaps");
        const float right = origin.x + extent.x - 6 * scale;
        host.Click({right, origin.y + 42 * scale}, body);
        Check(selected == 2 && changes == 4, "disabled tab ignores clicks");
        host.Click({right, origin.y + 16 * scale}, body);
        Check(selected == 0 && changes == 5, "shorter vertical tab fills the widest row");
        host.Key(ImGuiKey_DownArrow, body);
        host.Frame(body);
        Check(selected == 2 && changes == 6, "Down skips disabled vertical tabs");
        variant = TabVariant::Line;
        host.Key(ImGuiKey_UpArrow, body);
        host.Frame(body);
        Check(selected == 0 && changes == 7, "Up skips disabled tabs in vertical line mode");
        host.Key(ImGuiKey_UpArrow, body);
        host.Frame(body);
        Check(selected == 2 && changes == 8, "Up wraps from the first to the last enabled tab");

        orientation = Orientation::Horizontal;
        Option counted[] = {{"a", "Overview"}, {"b", "Options"}};
        int active = 0;
        const Content strip = [&] {
            ThemeScope scope(theme, scale);
            origin = ImGui::GetCursorScreenPos();
            (void)Tabs(
                "counted", counted, active,
                {.variant = TabVariant::Line, .style = {.height = 58, .padding = Padding{}, .gap = 19}}
            );
            extent = ImGui::GetItemRectSize();
        };
        host.Frame(strip);
        const float unbadged = extent.x;
        counted[1].badge = "13";
        host.Frame(strip);
        Check(
            extent.x >= unbadged + 20 * scale && extent.y == 58 * scale,
            "a tab count adds its own width inside the styled line tab"
        );
        host.Click({origin.x + extent.x - 7 * scale, origin.y + 29 * scale}, strip);
        Check(active == 1, "clicking a tab count activates its parent tab");

        host.io.DisplaySize.x = 145 * scale;
        for (const auto style : {TabVariant::Default, TabVariant::Line}) {
            variant = style;
            host.Frame(body);
            Check(
                extent.x <= host.io.DisplaySize.x && extent.y == 32 * scale,
                "narrow tab lists fit the available width"
            );
            host.Click({origin.x + 12 * scale, origin.y + 16 * scale}, body);
            Check(selected == 0, "first compressed tab remains reachable");
            host.Click({origin.x + extent.x - 12 * scale, origin.y + 16 * scale}, body);
            Check(selected == 2, "last compressed tab remains reachable");
        }
        host.Frame([&] {
            ThemeScope scope(theme, scale);
            int index = -1;
            Check(!Tabs("empty", {}, index) && index == -1, "empty list preserves no selection");
        });
    }
} // namespace ImGida::Tests
