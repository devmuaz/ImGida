#include <ImGida/Feedback.hpp>
#include <ImGida/Behavior.hpp>

#include "detail/Icons.hpp"
#include "detail/Primitives.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace ImGida {
    void Toast(
        std::string_view id,
        bool& visible,
        std::string_view title,
        std::string_view description,
        const ToastOptions& options
    ) {
        if (!visible)
            return;
        const ComponentScope scope(Component::Toast, options.style, options.inlineNotice);
        const auto& theme = scope.GetTheme();
        const auto& style = scope.GetStyle();
        const float scale = scope.Scale();
        const auto* viewport = ImGui::GetMainViewport();
        const auto stackFrame = ImGui::GetID("##toast-stack-frame");
        const auto stackOffset = ImGui::GetID("##toast-stack-offset");
        auto& storage = *ImGui::GetStateStorage();
        const int frame = ImGui::GetFrameCount();
        const float offset = storage.GetInt(stackFrame) == frame ? storage.GetFloat(stackOffset) : 0;
        Detail::Skin skin(id);
        const auto lastFrame = ImGui::GetID("last-frame");
        const auto timer = ImGui::GetID("timer");
        float elapsed = storage.GetInt(lastFrame, -1) == frame - 1 ? storage.GetFloat(timer) : 0;

        const auto pad = style.padding.value_or(Padding{theme.spacing.large, theme.spacing.large});
        const float margin = theme.spacing.large * scale;
        const float gap = style.gap.value_or(theme.spacing.small) * scale;
        const float width = std::clamp(
            style.width.value_or(options.width) * scale, 1.f, std::max(1.f, viewport->WorkSize.x - 2 * margin)
        );
        skin.Var(ImGuiStyleVar_WindowPadding, {pad.x * scale, pad.y * scale});
        skin.Var(ImGuiStyleVar_WindowBorderSize, theme.metrics.borderWidth * scale);
        skin.Var(ImGuiStyleVar_WindowRounding, theme.metrics.radius * scale);
        skin.Var(ImGuiStyleVar_ItemSpacing, {gap, gap});
        skin.Color(ImGuiCol_WindowBg, theme.surface);
        skin.Color(ImGuiCol_Border, theme.border);
        bool draw = false;
        if (options.inlineNotice) {
            skin.Color(ImGuiCol_ChildBg, theme.surface);
            skin.Var(ImGuiStyleVar_ChildBorderSize, theme.metrics.borderWidth * scale);
            skin.Var(ImGuiStyleVar_ChildRounding, theme.metrics.radius * scale);
            const auto flags = ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY |
                               ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_NavFlattened;
            draw = ImGui::BeginChild("##notice", {skin.Width(width / scale), 0}, flags);
        } else {
            ImGui::SetNextWindowPos(
                {viewport->WorkPos.x + viewport->WorkSize.x - margin,
                 viewport->WorkPos.y + viewport->WorkSize.y - margin - offset},
                ImGuiCond_Always, {1, 1}
            );
            ImGui::SetNextWindowSize({width, 0});
            char name[36];
            std::snprintf(name, sizeof(name), "##ImGidaToast-%08X", ImGui::GetID("window"));
            ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize |
                                     ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoSavedSettings |
                                     ImGuiWindowFlags_NoMove;
#ifdef IMGUI_HAS_DOCK
            flags |= ImGuiWindowFlags_NoDocking;
#endif
            draw = ImGui::Begin(name, nullptr, flags);
        }
        if (draw) {
            const auto start = ImGui::GetCursorScreenPos();
            const float room = ImGui::GetContentRegionAvail().x;
            const float side = theme.metrics.extraSmall.height * scale;
            const float inset = options.showCloseButton ? side + gap : 0;
            ImGui::BeginGroup();
            if (!title.empty())
                Detail::Text(title, theme.text, {.medium = true, .rightInset = inset});
            if (!description.empty())
                Detail::Text(description, theme.mutedText, {.rightInset = inset});
            if (options.showCloseButton) {
                ImGui::SetCursorScreenPos({start.x + std::max(0.f, room - side), start.y});
                if (Button(
                        "dismiss", "",
                        {.size = Size::ExtraSmall,
                         .variant = ButtonVariant::Ghost,
                         .icon = Detail::Icons::Close}
                    ))
                    visible = false;
            }
            ImGui::EndGroup();
            if (options.action)
                options.action();

            if (!ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows) &&
                !ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows))
                elapsed += ImGui::GetIO().DeltaTime;
            if (options.duration.count() > 0 &&
                elapsed * 1000 >= static_cast<float>(options.duration.count()))
                visible = false;
        }
        if (options.inlineNotice)
            ImGui::EndChild();
        else {
            const float height = ImGui::GetWindowHeight();
            ImGui::End();
            storage.SetInt(stackFrame, frame);
            storage.SetFloat(stackOffset, offset + height + theme.spacing.medium * scale);
        }
        storage.SetInt(lastFrame, visible ? frame : -1);
        storage.SetFloat(timer, elapsed);
    }

    void Skeleton(std::string_view id, Vec2 size, const Style& style) {
        const ComponentScope scope(Component::Skeleton, style);
        const auto& theme = scope.GetTheme();
        const auto& resolved = scope.GetStyle();
        Detail::Skin skin(id);
        const auto rect =
            Behavior::Region({resolved.width.value_or(size.x), resolved.height.value_or(size.y)});
        if (!ImGui::IsItemVisible())
            return;
        auto fill = theme.neutral.resting.background;
        if (theme.motion.enabled && theme.motion.slow.count() > 0) {
            const double speed = 1200.0 / static_cast<double>(theme.motion.slow.count());
            const float cycle = static_cast<float>(std::cos(ImGui::GetTime() * speed));
            fill = fill.Mix(theme.text, .035f * (1 + cycle));
        }
        Draw{}.RoundedRect(rect, fill, theme.metrics.radius * scope.Scale());
    }
} // namespace ImGida
