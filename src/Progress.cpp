#include <ImGida/Progress.hpp>
#include <ImGida/Behavior.hpp>
#include <ImGida/Theme.hpp>
#include <ImGida/Tooltip.hpp>
#include "detail/Primitives.hpp"
#include <algorithm>
#include <array>
#include <cfloat>
#include <cmath>
#include <cstdio>

namespace ImGida {
    namespace {
        // One trapezoid per pair of adjacent samples. A shared vertex color at each endpoint
        // keeps the gradient continuous, including across batches. Never bridge missing samples.
        void FillUnderLine(ImDrawList& list, std::span<const Vec2> points, float bottom, Color tint) {
            if (points.size() < 2)
                return;
            const auto uv = ImGui::GetFontTexUvWhitePixel();
            const auto top = ImGui::GetColorU32(tint);
            const auto base = ImGui::GetColorU32(tint.Alpha(0));
            const auto count = static_cast<int>(points.size());
            list.PrimReserve(6 * (count - 1), 2 * count);
            for (int i = 0; i < count; ++i) {
                if (i > 0) {
                    const auto n = list._VtxCurrentIdx;
                    for (const auto index : {n - 2, n, n + 1, n - 2, n + 1, n - 1})
                        list.PrimWriteIdx(static_cast<ImDrawIdx>(index));
                }
                list.PrimWriteVtx(points[i], uv, top);
                list.PrimWriteVtx({points[i].x, bottom}, uv, base);
            }
        }

        void Track(float value, std::string_view label, float width) {
            Detail::Skin skin("progress");
            const auto& [t, s] = skin.style;
            value = std::isfinite(value) ? std::clamp(value, 0.0f, 1.0f) : 0.0f;
            const float w = skin.Width(width);
            const float line = std::max(20 * s, ImGui::GetFontSize());
            const float gap = std::max(0.f, CurrentStyle().gap.value_or(12.f)) * s;
            const float caption = label.empty() ? 0 : line + gap;
            ImGui::Dummy({w, caption + std::max(1.f, CurrentStyle().height.value_or(4.f) * s)});
            if (!ImGui::IsItemVisible())
                return;

            auto a = ImGui::GetItemRectMin();
            const auto b = ImGui::GetItemRectMax();
            auto& draw = *ImGui::GetWindowDrawList();
            if (!label.empty()) {
                char percent[12];
                std::snprintf(percent, sizeof(percent), "%.0f%%", value * 100);
                const float right = b.x - ImGui::CalcTextSize(percent).x;
                const float y = a.y + (line - ImGui::GetFontSize()) / 2;
                const ImVec4 clip{a.x, a.y, b.x, a.y + line};
                draw.AddText(
                    ImGui::GetFont(), ImGui::GetFontSize(), {std::max(a.x, right), y},
                    ImGui::GetColorU32(t.mutedText), percent, nullptr, 0, &clip
                );

                Detail::FontScope medium(t.mediumFont);
                const Detail::Label title(label);
                const auto text = title.Fit(std::max(0.f, right - a.x - 8 * s));
                text.Draw({a.x, y}, {a.x, a.y, a.x + text.width, a.y + line}, ImGui::GetColorU32(t.text));
                if (text.truncated)
                    title.ShowTooltip();
                a.y += caption;
            }

            // Clip the full rounded shape so a partial fill ends at a straight edge.
            if (value < 1)
                Detail::Pill(draw, a, b, ImGui::GetColorU32(t.neutral.resting.background));
            if (value > 0) {
                draw.PushClipRect(a, {a.x + w * value, b.y}, true);
                Detail::Pill(
                    draw, a, b,
                    ImGui::GetColorU32(
                        CurrentStyle().Resolve({}).foreground.value_or(t.accent.resting.background)
                    )
                );
                draw.PopClipRect();
            }
        }
    } // namespace

    void Progress(float value, std::string_view label, float width) {
        ComponentScope scope(Component::Progress);
        Track(value, label, width);
    }

    void Progress(std::string_view id, float value, std::string_view label, float width) {
        ComponentScope scope(Component::Progress);
        value = std::isfinite(value) ? std::clamp(value, 0.f, 1.f) : 0.f;
        Track(Animate(id, value), label, width);
    }

    void SegmentedProgress(std::span<const ProgressSegment> segments, const Style& style) {
        const ComponentScope scope(Component::Progress, style);
        const auto& resolved = scope.GetStyle();
        const float scale = scope.Scale();
        const Detail::Skin skin("segmented-progress");
        ImGui::Dummy({skin.Width(0), std::max(1.f, resolved.height.value_or(4) * scale)});
        const auto item = Behavior::LastItem();
        if (!item.visible)
            return;

        const auto colors = resolved.Resolve(item);
        const Detail::StateOpacity opacity(colors);
        const auto& bounds = item.bounds;
        const float radius = resolved.radius ? *resolved.radius * scale : bounds.Height() * .5f;
        const Draw draw;
        // Normalize before adding so even several maximum finite weights cannot overflow.
        double largest = 0;
        for (const auto& segment : segments)
            if (std::isfinite(segment.value))
                largest = std::max(largest, segment.value);
        if (largest == 0) {
            draw.RoundedRect(
                bounds, colors.background.value_or(scope.GetTheme().neutral.resting.background), radius
            );
            return;
        }
        const auto weight = [largest](double value) {
            return std::isfinite(value) && value > 0 ? value / largest : 0.;
        };
        double total = 0;
        for (const auto& segment : segments)
            total += weight(segment.value);

        // Snap shared edges to framebuffer pixels. Some backends truncate each scissor's
        // origin and width separately, leaving a one-pixel gap between fractional clips.
        const float density = std::max(1.f, ImGui::GetIO().DisplayFramebufferScale.x);
        const auto snap = [density](float x) {
            return std::round(x * density) / density;
        };
        double cumulative = 0;
        float left = snap(bounds.min.x);
        for (const auto& segment : segments) {
            cumulative += weight(segment.value);
            const float right = snap(bounds.min.x + bounds.Width() * static_cast<float>(cumulative / total));
            draw.Clip({{left, bounds.min.y}, {right, bounds.max.y}}, [&] {
                draw.RoundedRect(bounds, segment.color, radius);
            });
            left = right;
        }
    }

