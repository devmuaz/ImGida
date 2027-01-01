#include <ImGida/Splitter.hpp>
#include <ImGida/Behavior.hpp>

#include "detail/Primitives.hpp"

#include <algorithm>
#include <cmath>

namespace ImGida {
    bool Splitter(
        std::string_view id,
        float& paneSize,
        const Content& first,
        const Content& second,
        const SplitterOptions& options
    ) {
        const ComponentScope scope(Component::Splitter, options.style);
        const auto& theme = scope.GetTheme();
        const auto& style = scope.GetStyle();
        const float scale = scope.Scale();
        Detail::Skin skin(id);
        const bool horizontal = options.orientation == Orientation::Horizontal;
        const auto start = ImGui::GetCursorScreenPos();
        const float width = skin.Width(style.width.value_or(options.width));
        const float h = style.height.value_or(options.height);
        const float height = std::max(1.f, h > 0 ? h * scale : ImGui::GetContentRegionAvail().y);
        const float length = horizontal ? width : height;
        const float cross = horizontal ? height : width;
        const auto axes = [horizontal](float along, float across) {
            return horizontal ? ImVec2{along, across} : ImVec2{across, along};
        };
        const auto position = [&](float offset) {
            return ImVec2{start.x + (horizontal ? offset : 0), start.y + (horizontal ? 0 : offset)};
        };
        const auto pane = [&](const char* name, ImVec2 pos, float span, const Content& content,
                              const SplitterPaneOptions& config) {
            ImGui::SetCursorScreenPos(pos);
            const auto region = axes(span, cross);
            const auto pad = style.padding.value_or(Padding{});
            const float x = config.padding.x < 0 ? pad.x : config.padding.x;
            const float y = config.padding.y < 0 ? pad.y : config.padding.y;
            const ImVec2 inset{std::clamp(x * scale, 0.f, region.x / 2),
                               std::clamp(y * scale, 0.f, region.y / 2)};
            if (config.resetScroll && config.resetScroll())
                ImGui::SetNextWindowScroll({0, 0});
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, inset);
            const bool visible = ImGui::BeginChild(
                name, region, ImGuiChildFlags_NavFlattened | ImGuiChildFlags_AlwaysUseWindowPadding,
                ImGuiWindowFlags_NoBackground
            );
            ImGui::PopStyleVar();
            if (visible && content)
                content();
            ImGui::EndChild();
        };
        if (options.view != SplitterView::Both) {
            const bool showFirst = options.view == SplitterView::First;
            const auto& config = showFirst ? options.first : options.second;
            if (config.background.w > 0)
                ImGui::GetWindowDrawList()->AddRectFilled(
                    start, {start.x + width, start.y + height}, ImGui::GetColorU32(config.background),
                    std::max(0.f, config.radius) * scale, config.corners
                );
            pane(showFirst ? "first" : "second", start, length, showFirst ? first : second, config);
            return false;
        }
        if (length < 3) {
            ImGui::Dummy({width, height});
            return false;
        }
        const float grip = std::clamp(std::round(options.thickness * scale), 1.f, length - 2);
        const float space = length - grip;
        const float minA = std::max(1.f, options.minFirst * scale);
        const float minB = std::max(1.f, options.minSecond * scale);
        const bool constrained = minA + minB > space;
        const float low =
            constrained ? std::clamp(std::round(space * minA / (minA + minB)), 1.f, space - 1) : minA;
        const float high = constrained ? low : space - minB;
        const float preferred = std::isfinite(paneSize) ? std::round(paneSize * scale) : space * .5f;
        const auto fromAnchor = [&](float value) {
            return options.anchorSecond ? space - value : value;
        };
        float split = std::clamp(fromAnchor(preferred), low, high);

