#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/DropdownMenu.hpp>
#include <ImGida/Icon.hpp>
#include <ImGida/Menu.hpp>

#include <cmath>

namespace ImGida::Tests {
    void Menus() {
        Host host;
        int invoked = 0;
        ImVec2 target{};
        const Content body = [&] {
            DropdownMenu("menu", "Actions", [&] {
                (void)MenuItem("Locked", nullptr, false);
                if (MenuItem("Run"))
                    ++invoked;
                auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
                target = {(a.x + b.x) / 2, (a.y + b.y) / 2};
            });
        };
        host.Frame(body);
        host.Frame(body);
        host.Click({22, 20}, body);
        host.Frame(body);
        host.Frame(body);
        Check(target.y > 30, "dropdown displays action rows");
        host.Click(target, body);
        Check(invoked == 1, "dropdown action activates exactly once");
    }

    void DropdownInteractions(float scale) {
        Host host;
        bool open = false, child = false, longLabel = false;
        int invoked = 0;
        ImVec2 trigger{}, root{}, size{}, row{}, submenu{}, subSize{}, more{};
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            open = child = false;
            trigger = ImGui::GetCursorScreenPos();
            DropdownMenu("actions", "Open", [&] {
                open = true;
                root = ImGui::GetWindowPos();
                size = ImGui::GetWindowSize();
                MenuLabel("My Account");
                (void)MenuItem("Profile");
                MenuSeparator();
                row = ImGui::GetCursorScreenPos();
                Submenu("Invite users", [&] {
                    child = true;
                    submenu = ImGui::GetWindowPos();
                    subSize = ImGui::GetWindowSize();
                    (void)MenuItem(longLabel ? "Email an invitation to the team" : "Email");
                    (void)MenuItem("Message");
                    MenuSeparator();
                    more = ImGui::GetCursorScreenPos();
                    if (MenuItem("More..."))
                        ++invoked;
                });
            });
        };
        auto settle = [&] {
            for (int i = 0; i < 10; ++i)
                host.Frame(body);
        };
        settle();
        host.Click({trigger.x + 12 * scale, trigger.y + 16 * scale}, body);
        settle();
        Check(
            open && root.x == trigger.x && root.y == trigger.y + 36 * scale,
            "dropdown starts four pixels below the left edge of its trigger"
        );
        Check(size.x == 160 * scale && size.y == std::floor(97 * scale), "dropdown padding and row spacing");
        host.io.AddMousePosEvent(row.x + 15 * scale, row.y + 14 * scale);
        settle();
        Check(
            child && subSize.x == 96 * scale && subSize.y == std::floor(101 * scale),
            "dropdown submenu fits three actions and a separator"
        );
        Check(
            submenu.x == root.x + 156 * scale && std::abs(submenu.y - (row.y - 3 * scale)) < 1,
            "dropdown submenu overlaps by four and starts three pixels above its row"
        );
        longLabel = true;
        settle();
        Check(
            child && subSize.x >= ImGui::CalcTextSize("Email an invitation to the team").x + 20 * scale,
            "dropdown submenu grows for longer labels"
        );
        host.Click({more.x + 12 * scale, more.y + 14 * scale}, body);
        settle();
        Check(invoked == 1 && !open && !child, "nested dropdown action closes both panels");
    }

    void DropdownChoices(float scale) {
        Host host;
        host.io.DisplaySize = {720 * scale, 520 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        static ImVec2 iconPos;
        static constexpr Icon probe = [](ImDrawList&, ImVec2 center, float, ImU32) {
            iconPos = center;
        };
        bool open = false, enabled = true, disabled = false, child = false, grandchild = false;
        int selected = 0, invoked = 0;
        ImVec2 origin{}, size{}, choice{}, toggle{}, inactive{}, settings{}, notifications{}, action{};
        const auto row = [scale] {
            const auto pos = ImGui::GetCursorScreenPos();
            return ImVec2{pos.x + 32 * scale, pos.y + 14 * scale};
        };
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            open = child = grandchild = false;
            DropdownMenu(
                "workspace", "Open",
                [&] {
                    open = true;
                    origin = ImGui::GetWindowPos();
                    size = ImGui::GetWindowSize();
                    MenuLabel("Appearance");
                    (void)MenuRadioItem("Light", selected, 0);
                    choice = row();
                    (void)MenuRadioItem("Dark", selected, 1, true, {.icon = probe});
                    toggle = row();
                    (void)MenuItem("Show Sidebar", nullptr, true, &enabled, {.icon = TestIcon});
                    inactive = row();
                    (void)MenuItem("Activity Bar", nullptr, false, &disabled);
                    settings = row();
                    Submenu("Settings", [&] {
                        child = true;
                        notifications = row();
                        Submenu(
                            "Notifications",
                            [&] {
                                grandchild = true;
                                action = row();
                                if (MenuItem("Email"))
                                    ++invoked;
                            },
                            true, TestIcon
                        );
                    });
                },
                176
            );
        };
        const auto settle = [&] {
            for (int i = 0; i < 12; ++i)
                host.Frame(body);
        };
        settle();
        host.Click({20 * scale, 20 * scale}, body);
        settle();
        Check(
            open && size.x == 176 * scale && iconPos.x == origin.x + 18 * scale && iconPos.y == choice.y,
            "dropdown width and leading radio icon follow the layout scale"
        );
        host.Click(choice, body);
        settle();
        Check(open && selected == 1 && size.x == 176 * scale, "radio choices update in place");
        host.Click(toggle, body);
        Check(open && !enabled, "dropdown checkbox toggles in place");
        host.Click(inactive, body);
        Check(open && !disabled, "disabled checkbox ignores clicks");
        host.io.AddMousePosEvent(settings.x, settings.y);
        settle();
        Check(child, "hover opens settings");
        host.io.AddMousePosEvent(notifications.x, notifications.y);
        settle();
        Check(child && grandchild, "a second submenu opens from an icon row");
        host.Click(action, body);
        settle();
        Check(!open && !child && !grandchild && invoked == 1, "nested action closes all three panels once");
    }

    void DropdownPlacement(float scale) {
        Host host;
        host.io.DisplaySize = {480 * scale, 440 * scale};
        ImGui::GetStyle().FontScaleDpi = scale;
        bool open = false;
        ImVec2 panel{}, size{};
        float scroll = 0, maxScroll = 0;
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            ImGui::SetCursorScreenPos({380 * scale, 246 * scale});
            open = false;
            DropdownMenu(
                "files", "Open",
                [&] {
                    open = true;
                    panel = ImGui::GetWindowPos();
                    size = ImGui::GetWindowSize();
                    scroll = ImGui::GetScrollY();
                    maxScroll = ImGui::GetScrollMaxY();
                    for (int i = 0; i < 20; ++i) {
                        ImGui::PushID(i);
                        (void)MenuItem("A longer action label");
                        ImGui::PopID();
                    }
                },
                128
            );
        };
        const auto settle = [&] {
            for (int i = 0; i < 10; ++i)
                host.Frame(body);
        };
        settle();
        host.Click({396 * scale, 262 * scale}, body);
        settle();
        Check(
            open && panel.y >= 4 * scale && panel.y + size.y == 242 * scale && maxScroll > 0,
            "a tall menu uses the larger space above its trigger and scrolls"
        );
        Check(panel.x + size.x <= host.io.DisplaySize.x - 4 * scale, "expanded dropdown respects right edge");
        host.io.AddMousePosEvent(panel.x + 20, panel.y + 40);
        host.Frame(body);
        host.io.AddMouseWheelEvent(0, -3);
        settle();
        Check(scroll > 0 && panel.y + size.y == 242 * scale, "scrolling preserves dropdown placement");
        host.Key(ImGuiKey_Escape, body);
        settle();
        Check(!open, "Escape dismisses a scrolling dropdown");
    }
} // namespace ImGida::Tests
