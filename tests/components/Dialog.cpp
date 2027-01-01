#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Dialog.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Select.hpp>

#include <cmath>
#include <string>

namespace ImGida::Tests {
    void DialogLayout(float scale) {
        Host host;
        host.io.DisplaySize = {900, 700};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        bool open = true, active = false;
        ImVec2 pos{}, size{}, first{}, second{}, save{};
        std::string name, username;
        const Content body = [&] {
            ThemeScope scope(LightTheme(), scale);
            Dialog("profile", "Edit profile", "First line\nSecond line", open, [&] {
                pos = ImGui::GetWindowPos();
                size = ImGui::GetWindowSize();
                FieldSet("fields", "", [&] {
                    Field("name", "Name", [&] {
                        (void)Input("text", name);
                        active = ImGui::IsItemActive();
                        first = ImGui::GetItemRectMin();
                    });
                    Field("username", "Username", [&] {
                        (void)Input("text", username);
                        second = ImGui::GetItemRectMin();
                    });
                });
                DialogFooter([&] {
                    (void)Button("cancel", "Cancel", {.variant = ButtonVariant::Outline});
                    ImGui::SameLine();
                    (void)Button("save", "Save changes");
                    save = ImGui::GetItemRectMax();
                });
            });
        };
        for (int i = 0; i < 6; ++i)
            host.Frame(body);
        auto matches = [scale](float actual, float logical) {
            return std::abs(actual - logical * scale) < 1;
        };
        Check(matches(size.x, 384) && matches(size.y, 305), "dialog includes the footer divider");
        Check(
            active && matches(first.x - pos.x, 16) && matches(first.y - pos.y, 118),
            "dialog aligns and focuses its first field"
        );
        Check(second.x == first.x && matches(second.y - first.y, 74), "dialog field spacing");
        Check(
            matches(pos.x + size.x - save.x, 16) && matches(pos.y + size.y - save.y, 16),
            "footer actions align with the right and bottom insets"
        );
        host.Click({pos.x + size.x - 22 * scale, pos.y + 22 * scale}, body);
        Check(!open, "dialog close target dismisses the modal");
    }

    void DialogCloseControls() {
        Host host;
        bool open = true;
        int footerClicks = 0;
        bool footerActive = false;
        ImVec2 corner{}, footer{};
        const Content body = [&] {
            Dialog("details", "Customer", "ken99@example.com", open, [&] {
                const auto pos = ImGui::GetWindowPos();
                corner = {pos.x + ImGui::GetWindowWidth() - 22, pos.y + 22};
                DialogFooter([&] {
                    if (Button("close", "Close")) {
                        ++footerClicks;
                        open = false;
                    }
                    footerActive |= ImGui::IsItemActive();
                    const auto min = ImGui::GetItemRectMin();
                    footer = {min.x + 12, min.y + 12};
                });
            });
        };
        for (int i = 0; i < 6; ++i)
            host.Frame(body);
        host.Click(corner, body);
        Check(!open && !footerActive && footerClicks == 0, "dialog corner close has an independent ID");
        open = true;
        for (int i = 0; i < 6; ++i)
            host.Frame(body);
        host.Click(footer, body);
        Check(!open && footerClicks == 1, "dialog footer close activates exactly once");
    }

