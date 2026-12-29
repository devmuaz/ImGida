#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Icon.hpp>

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
    }
} // namespace ImGida::Tests
