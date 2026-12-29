#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Icon.hpp>
#include <ImGida/Spinner.hpp>

#include <type_traits>

namespace ImGida::Tests {
    void Icons() {
        static_assert(std::is_same_v<ButtonIcon, Icon>);
        Host host;
        host.io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
        host.Frame([] {
            ThemeScope theme(DarkTheme(), 1.5f);
            const auto pos = ImGui::GetCursorScreenPos();
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const int first = vertices.Size;
            const ImVec4 tint{.2f, .4f, .8f, .5f};
            DrawIcon(TestIcon, 16, tint);
            const auto size = ImGui::GetItemRectSize();
            Check(
                size.x == 24 && size.y == 24 && vertices.Size == first + 4,
                "custom icon scales its layout once and draws one square"
            );
            Check(
                vertices[first].pos.x == pos.x && vertices[first].pos.y == pos.y &&
                    vertices[first + 2].pos.x == pos.x + size.x &&
                    vertices[first + 2].pos.y == pos.y + size.y,
                "custom icon receives the center and scaled diameter of the reserved area"
            );
            Check(vertices[first].col == ImGui::GetColorU32(tint), "custom icon receives tint and alpha");

            const auto cursor = ImGui::GetCursorScreenPos();
            DrawIcon(nullptr);
            DrawIcon(TestIcon, 0);
            Check(
                ImGui::GetCursorScreenPos().y == cursor.y && vertices.Size == first + 4,
                "missing and zero-size icons consume no space or geometry"
            );

            // Exercise the built-in renderer through a public indicator.
            auto& draw = *ImGui::GetWindowDrawList();
            const auto ink = IM_COL32(10, 20, 30, 128);
            const int before = vertices.Size;
            SpinnerIcon(draw, {60, 60}, 0, ink);
            SpinnerIcon(draw, {60, 60}, 24, 0);
            Check(vertices.Size == before, "invisible indicators emit no geometry");
            SpinnerIcon(draw, {60, 60}, 24, ink);
            Check(vertices.Size > before && vertices[before].col == ink, "built-in indicator preserves tint");

            if constexpr (sizeof(ImDrawIdx) == 2) {
                while (vertices.Size < 65520)
                    draw.AddRectFilled({1, 1}, {2, 2}, ink);
                const int start = vertices.Size;
                SpinnerIcon(draw, {90, 60}, 16, ink);
                const auto& cmd = draw.CmdBuffer.back();
                Check(
                    cmd.VtxOffset == static_cast<unsigned>(start), "indicator starts a new 16-bit index range"
                );
                for (unsigned i = 0; i < cmd.ElemCount; ++i) {
                    const auto vertex = cmd.VtxOffset + draw.IdxBuffer[cmd.IdxOffset + i];
                    Check(
                        vertex < static_cast<unsigned>(vertices.Size),
                        "indicator and fringe indices address reserved vertices"
                    );
                }
            }
        });
    }
} // namespace ImGida::Tests
