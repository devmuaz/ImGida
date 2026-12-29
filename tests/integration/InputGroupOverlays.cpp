#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/DropdownMenu.hpp>
#include <ImGida/InputGroup.hpp>
#include <ImGida/Menu.hpp>
#include <ImGida/Popover.hpp>

#include <cmath>
#include <string>

namespace ImGida::Tests {
    void InputGroupPopover(float scale) {
        Host host;
        host.io.DisplaySize = {1000, 640};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        auto theme = LightTheme();
        theme.metrics.standard = {22, 4, 3};
        std::string domain;
        ImVec2 origin{}, info{}, end{}, panel{}, size{};
        bool open = false;
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            ImGui::SetCursorPos({60 * scale, 60 * scale});
            open = false;
            origin = ImGui::GetCursorScreenPos();
            (void)InputGroup(
                "website", domain, {.width = 384},
                {
                    .leading =
                        [&] {
                            const bool clicked = Button("info", "", {.icon = TestIcon});
                            info = ImGui::GetItemRectMin();
                            PopoverAtLastItem(
                                "details", clicked,
                                [&] {
                                    open = true;
                                    panel = ImGui::GetWindowPos();
                                    size = ImGui::GetWindowSize();
                                    PopoverHeader("Title", "First line\nSecond line");
                                },
                                {.align = PopoverAlign::Start, .alignOffset = -9, .sideOffset = 11}
                            );
                        },
                    .trailing =
                        [&] {
                            (void)Button("star", "", {.icon = TestIcon});
                            end = ImGui::GetItemRectMax();
                        },
                    .trailingWidth = 22,
                    .addonInset = 5,
                }
            );
        };
        for (int i = 0; i < 5; ++i)
            host.Frame(body);
        Check(
            std::abs(info.x - origin.x - 5 * scale) <= 1 && std::abs(end.x - origin.x - 379 * scale) <= 1,
            "inline action insets scale once"
        );
        host.Click({info.x + 11 * scale, info.y + 11 * scale}, body);
        for (int i = 0; i < 5; ++i)
            host.Frame(body);
        Check(
            open && std::abs(panel.x - info.x + 9 * scale) <= 1 &&
                std::abs(panel.y - info.y - 33 * scale) <= 1,
            "popover follows the inset action"
        );
        Check(
            size.x == 288 * scale && std::abs(size.y - 84 * scale) <= 1,
            "popover header uses a title and two lines of body text"
        );
        host.Key(ImGuiKey_Escape, body);
        host.Frame(body);
        Check(!open, "Escape dismisses the input group popover");
    }

    void InputGroupDropdown(float scale) {
        Host host;
        host.io.DisplaySize = {1000, 640};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        auto theme = LightTheme();
        theme.metrics.extraSmall = {22, 4, 3};
        std::string query;
        ImVec2 start{}, end{}, button{}, corner{}, panel{}, size{};
        bool highlighted = false, visible = false;
        int selected = 0;
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            highlighted = visible = false;
            (void)InputGroup(
                "query", query, {.width = 384},
                {
                    .trailing =
                        [&] {
                            DropdownMenu(
                                "menu",
                                [&](bool open) {
                                    highlighted = open;
                                    const bool pressed = Button(
                                        "scope", "Search In...",
                                        {
                                            .size = Size::ExtraSmall,
                                            .variant = ButtonVariant::Ghost,
                                            .width = 88,
                                        }
                                    );
                                    button = ImGui::GetItemRectMin();
                                    corner = ImGui::GetItemRectMax();
                                    return pressed;
                                },
                                [&] {
                                    visible = true;
                                    panel = ImGui::GetWindowPos();
                                    size = ImGui::GetWindowSize();
                                    selected += MenuItem("Docs");
                                    (void)MenuItem("Blog");
                                    (void)MenuItem("Changes");
                                },
                                {.width = 128, .align = PopoverAlign::End, .alignOffset = 5, .sideOffset = 9}
                            );
                        },
                    .trailingWidth = 88,
                    .addonInset = 5,
                }
            );
            start = ImGui::GetItemRectMin();
            end = ImGui::GetItemRectMax();
        };
        auto settle = [&] {
            for (int i = 0; i < 5; ++i)
                host.Frame(body);
        };
        settle();
        Check(
            std::abs(button.y - start.y - 5 * scale) <= 1 && std::abs(end.y - corner.y - 5 * scale) <= 1 &&
                std::abs(end.x - corner.x - 5 * scale) <= 1,
            "inline trigger has equal outer insets"
        );
        const ImVec2 target{button.x + 10 * scale, button.y + 10 * scale};
        host.Click(target, body);
        settle();
        Check(
            highlighted && visible && size.x == 128 * scale && size.y == 92 * scale &&
                std::abs(panel.x + size.x - end.x) <= 1 && std::abs(panel.y - end.y - 4 * scale) <= 1,
            "open dropdown aligns to the input edge with four pixels of clearance"
        );
        host.Key(ImGuiKey_Escape, body);
        settle();
        Check(!highlighted && !visible && !selected, "Escape clears the custom trigger highlight");
        host.Click(target, body);
        settle();
        host.Click({panel.x + 10 * scale, panel.y + 18 * scale}, body);
        settle();
        Check(!highlighted && !visible && selected == 1, "choosing a row closes the custom menu once");
    }
} // namespace ImGida::Tests
