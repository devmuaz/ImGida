#include <ImGida/Window.hpp>

#include "detail/Icons.hpp"
#include "detail/Primitives.hpp"

#include <algorithm>
#include <string>

namespace ImGida {
    namespace {
        // Top-level windows can start without a host window. Do not touch the host ID stack.
        class WindowStyle {
          public:
            WindowStyle(const ComponentScope& scope, bool child, bool nativeTitleBar = false) {
                const auto& theme = scope.GetTheme();
                const auto& style = scope.GetStyle();
                const float scale = scope.Scale();
                const auto colors = style.Resolve({});
                ImGui::PushStyleColor(
                    child ? ImGuiCol_ChildBg : ImGuiCol_WindowBg,
                    colors.background.value_or(child ? Color{} : Color(theme.canvas))
                );
                ImGui::PushStyleColor(ImGuiCol_Text, colors.foreground.value_or(theme.text));
                ImGui::PushStyleColor(ImGuiCol_TextDisabled, theme.mutedText);
                ImGui::PushStyleColor(ImGuiCol_Border, colors.border.value_or(theme.border));
                const auto title = nativeTitleBar ? colors.background.value_or(theme.canvas) : theme.surface;
                ImGui::PushStyleColor(ImGuiCol_TitleBg, title);
                ImGui::PushStyleColor(ImGuiCol_TitleBgActive, title);
                ImGui::PushStyleColor(ImGuiCol_TitleBgCollapsed, title);
                ImGui::PushStyleColor(ImGuiCol_NavCursor, theme.focus);
                ImGui::PushStyleColor(ImGuiCol_ResizeGrip, theme.border);
                ImGui::PushStyleColor(ImGuiCol_ResizeGripHovered, theme.mutedText);
                ImGui::PushStyleColor(ImGuiCol_ResizeGripActive, theme.text);
                ImGui::PushStyleColor(ImGuiCol_SeparatorHovered, theme.mutedText);
                ImGui::PushStyleColor(ImGuiCol_SeparatorActive, theme.focus);

                const float inset = child ? theme.spacing.medium : theme.spacing.large;
                const auto padding = style.padding.value_or(Padding{inset, inset});
                ImGui::PushStyleVar(
                    ImGuiStyleVar_WindowPadding,
                    {std::max(0.f, padding.x) * scale, std::max(0.f, padding.y) * scale}
                );
                ImGui::PushStyleVar(
                    child ? ImGuiStyleVar_ChildRounding : ImGuiStyleVar_WindowRounding,
                    std::max(0.f, style.radius.value_or(theme.metrics.radius)) * scale
                );
                ImGui::PushStyleVar(
                    child ? ImGuiStyleVar_ChildBorderSize : ImGuiStyleVar_WindowBorderSize,
                    std::max(0.f, style.borderWidth.value_or(theme.metrics.borderWidth)) * scale
                );
            }

            ~WindowStyle() {
                ImGui::PopStyleVar(3);
                ImGui::PopStyleColor(13);
            }
        };

        // Keep Dear ImGui's title-bar hit targets, navigation, dragging and saved collapse state.
        // Only the caption and glyphs are painted here, including when Begin skips the body.
        bool BeginTitledWindow(
            const char* name,
            std::string_view title,
            const WindowOptions& options,
            ImGuiWindowFlags flags,
            const ComponentScope& scope
        ) {
            const auto& theme = scope.GetTheme();
            const auto& style = ImGui::GetStyle();
            const float scale = scope.Scale();
            const float edge = style.WindowBorderSize;
            const auto side = style.WindowMenuButtonPosition;
            const bool collapse = options.collapsible && side != ImGuiDir_None;
            const float inset = 8 * scale;
            const float gap = 6 * scale;

            // Native title controls use one font square. Size their targets independently
            // of the label, then restore the caller's font before drawing any content.
            const float target = std::max(24 * scale, ImGui::GetFontSize() + 4 * scale);
            ImGui::PushFont(nullptr, target / std::max(.001f, style.FontScaleMain * style.FontScaleDpi));
            const float button = ImGui::GetFontSize();
            const float height = button + 2 * inset;
            const float controls = (int(collapse) + int(options.open != nullptr)) * (button + gap);
            ImGui::PushStyleVar(
                ImGuiStyleVar_WindowMinSize, {std::max(style.WindowMinSize.x, 2 * (inset + edge) + controls),
                                              std::max(style.WindowMinSize.y, height)}
            );
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {inset, inset});
            ImGui::PushStyleVar(ImGuiStyleVar_ItemInnerSpacing, {gap, gap});
            ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, edge);
            for (auto key : {ImGuiCol_Text, ImGuiCol_Button, ImGuiCol_ButtonHovered, ImGuiCol_ButtonActive})
                ImGui::PushStyleColor(key, ImVec4{});
            const bool visible = ImGui::Begin(name, options.open, flags);
            ImGui::PopStyleColor(4);
            ImGui::PopStyleVar(4);
            ImGui::PopFont();

