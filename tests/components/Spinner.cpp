#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/InputGroup.hpp>
#include <ImGida/Spinner.hpp>

#include <cmath>
#include <string>

namespace ImGida::Tests {
    void SpinnerExamples(float scale) {
        Host host;
        host.io.DeltaTime = .25f;
        ImVec2 point{}, send{};
        float spinnerY = 0, editorY = 0;
        int actions = 0;
        std::string message;
        const Content body = [&] {
            ThemeScope scope(DarkTheme(), scale);
            Spinner();
            Check(
                ImGui::GetItemRectSize().x == 16 * scale && ImGui::GetItemID() == 0,
                "default spinner is a scaled non-interactive square"
            );
            const auto cursor = ImGui::GetCursorScreenPos();
            Spinner(0);
            Spinner(16, nullptr);
            Check(ImGui::GetCursorScreenPos().y == cursor.y, "absent spinners take no space");

            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            const ImVec2 before = vertices.back().pos;
            Spinner(24, [](ImDrawList& draw, ImVec2 c, float d, ImU32 color) {
                draw.AddRectFilled({c.x + d / 4, c.y}, {c.x + d / 3, c.y + 2}, color);
            });
            Check(
                ImGui::GetItemRectSize().y == 24 * scale && vertices.Size > first,
                "custom spinner occupies the requested diameter"
            );
            Check(
                vertices[first - 1].pos.x == before.x && vertices[first - 1].pos.y == before.y,
                "spinner leaves previous geometry untouched"
            );
            const auto p = vertices[first].pos;
            point = {p.x - cursor.x - 12 * scale, p.y - cursor.y - 12 * scale};

            (void)InputGroup(
                "status", message, {.disabled = true},
                {
                    .trailing =
                        [&] {
                            Spinner();
                            spinnerY = ImGui::GetItemRectMin().y + ImGui::GetItemRectSize().y / 2;
                        },
                    .below =
                        [&] {
                            actions += Button("send", "Send");
                            send = ImGui::GetItemRectMin();
                            send.x += 5;
                            send.y += 5;
                        },
                    .trailingWidth = 16,
                }
            );
            editorY = ImGui::GetItemRectMin().y + 24 * scale;
        };
        host.Frame(body);
        const auto previous = point;
        host.Frame(body);
        Check(
            std::abs(point.x + previous.y) < .01f && std::abs(point.y - previous.x) < .01f,
            "custom spinner turns clockwise once per second"
        );
        host.Click(send, body);
        Check(std::abs(spinnerY - editorY) < 1.1f, "trailing spinner is centered on the editor row");
        Check(actions == 0, "pending input group blocks submission");
    }
} // namespace ImGida::Tests
