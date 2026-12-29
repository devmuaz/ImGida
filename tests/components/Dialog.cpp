#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Dialog.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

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
        float scroll = 0, maxScroll = 0;
        DialogOptions options{.width = 448, .showCloseButton = false, .scrollHeight = 476};
        options.footer = [&] {
            panel = ImGui::GetWindowPos();
            size = ImGui::GetWindowSize();
            if (Button("done", "Close"))
                open = false;
            button = ImGui::GetItemRectMin();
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
                    for (int i = 0; i < 24; ++i)
                        DialogParagraph("First line\nSecond line");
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
        host.Key(ImGuiKey_Escape, body);
        Check(!open, "Escape remains available without a close button");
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
        host.Click({button.x + 10, button.y + 10}, body);
        Check(!open, "custom footer button dismisses the dialog");
    }
} // namespace ImGida::Tests