        ImGui::BeginGroup();
        ImGui::SetCursorScreenPos(position(split));
        const auto size = axes(grip, cross);
        // The painted divider shows focus. Keep the invisible drag target out of its own outline.
        ImGui::PushStyleColor(ImGuiCol_NavCursor, ImVec4{});
        auto state = Behavior::Button(
            "grip",
            {.width = size.x / scale, .height = size.y / scale, .disabled = options.disabled || low == high}
        );
        ImGui::PopStyleColor();
        if (state.hovered || state.pressed)
            ImGui::SetMouseCursor(horizontal ? ImGuiMouseCursor_ResizeEW : ImGuiMouseCursor_ResizeNS);

        float delta = 0;
        if (state.pressed && ImGui::IsMouseDown(ImGuiMouseButton_Left) && ImGui::IsMousePosValid()) {
            // Keep the grip pinned to the pointer even after dragging past either limit.
            const auto mouse = ImGui::GetMousePos();
            const float along = horizontal ? mouse.x - start.x : mouse.y - start.y;
            const auto anchor = ImGui::GetID("grab-offset");
            auto& storage = *ImGui::GetStateStorage();
            if (ImGui::IsItemActivated()) {
                if (options.resetSize && std::isfinite(*options.resetSize) &&
                    ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
                    delta = std::clamp(fromAnchor(std::round(*options.resetSize * scale)), low, high) - split;
                storage.SetFloat(anchor, along - (split + delta));
            } else
                delta = along - split - storage.GetFloat(anchor);
        } else if (state.focused && ImGui::IsWindowFocused()) {
            const bool back = ImGui::IsKeyPressed(horizontal ? ImGuiKey_LeftArrow : ImGuiKey_UpArrow);
            const bool forward = ImGui::IsKeyPressed(horizontal ? ImGuiKey_RightArrow : ImGuiKey_DownArrow);
            if (back != forward) {
                delta = (forward ? 1 : -1) * std::max(1.f, options.keyboardStep * scale);
                ImGui::SetKeyboardFocusHere(-1);
            }
        }
        const float next = std::clamp(split + delta, low, high);
        const bool changed = next != split;
        if (changed) {
            split = next;
            paneSize = fromAnchor(split) / scale;
        }

        // Paint in the parent so the backgrounds meet under the divider and stay put
        // when either pane scrolls. The grip's full width remains interactive.
        const auto middle = position(split + grip * .5f);
        const auto extent = axes(0, cross);
        const auto fill = [&](const SplitterPaneOptions& pane, ImVec2 from, ImVec2 to) {
            if (pane.background.w > 0)
                ImGui::GetWindowDrawList()->AddRectFilled(
                    from, {to.x + extent.x, to.y + extent.y}, ImGui::GetColorU32(pane.background),
                    std::max(0.f, pane.radius) * scale, pane.corners
                );
        };
        fill(options.first, start, middle);
        fill(options.second, middle, position(length));

        // Initial window focus should not make the first divider look active.
        auto visual = state;
        visual.focused = state.focused && Detail::KeyboardFocusVisible();
        const bool highlighted = visual.hovered || visual.pressed || visual.focused;
        const auto colors = style.Resolve(visual);
        const auto target =
            colors.foreground.value_or(colors.border.value_or(highlighted ? theme.focus : theme.border));
        const auto ink = Animate("divider", target, theme.motion.fast, theme.motion.easing);
        const float line =
            std::min(grip, std::max(1.f, theme.metrics.borderWidth * scale * (highlighted ? 2 : 1)));
        const auto origin = position(split);
        const auto end = position(split + grip);
        state.bounds = {origin, {origin.x + size.x, origin.y + size.y}};
        if (state.visible) {
            Draw draw;
            const Detail::StateOpacity opacity(colors);
            if (options.render) {
                draw.Clip(state.bounds, [&] {
                    options.render({state, draw, {}, scale, Component::Splitter});
                });
            } else {
                if (colors.background)
                    draw.RoundedRect(state.bounds, *colors.background);
                draw.Line(middle, {middle.x + extent.x, middle.y + extent.y}, ink, line);
            }
        }

        pane("first", start, split, first, options.first);
        pane("second", end, space - split, second, options.second);
        ImGui::EndGroup();
        return changed;
    }
} // namespace ImGida
