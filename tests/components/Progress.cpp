#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Progress.hpp>
#include <ImGida/Steps.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace ImGida::Tests {
    namespace {
        void StepIndicator(Host& host, float scale) {
            constexpr std::string_view labels[]{"Source", "Packages", "Install"};
            static int checks;
            const auto check = [](ImDrawList&, ImVec2, float, ImU32) {
                ++checks;
            };
            ImVec2 marker;
            const auto frame = [&] {
                ThemeScope scope(scale == 1.5f ? DarkTheme() : LightTheme(), scale);
                const float y = ImGui::GetCursorPosY();
                Steps("empty", {}, 0);
                Check(ImGui::GetCursorPosY() == y, "empty step sequences take no space");

                checks = 0;
                const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                const int start = vertices.Size;
                Steps("setup", labels, 1, {.completedIcon = check, .style = {.width = 360}});
                const int full = vertices.Size - start;
                const auto size = ImGui::GetItemRectSize();
                Check(
                    !ImGui::GetItemID() && size.x == 360 * scale && size.y == 22 * scale && checks == 1,
                    "steps use one passive row with checks only before the current step"
                );

                Steps("compact", labels, 1, {.completedIcon = check, .style = {.width = 124}});
                const auto compact = ImGui::GetItemRectSize();
                const auto origin = ImGui::GetItemRectMin();
                marker = {origin.x + compact.x / 2, origin.y + compact.y / 2};
                Check(
                    compact.x == 124 * scale && compact.y == size.y && checks == 2 &&
                        vertices.Size - start - full < full,
                    "compact steps retain markers and row height while hiding labels"
                );

                Steps("first", labels, -1, {.completedIcon = check});
                Check(checks == 2, "a negative step starts at the beginning");
                Steps("done", labels, 4, {.completedIcon = check});
                Check(checks == 5, "steps beyond the sequence mark all steps complete");
            };
            host.Frame(frame);
            const auto lists = ImGui::GetDrawData()->CmdListsCount;
            host.io.AddMousePosEvent(marker.x, marker.y);
            for (int i = 0; i < 26; ++i)
                host.Frame(frame);
            Check(ImGui::GetDrawData()->CmdListsCount > lists, "hovering a compact marker reveals its label");
        }

        void History(Host& host, float scale) {
            constexpr float gap = std::numeric_limits<float>::quiet_NaN();
            constexpr float samples[]{-5, 2, 4, gap, 12};
            constexpr auto ink = Color::FromRGB(0x198475);
            float inspected = 0;
            Rect plot;
            const auto frame = [&] {
                ThemeScope scope(LightTheme(), scale);
                const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                const auto start = vertices.Size;
                Sparkline(
                    samples, {.minimum = 0,
                              .maximum = 10,
                              .format =
                                  [&](float value) {
                                      inspected = value;
                                      return "Reading";
                                  },
                              .style = {.width = 216, .height = 48, .foreground = ink},
                              .fillOpacity = .23f}
                );
                plot = {ImGui::GetItemRectMin(), ImGui::GetItemRectMax()};
                Check(
                    !ImGui::GetItemID() && plot.Width() == 216 * scale && plot.Height() == 48 * scale,
                    "sparkline uses one passive scaled slot"
                );
                bool low = false, high = false;
                int filled = 0;
                for (int i = start; i < vertices.Size; ++i) {
                    const auto& vertex = vertices[i];
                    if (vertex.col == ImGui::GetColorU32(ink.Alpha(.23f))) {
                        ++filled;
                        Check(
                            vertex.pos.x <= plot.Center().x, "sparkline fill stops before a missing sample"
                        );
                        const auto& base = vertices[i + 1];
                        Check(
                            base.pos.x == vertex.pos.x && base.pos.y == plot.max.y - 8 * scale &&
                                base.col == ImGui::GetColorU32(ink.Alpha(0)),
                            "sparkline fill fades vertically to the plot baseline"
                        );
                    }
                    if (vertex.col != ImGui::GetColorU32(ink))
                        continue;
                    Check(plot.Contains(vertex.pos), "finite points and gaps stay within the plot");
                    low |= vertex.pos.x < plot.min.x + 12 * scale && vertex.pos.y > plot.max.y - 12 * scale;
                    high |= vertex.pos.x > plot.max.x - 12 * scale && vertex.pos.y < plot.min.y + 12 * scale;
                }
                Check(filled == 3, "an isolated sample draws a marker without an area");
                Check(
                    low && high, "clamped endpoints draw even when a missing sample isolates the last point"
                );
                const float available = ImGui::GetContentRegionAvail().x;
                Sparkline({});
                Check(ImGui::GetItemRectSize().x == available, "empty charts reserve the complete row");
                const int flatStart = vertices.Size;
                std::array<float, 600> flat;
                flat.fill(7);
                Sparkline(flat, {.style = {.foreground = ink}});
                const auto center = ImGui::GetItemRectMin().y + ImGui::GetItemRectSize().y / 2;
                bool reachesEnd = false;
                for (int i = flatStart; i < vertices.Size; ++i) {
                    const auto& vertex = vertices[i];
                    if (vertex.col != ImGui::GetColorU32(ink))
                        continue;
                    Check(std::abs(vertex.pos.y - center) < 2 * scale, "flat histories are centered");
                    reachesEnd |= vertex.pos.x >= ImGui::GetItemRectMax().x - 10 * scale;
                }
                Check(reachesEnd, "long histories reach the final reading");
            };
            host.Frame(frame);
            Check(inspected == 0, "idle plots do not run formatters");
            host.io.AddMousePosEvent(plot.Center().x, plot.Center().y);
            host.Frame(frame);
            Check(inspected == 4, "hovering a sample sends the original reading to its tooltip");
            inspected = 0;
            host.io.AddMousePosEvent(plot.max.x - 58 * scale, plot.Center().y);
            host.Frame(frame);
            Check(inspected == 0, "unavailable samples do not produce a tooltip");
        }
    } // namespace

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
        History(host, scale);
        StepIndicator(host, scale);
    }
} // namespace ImGida::Tests