    void DialogOptionsInteractions(const Theme& theme, float scale) {
        Host host;
        host.io.DisplaySize = {640 * scale, 440 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        bool open = true;
        ImVec2 panel{}, size{}, area{}, region{}, button{};
        float scroll = 0, maxScroll = 0, maxScrollX = 0;
        ImVec2 content{};
        std::string caption = "Close";
        float buttonWidth = 0, naturalWidth = 0;
        DialogOptions options{.width = 448, .showCloseButton = false, .scrollHeight = 476};
        options.footer = [&] {
            panel = ImGui::GetWindowPos();
            size = ImGui::GetWindowSize();
            Check(ImGui::GetScrollMaxX() == 0, "footer measurement does not add horizontal scrolling");
            naturalWidth = ButtonWidth(caption);
            if (Button("done", caption))
                open = false;
            button = ImGui::GetItemRectMin();
            buttonWidth = ImGui::GetItemRectSize().x;
        };
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            Dialog(
                "details", "Details", "Description", open,
                [&] {
                    Check(
                        ImGui::GetStyleColorVec4(ImGuiCol_ModalWindowDimBg).w ==
                            (theme.canvas.x < .5f ? .55f : .10f),
                        "dialog uses the alert backdrop"
                    );
                    area = ImGui::GetWindowPos();
                    region = ImGui::GetWindowSize();
                    scroll = ImGui::GetScrollY();
                    maxScroll = ImGui::GetScrollMaxY();
                    maxScrollX = ImGui::GetScrollMaxX();
                    if (content.y > 0) {
                        ImGui::Dummy({content.x * scale, content.y * scale});
                    } else {
                        for (int i = 0; i < 24; ++i)
                            DialogParagraph("First line\nSecond line");
                    }
                },
                options
            );
        };
        const auto settle = [&] {
            for (int i = 0; i < 8; ++i)
                host.Frame(body);
        };
        settle();
        const auto matches = [scale](float value, float expected) {
            return std::abs(value - expected * scale) <= 1;
        };
        Check(
            matches(size.x, 448) && matches(size.y, 408) && matches(area.y - panel.y, 76) &&
                matches(button.y - panel.y, 360) && matches(button.y - area.y - region.y, 33),
            "short dialog reserves room for its header, footer and viewport margins"
        );
        Check(scroll == 0 && maxScroll > 0, "long content starts at the top");
        const auto fits = [&] {
            return matches(buttonWidth, naturalWidth) &&
                   matches(panel.x + size.x - button.x - buttonWidth, 16);
        };
        const float shortWidth = buttonWidth;
        caption = "Schließen";
        settle();
        Check(buttonWidth > shortWidth && fits(), "translated footer grows beyond its previous width");
        caption = "Close";
        settle();
        Check(buttonWidth == shortWidth && fits(), "shorter footer stays right aligned");
        const auto initialButton = button;
        const auto initialArea = area;
        host.io.AddMousePosEvent(area.x + 20, area.y + 20);
        host.Frame(body);
        host.io.AddMouseWheelEvent(0, -3);
        settle();
        Check(
            scroll > 0 && initialButton.y == button.y && initialArea.y == area.y && open,
            "wheel scrolls only the dialog body"
        );
        host.Click({panel.x + size.x - 22 * scale, panel.y + 22 * scale}, body);
        Check(open, "hidden close button has no hit target");
        options.dismissOnEscape = false;
        host.Key(ImGuiKey_Escape, body);
        Check(open, "Escape can be blocked during an operation");
        options.dismissOnEscape = true;
        host.Key(ImGuiKey_Escape, body);
        Check(!open, "Escape remains available without a close button");
        caption = "Schließen";
        open = true;
        settle();
        Check(buttonWidth > shortWidth && fits(), "a reopened dialog measures its new footer label");
        host.Key(ImGuiKey_Escape, body);
        options.footerAlign = DialogFooterAlign::Start;
        host.io.DisplaySize = {640 * scale, 800 * scale};
        open = true;
        settle();
        Check(
            scroll == 0 && matches(region.y, 476) && matches(button.x - panel.x, 16),
            "reopening resets scroll, respects body height and left-aligns custom actions"
        );
        host.Key(ImGuiKey_PageDown, body);
        settle();
        Check(scroll > 0, "keyboard users can scroll a text-only dialog body");
        options.showBodyScrollbar = true;
        options.resetScroll = true;
        host.Frame(body);
        options.resetScroll = false;
        settle();
        Check(scroll == 0 && maxScroll > 0, "the body can reveal the top after an error");

        content = {100, 64};
        options.maxBodyHeight = 180;
        settle();
        Check(matches(region.y, 476), "explicit scroll height takes priority over the body cap");
        options.scrollHeight = 0;
        settle();
        Check(matches(region.y, 64) && maxScroll == 0, "a capped body fits short content");
        const float shortHeight = size.y;
        content.y = 540;
        settle();
        Check(
            matches(region.y, 180) && matches(size.y - shortHeight, 116) && maxScroll > 0,
            "a capped body grows only up to its limit"
        );
        const auto pinned = button;
        options.horizontalBodyScroll = true;
        content.x = 800;
        settle();
        Check(maxScrollX > 0 && maxScroll > 0, "wide body content can scroll on both axes");
        for (int i = 0; i < 12; ++i) {
            host.Frame(body);
            Check(
                matches(region.y, 180) && button.x == pinned.x && button.y == pinned.y,
                "overflow keeps the body and pinned footer stable"
            );
        }
        host.io.DisplaySize = {640 * scale, 300 * scale};
        settle();
        Check(
            matches(size.y, 268) && matches(button.y - area.y - region.y, 33),
            "the viewport constrains the body before the footer"
        );
        content.y = 64;
        settle();
        Check(maxScrollX > 0 && maxScroll == 0, "wide short content reserves only a horizontal scrollbar");
        content.x = 100;
        settle();
        Check(
            size.y == shortHeight && maxScroll == 0 && maxScrollX == 0,
            "a capped body shrinks and releases both scrollbars"
        );
        host.Click({button.x + 10, button.y + 10}, body);
        Check(!open, "custom footer button dismisses the dialog");

        host.io.DisplaySize = {640 * scale, 480 * scale};
        options = {.width = 400,
                   .height = 320,
                   .movable = true,
                   .dismissOnBackdrop = false,
                   .bodyPadding = {0, 0},
                   .showHeaderSeparator = true};
        open = true;
        int selection = 0;
        bool selecting = false;
        const Content settings = [&] {
            ThemeScope scope(theme, scale);
            Dialog(
                "settings", "Settings", "", open,
                [&] {
                    area = ImGui::GetWindowPos();
                    region = ImGui::GetWindowSize();
                    constexpr Option choices[] = {{"one", "One"}, {"two", "Two"}};
                    (void)Select("choice", choices, selection);
                    selecting = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId);
                },
                options
            );
        };
        const auto present = [&] {
            for (int i = 0; i < 4; ++i)
                host.Frame(settings);
        };
        present();
        Check(
            matches(area.x, 120) && matches(area.y, 133) && matches(region.x, 400) && matches(region.y, 267),
            "edge-to-edge body fills the centered dialog below its header divider"
        );
        host.Click({4, 4}, settings);
        Check(open, "backdrop dismissal can be disabled independently");
        host.Click({area.x + 15, area.y + 15}, settings);
        Check(selecting, "select opens in a movable dialog");
        host.Key(ImGuiKey_Escape, settings);
        Check(!selecting && open, "Escape dismisses only the select");
        options.dismissOnBackdrop = true;
        host.Click({area.x + 15, area.y + 15}, settings);
        Check(selecting, "select reopens");
        host.Click({4, 4}, settings);
        Check(!selecting && open, "a backdrop click dismisses only the select");
        options.dismissOnBackdrop = false;
        const auto start = area;
        const auto drag = [&](ImVec2 from, ImVec2 by) {
            host.io.AddMousePosEvent(from.x, from.y);
            host.Frame(settings);
            host.io.AddMouseButtonEvent(0, true);
            host.Frame(settings);
            host.io.AddMousePosEvent(from.x + by.x, from.y + by.y);
            host.Frame(settings);
            host.io.AddMouseButtonEvent(0, false);
            present();
        };
        drag({area.x + 60 * scale, area.y + 120 * scale}, {30 * scale, 20 * scale});
        Check(area.x == start.x && area.y == start.y, "dragging in the body preserves the position");
        drag({area.x + 60 * scale, area.y - 24 * scale}, {30 * scale, 20 * scale});
        Check(
            matches(area.x - start.x, 30) && matches(area.y - start.y, 20),
            "dragging the heading moves the dialog"
        );
        host.io.DisplaySize = {370 * scale, 290 * scale};
        present();
        Check(
            matches(area.x + region.x, 370) && matches(area.y + region.y, 290),
            "resizing the viewport keeps the moved dialog visible"
        );
        host.Key(ImGuiKey_Escape, settings);
        Check(!open, "Escape still works without backdrop dismissal");
        host.io.DisplaySize = {640 * scale, 480 * scale};
        open = true;
        present();
        Check(area.x == start.x && area.y == start.y, "reopening centers the dialog");
        host.Click({area.x + region.x - 26 * scale, area.y - 27 * scale}, settings);
        Check(!open, "header drag leaves the close target clickable");
    }
} // namespace ImGida::Tests
