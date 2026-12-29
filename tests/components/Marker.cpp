#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Icon.hpp>
#include <ImGida/Marker.hpp>
#include <ImGida/Spinner.hpp>

#include <cmath>

namespace ImGida::Tests {
    void MarkerInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {400 * scale, 420 * scale};
        host.io.DeltaTime = .1f;
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        int views = 0, reverts = 0, frames = 0, slots = 0;
        ImVec2 link{}, action{};
        bool faded = false;
        const Content body = [&] {
            ++frames;
            ThemeScope scope(theme, scale);
            const float room = ImGui::GetContentRegionAvail().x;
            Marker("Inline");
            Check(
                ImGui::GetItemRectSize().x < room && ImGui::GetItemRectSize().y == 20 * scale &&
                    ImGui::GetItemID() == 0,
                "inline marker takes its natural width without a focus stop"
            );
            Marker("Done", MarkerVariant::Border, [&] {
                ++slots;
                DrawIcon(TestIcon);
            });
            Check(
                ImGui::GetItemRectSize().x == room && ImGui::GetItemRectSize().y == std::ceil(29 * scale),
                "border marker reserves padding and a bottom rule"
            );
            Marker("Done", {.icon = TestIcon, .orientation = Orientation::Vertical});
            Check(
                ImGui::GetItemRectSize().x == room && ImGui::GetItemRectSize().y == 44 * scale,
                "stacked marker fits icon, gap and text"
            );

            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            Marker("Reading 4 files", {.variant = MarkerVariant::Separator, .shimmer = true});
            Check(ImGui::GetItemRectSize().x == room, "marker separator fills the column");
            const auto border = ImGui::GetColorU32(theme.border);
            Check(
                vertices.Size > first + 8 && vertices[first].col == border &&
                    vertices[first + 4].col == border,
                "shimmer leaves both rules intact"
            );
            const float left = vertices[first + 1].pos.x - vertices[first].pos.x;
            const float right = vertices[first + 5].pos.x - vertices[first + 4].pos.x;
            Check(std::abs(left - right) < 1, "separator rules balance around the label");
            for (int i = first + 8; i < vertices.Size; ++i)
                faded |= (vertices[i].col & IM_COL32_A_MASK) != IM_COL32_A_MASK;

            views += MarkerButton("view", "View the pull request", {.icon = TestIcon, .underline = true});
            link = ImGui::GetItemRectMin();
            reverts += MarkerButton("revert", "Revert this change");
            action = ImGui::GetItemRectMin();
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + room - 120 * scale);
            Marker("This note wraps in a narrow column.", {.icon = SpinnerIcon});
            Check(
                ImGui::GetItemRectSize().x <= 120 * scale && ImGui::GetItemRectSize().y > 20 * scale,
                "marker wraps beside a spinner within the available width"
            );
        };
        for (int i = 0; i < 12; ++i)
            host.Frame(body);
        Check(faded, "shimmer modulates text opacity");
        host.Click({link.x + 8 * scale, link.y + 10 * scale}, body);
        Check(views == 1 && !reverts, "marker icon belongs to the link target");
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Tab, body);
        host.Key(ImGuiKey_Space, body);
        Check(views == 1 && reverts == 1, "keyboard activates the second marker independently");
        host.Click({action.x + 30 * scale, action.y + 10 * scale}, body);
        Check(
            reverts == 2 && frames == slots, "marker text activates once and custom slots run once per frame"
        );
    }
} // namespace ImGida::Tests
