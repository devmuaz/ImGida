#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Alert.hpp>
#include <ImGida/Button.hpp>
#include <ImGida/Icon.hpp>
#include <ImGida/Layout.hpp>

#include <cmath>

namespace ImGida::Tests {
    void AlertInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {480 * scale, 360 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        ImVec2 icon{}, buttonMin{}, buttonMax{}, panelMin{}, panelMax{};
        int clicks = 0, calls = 0;
        bool tinted = false;
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            Alert(
                "account", "Payment failed", "Please check your payment method and try again.",
                AlertVariant::Destructive,
                [&] {
                    ++calls;
                    if (Button("retry", "Retry", {.size = Size::ExtraSmall}))
                        ++clicks;
                    buttonMin = ImGui::GetItemRectMin();
                    buttonMax = ImGui::GetItemRectMax();
                },
                [&] {
                    const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                    const int first = vertices.Size;
                    DrawIcon(TestIcon);
                    icon = ImGui::GetItemRectMin();
                    for (int i = first; i < vertices.Size; ++i)
                        tinted |= vertices[i].col == ImGui::GetColorU32(theme.destructive);
                }
            );
            panelMin = ImGui::GetItemRectMin();
            panelMax = ImGui::GetItemRectMax();
        };
        for (int i = 0; i < 6; ++i)
            host.Frame(body);
        Check(tinted, "destructive alert tints its leading icon");
        Check(
            std::abs(icon.x - panelMin.x - 11 * scale) <= 1 &&
                std::abs(icon.y - panelMin.y - 11 * scale) <= 1,
            "alert icon aligns with the first line"
        );
        Check(
            std::abs(panelMax.x - buttonMax.x - 11 * scale) <= 1 &&
                std::abs(buttonMin.y - panelMin.y - 9 * scale) <= 1,
            "alert action sits at the top right"
        );
        calls = 0;
        host.Click({(buttonMin.x + buttonMax.x) / 2, (buttonMin.y + buttonMax.y) / 2}, body);
        Check(calls == 3 && clicks == 1, "alert submits the action once per frame and clicks once");
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Space, body);
        Check(clicks == 2, "alert action accepts keyboard activation");

        auto compact = theme;
        compact.controlSize = Size::Compact;
        bool expanded = false;
        int submissions = 0;
        const Content banner = [&] {
            ThemeScope scope(compact, scale);
            Alert("sdk", "Check SDK", "", AlertVariant::Destructive, [&] {
                ++submissions;
                Row([&] {
                    if (expanded)
                        (void)Button("check", "Run Health Check");
                    (void)Button("dismiss", "", {.icon = TestIcon});
                    buttonMin = ImGui::GetItemRectMin();
                    buttonMax = ImGui::GetItemRectMax();
                });
            });
            panelMax = ImGui::GetItemRectMax();
        };
        for (int i = 0; i < 6; ++i) {
            expanded = i >= 2;
            host.Frame(banner);
        }
        Check(submissions == 6, "resizing a banner does not resubmit its actions");
        Check(
            std::abs(buttonMax.x - buttonMin.x - 28 * scale) <= 1 &&
                std::abs(panelMax.x - buttonMax.x - 11 * scale) <= 1,
            "a growing action row leaves the compact dismiss button fully visible"
        );

        host.Frame(body);
        const float height = panelMax.y - panelMin.y;
        host.io.DisplaySize.x = 204 * scale;
        for (int i = 0; i < 6; ++i)
            host.Frame(body);
        Check(
            panelMax.y - panelMin.y > height && buttonMin.y > icon.y + 40 * scale &&
                std::abs(buttonMin.x - icon.x) <= 1 && buttonMax.y < panelMax.y,
            "narrow alerts grow and move the action below the message"
        );
    }
} // namespace ImGida::Tests
