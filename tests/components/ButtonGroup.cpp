#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/ButtonGroup.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Menu.hpp>
#include <ImGida/Popover.hpp>
#include <ImGida/Select.hpp>

#include <cmath>
#include <string>

namespace ImGida::Tests {
    void ButtonGroupLayout(float scale) {
        Host host;
        constexpr Option icons[] = {
            {.id = "first", .label = "", .icon = TestIcon},
            {.id = "last", .label = "", .disabled = true, .icon = TestIcon},
        };
        ImVec2 origin{};
        int invoked = 0;
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            origin = ImGui::GetCursorScreenPos();
            const int index = ButtonGroup(
                "vertical", icons,
                {
                    .size = Size::Compact,
                    .variant = ButtonVariant::Secondary,
                    .orientation = Orientation::Vertical,
                    .separator = true,
                }
            );
            if (index >= 0) {
                Check(index == 0, "disabled group segment is inert");
                ++invoked;
            }
            auto size = ImGui::GetItemRectSize();
            Check(size.x == 28 * scale && size.y == 56 * scale, "compact vertical icons touch");
            Check(
                ImGui::GetCursorScreenPos().y == origin.y + size.y + ImGui::GetStyle().ItemSpacing.y,
                "joined group restores the host's row gap"
            );
            (void)ButtonGroup("large", icons, {.size = Size::Large});
            size = ImGui::GetItemRectSize();
            Check(size.x == 72 * scale && size.y == 36 * scale, "large horizontal icons touch");
        };
        host.Frame(body);
        host.Click({origin.x + 12 * scale, origin.y + 12 * scale}, body);
        Check(invoked == 1, "first action responds to click");
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Space, body);
        host.Click({origin.x + 12 * scale, origin.y + 44 * scale}, body);
        Check(invoked == 2, "only enabled actions accept clicks and keyboard activation");
    }

    void MixedButtonGroup(float scale) {
        Host host;
        constexpr Option units[] = {
            {.id = "a", .label = "A", .description = "Alpha"},
            {.id = "b", .label = "B", .description = "Beta"},
        };
        int selected = 0, submitted = 0;
        std::string value;
        ImVec2 origin{}, end{}, anchor{}, panel{}, size{};
        bool open = false;
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            origin = ImGui::GetCursorScreenPos();
            ButtonGroup(
                "value",
                {
                    [&] {
                        (void)Select(
                            "unit", units, selected, "", 50, {.alignSelected = false, .popupWidth = 144}
                        );
                    },
                    [&] {
                        (void)Input("amount", value, {.width = 120});
                        Check(ImGui::GetItemRectMin().x == origin.x + 50 * scale, "input touches select");
                    },
                    [&] {
                        if (Button("send", "", {.variant = ButtonVariant::Outline, .icon = TestIcon}))
                            ++submitted;
                    },
                }
            );
            end = ImGui::GetItemRectMax();
            Check(
                end.x == origin.x + 202 * scale && end.y == origin.y + 32 * scale,
                "joined controls scale once and share a baseline"
            );
            open = false;
            ImGui::SetCursorPosX(200 * scale);
            ButtonGroup(
                "options", {
                               [] { (void)Button("run", "Run", {.variant = ButtonVariant::Outline}); },
                               [&] {
                                   Popover(
                                       "more", "",
                                       [&] {
                                           open = true;
                                           panel = ImGui::GetWindowPos();
                                           size = ImGui::GetWindowSize();
                                           (void)Input("details", value);
                                       },
                                       160, TestIcon
                                   );
                               },
                           }
            );
            anchor = ImGui::GetItemRectMax();
        };
        auto settle = [&] {
            for (int i = 0; i < 8; ++i)
                host.Frame(body);
        };
        settle();
        host.Click({origin.x + 12 * scale, origin.y + 12 * scale}, body);
        settle();
        host.Click({origin.x + 92 * scale, end.y + 50 * scale}, body);
        Check(selected == 1 && submitted == 0, "wide option list accepts clicks beyond the select trigger");
        host.Click({origin.x + 72 * scale, origin.y + 12 * scale}, body);
        host.io.AddInputCharactersUTF8("42");
        settle();
        host.Click({end.x - 12 * scale, end.y - 12 * scale}, body);
        Check(value == "42" && submitted == 1, "joined input and action are independent");
        host.Click({anchor.x - 12 * scale, anchor.y - 12 * scale}, body);
        settle();
        Check(
            open && std::abs(panel.x + size.x - anchor.x) < 1 && panel.y == anchor.y + 4 * scale,
            "popover aligns to the final button"
        );
        host.Key(ImGuiKey_Escape, body);
        settle();
        Check(!open, "Escape closes a grouped popover");
    }

    void ButtonGroupInteractions(float scale) {
        Host host;
        constexpr Option actions[] = {{"snooze", "Snooze"}};
        ImVec2 a{}, b{}, panel{}, size{}, row{}, work{};
        bool open = false, child = false;
        int invoked = 0, selected = 0;
        const Content body = [&] {
            ThemeScope theme(LightTheme(), scale);
            ImGui::SetCursorPosX(180 * scale);
            open = child = false;
            const int index = ButtonGroup("group", actions, [&] {
                open = true;
                panel = ImGui::GetWindowPos();
                size = ImGui::GetWindowSize();
                (void)MenuItem("Archive");
                row = ImGui::GetCursorScreenPos();
                Submenu(
                    "Label As...",
                    [&] {
                        child = true;
                        (void)MenuRadioItem("Personal", selected, 0);
                        work = ImGui::GetCursorScreenPos();
                        (void)MenuRadioItem("Work", selected, 1);
                    },
                    true, TestIcon
                );
            });
            if (index == 0)
                ++invoked;
            a = ImGui::GetItemRectMin();
            b = ImGui::GetItemRectMax();
        };
        auto settle = [&] {
            for (int i = 0; i < 12; ++i)
                host.Frame(body);
        };
        settle();
        host.Click({a.x + 8 * scale, a.y + 16 * scale}, body);
        Check(invoked == 1 && !open, "group action is independent of overflow");
        host.Click({b.x - 16 * scale, a.y + 16 * scale}, body);
        settle();
        Check(
            open && invoked == 1 && std::abs(panel.x + size.x - b.x) < 1 && panel.y == b.y + 4 * scale,
            "overflow menu anchors at the group's right edge"
        );
        host.io.AddMousePosEvent(row.x + 16 * scale, row.y + 14 * scale);
        settle();
        Check(child, "icon submenu opens on hover");
        host.Click({work.x + 16 * scale, work.y + 14 * scale}, body);
        Check(
            selected == 1 && child && invoked == 1, "nested selection stays open and changes only its label"
        );
        host.Key(ImGuiKey_Escape, body);
        host.Key(ImGuiKey_Escape, body);
        Check(!open && !child, "Escape closes nested group menus");
    }

    void ButtonGroupActions(float scale) {
        Host host;
        constexpr Option actions[] = {{"save", "Save"}, {"busy", "Busy", true}, {"send", "Send"}};
        int last = -1, count = 0;
        ImVec2 origin{};
        const Content body = [&] {
            ThemeScope theme(DarkTheme(), scale);
            const int action = ButtonGroup("actions", actions, Orientation::Vertical, ButtonVariant::Outline);
            origin = ImGui::GetItemRectMin();
            Check(ImGui::GetItemRectSize().y == 96 * scale, "three vertical actions use standard heights");
            if (action >= 0) {
                last = action;
                ++count;
            }
        };
        host.Frame(body);
        host.Click({origin.x + 12 * scale, origin.y + 48 * scale}, body);
        Check(count == 0, "disabled group action ignores clicks");
        host.Click({origin.x + 12 * scale, origin.y + 80 * scale}, body);
        Check(count == 1 && last == 2, "disabled actions retain their indices in a vertical group");
    }
} // namespace ImGida::Tests