    void Sparkline(std::span<const float> samples, const SparklineOptions& options) {
        const ComponentScope scope(Component::Sparkline, options.style);
        const auto& theme = scope.GetTheme();
        const auto& style = scope.GetStyle();
        const float s = scope.Scale();
        const Detail::Skin skin("sparkline");
        ImGui::Dummy({skin.Width(0), std::max(1.f, style.height.value_or(56) * s)});
        const auto item = Behavior::LastItem();
        if (!item.visible)
            return;

        const auto colors = style.Resolve(item);
        const Detail::StateOpacity opacity(colors);
        const auto& bounds = item.bounds;
        const float radius = style.radius.value_or(theme.metrics.radius) * s;
        const float border = style.borderWidth.value_or(theme.metrics.borderWidth) * s;
        const Color ink = colors.foreground.value_or(theme.text);
        Draw draw;
        draw.RoundedRect(bounds, colors.background.value_or(theme.inputFill), radius);
        draw.Outline(bounds, colors.border.value_or(theme.border), radius, border);
        const auto padding = style.padding.value_or(Padding{8, 8});
        const float dx = std::max(0.f, padding.x) * s, dy = std::max(0.f, padding.y) * s;
        const Rect plot{{bounds.min.x + dx, bounds.min.y + dy}, {bounds.max.x - dx, bounds.max.y - dy}};
        const float thickness = options.thickness * s;
        if (samples.empty() || plot.Width() <= 0 || plot.Height() <= 0 || !std::isfinite(thickness) ||
            thickness <= 0)
            return;

        float low = FLT_MAX, high = -FLT_MAX;
        for (const float sample : samples) {
            if (std::isfinite(sample)) {
                low = std::min(low, sample);
                high = std::max(high, sample);
            }
        }
        if (low > high)
            return;
        const bool fixedMin = options.minimum && std::isfinite(*options.minimum);
        const bool fixedMax = options.maximum && std::isfinite(*options.maximum);
        if (fixedMin)
            low = *options.minimum;
        if (fixedMax)
            high = *options.maximum;
        const double range = static_cast<double>(high) - low;
        const double baseline = fixedMin ? 0. : fixedMax ? 1. : .5;
        const auto point = [&](std::size_t i) {
            const float x =
                samples.size() == 1 ? .5f : static_cast<float>(i) / static_cast<float>(samples.size() - 1);
            const double fraction = range > 0 ? (static_cast<double>(samples[i]) - low) / range : baseline;
            return Vec2{plot.min.x + plot.Width() * x,
                        plot.max.y - plot.Height() * static_cast<float>(std::clamp(fraction, 0., 1.))};
        };
        const auto mouse = ImGui::GetMousePos();
        const float hover = std::clamp((mouse.x - plot.min.x) / plot.Width(), 0.f, 1.f);
        const auto index = static_cast<std::size_t>(
            std::round(static_cast<double>(hover) * static_cast<double>(samples.size() - 1))
        );
        const bool inspect = options.showTooltip && item.hovered && std::isfinite(samples[index]);
        draw.Clip(bounds, [&] {
            if (inspect) {
                const float x = point(index).x;
                draw.Line({x, plot.min.y}, {x, plot.max.y}, theme.mutedText.Alpha(.4f), s);
            }
            // Bound each stroke, sharing an endpoint across batches so long histories stay continuous.
            std::array<Vec2, 256> line;
            std::size_t count = 0;
            const auto finish = [&] {
                if (count == 1)
                    draw.Circle(line.front(), thickness, ink);
                else if (count > 1) {
                    const std::span<const Vec2> points(line.data(), count);
                    if (options.fillOpacity > 0 && std::isfinite(options.fillOpacity))
                        FillUnderLine(
                            draw.Native(), points, plot.max.y,
                            ink.Alpha(ink.w * std::min(options.fillOpacity, 1.f))
                        );
                    draw.Polyline(points, ink, thickness);
                }
                count = 0;
            };
            for (std::size_t i = 0; i < samples.size(); ++i) {
                if (!std::isfinite(samples[i])) {
                    finish();
                    continue;
                }
                if (count == line.size()) {
                    finish();
                    line[count++] = line.back();
                }
                line[count++] = point(i);
            }
            finish();
            if (inspect)
                draw.Circle(point(index), 3 * s, ink);
        });
        if (inspect) {
            if (options.format) {
                Tooltip(options.format(samples[index]), {.delay = 0});
            } else {
                char value[32];
                std::snprintf(value, sizeof(value), "%.4g", static_cast<double>(samples[index]));
                Tooltip(value, {.delay = 0});
            }
        }
    }
} // namespace ImGida
