#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Checkbox.hpp>
#include <ImGida/Forms.hpp>
#include <ImGida/Icon.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Select.hpp>
#include <ImGida/Switch.hpp>
#include <ImGida/Tabs.hpp>
#include <ImGida/Toggle.hpp>

#include <cmath>
#include <limits>

namespace ImGida::Tests {
    void ThemeScopes() {
        Host host;
        auto custom = LightTheme();
        custom.text = {.1f, .7f, .4f, 1};
        // Observe the active theme through public drawing behavior.
        const auto checkIcon = [](const Theme& theme, float scale) {
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            DrawIcon(TestIcon, 16);
            Check(ImGui::GetItemRectSize().x == 16 * scale, "icon uses the current scope's scale");
            Check(
                vertices.Size > first && vertices[first].col == ImGui::GetColorU32(theme.text),
                "icon inherits the current scope's text color"
            );
        };
        host.Frame([&] {
            checkIcon(LightTheme(), 1);
            {
                ThemeScope outer(custom, 2);
                checkIcon(custom, 2);
                for (float invalid : {0.f, -1.f, std::numeric_limits<float>::infinity(),
                                      std::numeric_limits<float>::quiet_NaN()}) {
                    ThemeScope inner(DarkTheme(), invalid);
                    checkIcon(DarkTheme(), 1);
                }
                checkIcon(custom, 2);

                // A second context has no matching scope, even on the same thread.
                auto* original = ImGui::GetCurrentContext();
                ImGui::SetCurrentContext(nullptr);
                {
                    Host other;
                    ImGui::NewFrame();
                    ImGui::Begin("isolated");
                    checkIcon(DarkTheme(), 1);
                    ImGui::End();
                    ImGui::Render();
                }
                ImGui::SetCurrentContext(original);
                checkIcon(custom, 2);
            }
            checkIcon(LightTheme(), 1);
        });

        custom.controlSize = Size::Compact;
        for (const float scale : {1.f, 1.5f}) {
            host.io.DisplaySize = {480 * scale, 520 * scale};
            ImGui::GetStyle().FontSizeBase = 14;
            ImGui::GetStyle().FontScaleDpi = scale;
            host.Frame([&] {
                ThemeScope scope(custom, scale);
                const auto compact = [scale] {
                    return ImGui::GetItemRectSize().y == 28 * scale;
                };
                constexpr Option items[] = {{"one", "One"}, {"two", "Two"}};
                std::string value = "One";
                int selected = 0;
                bool enabled = true;
                (void)Input("input", value);
                Check(compact(), "input aligns with compact actions");
                (void)NumberInput("number", selected);
                Check(compact(), "number input aligns with compact actions");
                (void)SearchField("search", value);
                Check(compact(), "search with clear action keeps compact height");
                (void)PickerButton("picker", value);
                Check(compact(), "picker aligns with compact actions");
                const float width = SelectTriggerWidth(items, selected) * scale;
                (void)Select("select", items, selected, "", 0, {.fitContent = true});
                Check(
                    compact() && std::abs(ImGui::GetItemRectSize().x - width) < 1,
                    "compact select matches its measured width and button height"
                );
                (void)Tabs("tabs", items, selected);
                Check(compact(), "tabs inherit compact height");
                (void)Tabs("line", items, selected, Orientation::Horizontal, TabVariant::Line);
                Check(compact(), "underlined tabs inherit compact height");
                (void)Toggle("toggle", "", enabled, ToggleVariant::Default, {}, TestIcon);
                Check(compact() && ImGui::GetItemRectSize().x == 28 * scale, "compact icon toggle is square");
                (void)Switch("switch", "", enabled);
                Check(
                    compact() && ImGui::GetItemRectSize().x == 28 * scale, "compact switch scales its track"
                );
                (void)SwitchField("field", "Enabled", enabled, {.fullRow = true});
                Check(compact(), "single-line switch fields align with adjacent compact editors");
                (void)Checkbox("check", "Enabled", enabled);
                Check(compact(), "checkbox and label align with compact actions");
            });
        }
    }
} // namespace ImGida::Tests