            const auto origin = ImGui::GetWindowPos();
            const ImVec2 end{origin.x + ImGui::GetWindowWidth(), origin.y + height};
            float left = origin.x + inset + edge, right = end.x - inset - edge;
            auto& draw = *ImGui::GetWindowDrawList();
            // Begin clips to the content rectangle. The title lies above it.
            draw.PushClipRect(origin, end, false);
            const auto action = [&](bool leading, Icon icon) {
                const float x = leading ? left : right - button;
                const Rect box{{x, origin.y + inset}, {x + button, end.y - inset}};
                const bool hovered = ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem) &&
                                     ImGui::IsMouseHoveringRect(box.min, box.max, false);
                if (hovered) {
                    const auto fill = ImGui::IsMouseDown(ImGuiMouseButton_Left) ? theme.neutral.pressed
                                                                                : theme.neutral.hovered;
                    draw.AddRectFilled(
                        box.min, box.max, ImGui::GetColorU32(fill),
                        std::min(6.f, theme.metrics.radius) * scale
                    );
                }
                icon(
                    draw, box.Center(), std::min(button, theme.metrics.iconSize * scale),
                    ImGui::GetColorU32(hovered ? theme.text : theme.mutedText)
                );
                if (leading)
                    left += button + gap;
                else
                    right -= button + gap;
            };
            if (options.open)
                action(false, Detail::Icons::Close);
            if (collapse)
                action(
                    side == ImGuiDir_Left,
                    ImGui::IsWindowCollapsed() ? Detail::Icons::Submenu : Detail::Icons::Expand
                );
            if (right > left) {
                Detail::FontScope font(theme.mediumFont);
                const auto label = Detail::Label(title).Fit(right - left);
                label.Draw(
                    {left, origin.y + (height - ImGui::GetFontSize()) * .5f}, {left, origin.y, right, end.y},
                    ImGui::GetColorU32(theme.text)
                );
            }
            draw.PopClipRect();
            return visible;
        }

        void Contents(const ComponentScope& scope, const Content& content) {
            if (!content)
                return;
            const float gap =
                std::max(0.f, scope.GetStyle().gap.value_or(scope.GetTheme().spacing.medium)) * scope.Scale();
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, {gap, gap});

            struct PopSpacing {
                ~PopSpacing() {
                    ImGui::PopStyleVar();
                }
            } spacing;

            content();
        }

        Vec2 SizeFor(const ComponentScope& scope, Vec2 requested) {
            const auto& style = scope.GetStyle();
            return {std::max(0.f, style.width.value_or(requested.x)) * scope.Scale(),
                    std::max(0.f, style.height.value_or(requested.y)) * scope.Scale()};
        }
    } // namespace

    void Window(std::string_view id, const Content& content, const WindowOptions& options) {
        if (options.open && !*options.open)
            return;
        ComponentScope scope(Component::Window, options.style, false);
        WindowStyle surface(scope, false, options.nativeTitleBar);
        const auto title = options.title.empty() ? id : options.title;
        std::string name(title);
        name.append("###").append(id);
        ImGuiWindowFlags flags = ImGuiWindowFlags_None;
        if (!options.titleBar)
            flags |= ImGuiWindowFlags_NoTitleBar;
        if (!options.resizable)
            flags |= ImGuiWindowFlags_NoResize;
        if (!options.movable)
            flags |= ImGuiWindowFlags_NoMove;
        if (!options.collapsible)
            flags |= ImGuiWindowFlags_NoCollapse;
        if (!options.saveState)
            flags |= ImGuiWindowFlags_NoSavedSettings;

        const auto size = SizeFor(scope, options.size);
        if (size.x > 0 || size.y > 0)
            ImGui::SetNextWindowSize(size, options.resizable ? ImGuiCond_FirstUseEver : ImGuiCond_Always);
        if (options.position) {
            const auto origin = ImGui::GetMainViewport()->WorkPos;
            ImGui::SetNextWindowPos(
                {origin.x + options.position->x * scope.Scale(),
                 origin.y + options.position->y * scope.Scale()},
                options.movable ? ImGuiCond_FirstUseEver : ImGuiCond_Always
            );
        }
        const bool visible = options.titleBar && !options.nativeTitleBar
                                 ? BeginTitledWindow(name.c_str(), title, options, flags, scope)
                                 : ImGui::Begin(name.c_str(), options.open, flags);

        struct End {
            ~End() {
                ImGui::End();
            }
        } window;

        if (visible)
            Contents(scope, content);
    }

    bool IsWindowAppearing() {
        return ImGui::IsWindowAppearing();
    }

    void Workspace(std::string_view id, const Content& content, const Style& style) {
        const auto* viewport = ImGui::GetMainViewport();
        if (viewport->WorkSize.x <= 0 || viewport->WorkSize.y <= 0)
            return;
        Style layout = style;
        layout.padding = Padding{};
        layout.radius = 0;
        layout.borderWidth = 0;
        ComponentScope scope(Component::Window, layout, false);
        WindowStyle surface(scope, false);
        ImGui::SetNextWindowPos(viewport->WorkPos);
        ImGui::SetNextWindowSize(viewport->WorkSize);
        ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                                 ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollWithMouse |
                                 ImGuiWindowFlags_NoBringToFrontOnFocus;
#ifdef IMGUI_HAS_DOCK
        flags |= ImGuiWindowFlags_NoDocking;
        ImGui::SetNextWindowViewport(viewport->ID);
#endif
        const auto name = std::string("###workspace-").append(id);
        const bool visible = ImGui::Begin(name.c_str(), nullptr, flags);

        struct End {
            ~End() {
                ImGui::End();
            }
        } window;

        if (visible)
            Contents(scope, content);
    }

    bool WorkspaceShortcut(ImGuiKeyChord chord) {
        if (ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopup) ||
            ImGui::IsMouseDown(ImGuiMouseButton_Left) || ImGui::GetIO().WantTextInput)
            return false;
        // A read-only text selection should not trap workspace navigation.
        return ImGui::Shortcut(chord, ImGuiInputFlags_RouteGlobal | ImGuiInputFlags_RouteOverActive);
    }

    void ChildWindow(std::string_view id, const Content& content, const ChildWindowOptions& options) {
        ComponentScope scope(Component::ChildWindow, options.style);
        WindowStyle surface(scope, true);
        const auto size = SizeFor(scope, options.size);
        const auto key =
            id.empty() ? ImGui::GetID("##child") : ImGui::GetID(id.data(), id.data() + id.size());
        ImGuiChildFlags flags = ImGuiChildFlags_AlwaysUseWindowPadding;
        if (options.border || scope.GetStyle().borderWidth.value_or(0) > 0)
            flags |= ImGuiChildFlags_Borders;
        const auto scroll = options.horizontalScroll ? ImGuiWindowFlags_HorizontalScrollbar : 0;
        const bool visible = ImGui::BeginChild(key, size, flags, scroll);

        struct End {
            ~End() {
                ImGui::EndChild();
            }
        } window;

        if (visible)
            Contents(scope, content);
    }
} // namespace ImGida
