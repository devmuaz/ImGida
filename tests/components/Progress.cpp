#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Progress.hpp>

#include <algorithm>
#include <cmath>

namespace ImGida::Tests {
    void ProgressLayout(float scale) {
        Host host;
        host.io.DisplaySize = {420 * scale, 240 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        host.Frame([&] {
            ThemeScope scope(theme, scale);
            auto& draw = *ImGui::GetWindowDrawList();
            const float room = ImGui::GetContentRegionAvail().x;
            const float x = ImGui::GetCursorScreenPos().x;
            Progress(.66f, {}, 335);
            const auto size = ImGui::GetItemRectSize();
            Check(
                !ImGui::GetItemID() && size.x == 335 * scale && size.y == 4 * scale,
                "progress is a passive four-pixel track"
            );
            bool clipped = false;
            for (const auto& cmd : draw.CmdBuffer)
                if (cmd.ElemCount && std::abs(cmd.ClipRect.z - (x + size.x * .66f)) < .01f)
                    clipped = true;
            Check(clipped, "partial progress clips the indicator at the supplied fraction");

            ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 1);
            Progress(.56f, "Upload progress");
            ImGui::PopStyleVar();
            Check(
                ImGui::GetItemRectSize().x == room && ImGui::GetItemRectSize().y == 36 * scale,
                "caption and track share one layout item with independent spacing"
            );

            const int first = draw.VtxBuffer.Size;
            Progress(1.5f, "A very long task name that must fit beside the percentage", 96);
            float end = 0, percent = room;
            for (int i = first; i < draw.VtxBuffer.Size; ++i) {
                const auto& v = draw.VtxBuffer[i];
                if (v.col == ImGui::GetColorU32(theme.text))
                    end = std::max(end, v.pos.x);
                if (v.col == ImGui::GetColorU32(theme.mutedText))
                    percent = std::min(percent, v.pos.x);
            }
            Check(
                end > x && percent < x + 96 * scale && end + 7 * scale <= percent,
                "narrow progress captions leave room for the percentage"
            );
            for (float value : {-1.f, 0.f, 1.f, 2.f}) {
                const int start = draw.VtxBuffer.Size;
                Progress(value, {}, 600);
                const auto color =
                    value <= 0 ? theme.neutral.resting.background : theme.accent.resting.background;
                Check(
                    ImGui::GetItemRectSize().x == room && draw.VtxBuffer.Size > start &&
                        draw.VtxBuffer[start].col == ImGui::GetColorU32(color),
                    "progress clamps the width and shows empty or full endpoints"
                );
            }
        });
    }
} // namespace ImGida::Tests
