#include "TextEditor.hpp"
#include <ImGida/Textarea.hpp>
#include <algorithm>

namespace ImGida::Detail {
    namespace {
        int ResizeText(ImGuiInputTextCallbackData* event) {
            auto& value = *static_cast<std::string*>(event->UserData);
            value.resize(static_cast<std::size_t>(event->BufTextLen));
            // Resizing can move the string's buffer. ImGui writes the edit through this pointer.
            event->Buf = value.data();
            return 0;
        }

        constexpr float gripWidth = 12;

        void BeginResizableFrame(Skin& skin, ImVec2 pos, ImVec2 end, bool disabled) {
            const auto& [theme, scale] = skin.style;
            ImGui::BeginGroup();
            // The bottom inset outside the grip still belongs to the editor.
            if (!disabled && ImGui::IsMouseClicked(ImGuiMouseButton_Left) && ImGui::IsWindowHovered() &&
                ImGui::IsMouseHoveringRect(
                    {pos.x, end.y - gripHeight * scale}, {end.x - gripWidth * scale, end.y}
                ))
                ImGui::SetKeyboardFocusHere();
            auto* draw = ImGui::GetWindowDrawList();
            const float radius = theme.metrics.radius * scale;
            draw->AddRectFilled(pos, end, ImGui::GetColorU32(ImGuiCol_FrameBg), radius);
            draw->AddRect(pos, end, ImGui::GetColorU32(ImGuiCol_Border), radius, 0, scale);
            skin.Color(ImGuiCol_FrameBg, {});
            skin.Color(ImGuiCol_ScrollbarBg, {});
            skin.Var(ImGuiStyleVar_FrameBorderSize, 0);
            // A scrolling child draws after the parent. Keep partial lines clear of the top border.
            ImGui::PushClipRect({pos.x, pos.y + 2 * scale}, end, true);
        }

        void EndResizableFrame(
            ImVec2 end,
            float width,
            float scale,
            const TextareaResize& resize,
            ImVec4 color
        ) {
            ImGui::PopClipRect();
            const float depth = gripHeight * scale;
            const float span = std::min(width, gripWidth * scale);
            ImGui::SetCursorScreenPos({end.x - span, end.y - depth});
            ImGui::InvisibleButton("##grip", {span, depth});
            if (ImGui::IsItemHovered() || ImGui::IsItemActive())
                ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS);
            if (ImGui::IsItemActive()) {
                // Anchor the drag to the bottom even when a centered layout moves the top.
                auto* storage = ImGui::GetStateStorage();
                const auto key = ImGui::GetID("##grabOffset");
                const float delta = ImGui::GetMousePos().y - end.y;
                if (ImGui::IsItemActivated())
                    storage->SetFloat(key, delta);
                else {
                    const float start = std::clamp(resize.height, resize.minHeight, resize.maxHeight);
                    const float next = start + (delta - storage->GetFloat(key)) / scale;
                    resize.height = std::clamp(next, resize.minHeight, resize.maxHeight);
                }
            }
            if (ImGui::IsItemVisible() && span >= 10 * scale) {
                auto* draw = ImGui::GetWindowDrawList();
                for (float length : {6.f, 10.f})
                    draw->AddLine(
                        {end.x - length * scale, end.y - 3 * scale},
                        {end.x - 3 * scale, end.y - length * scale}, ImGui::GetColorU32(color), .8f * scale
                    );
            }
            ImGui::EndGroup();
        }

        void MultilineHint(const std::string& value, const char* placeholder, ImVec4 color) {
            if (!value.empty() || !placeholder || !*placeholder || !ImGui::IsItemVisible())
                return;
            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            const auto pad = ImGui::GetStyle().FramePadding;
            const float width = b.x - a.x - 2 * pad.x;
            if (width <= 0)
                return;
            auto* draw = ImGui::GetWindowDrawList();
            draw->PushClipRect({a.x + pad.x, a.y}, {b.x - pad.x, b.y}, true);
            draw->AddText(
                nullptr, 0, {a.x + pad.x, a.y + pad.y}, ImGui::GetColorU32(color), placeholder, nullptr, width
            );
            draw->PopClipRect();
        }
    } // namespace

    void EditorFocus(const ThemeSelection& style, bool invalid, bool active, ImDrawFlags corners) {
        const auto& [t, s] = style;
        if (active && ImGui::IsItemVisible())
            FocusBorder(
                ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), t.metrics.radius * s,
                invalid ? t.destructive : t.inputFocusBorder, s, corners
            );
    }

    bool Editor(
        std::string_view id,
        std::string& value,
        const InputOptions& opt,
        float multilineHeight,
        bool grouped,
        const TextareaResize* resize,
        bool selectAll,
        float paddingX
    ) {
        Skin skin(id);
        skin.Surface();
        const auto& [t, s] = skin.style;
        if (opt.invalid)
            skin.Color(ImGuiCol_Border, t.destructive);
        if (opt.disabled && !grouped) {
            skin.Color(ImGuiCol_FrameBg, t.neutral.resting.background);
            skin.Var(ImGuiStyleVar_DisabledAlpha, .5f);
        }
        skin.Color(ImGuiCol_NavCursor, {});
        ImVec4 hint = t.mutedText;
        if (grouped) {
            if (opt.disabled) {
                hint.w *= .6f;
                skin.Color(ImGuiCol_TextDisabled, hint);
            }
            skin.Var(ImGuiStyleVar_FrameBorderSize, 0);
            skin.Var(
                ImGuiStyleVar_FramePadding,
                {paddingX * s, multilineHeight > 0 ? 2 * s : ImGui::GetStyle().FramePadding.y}
            );
            skin.Color(ImGuiCol_FrameBg, {});
        } else {
            auto padding = ImGui::GetStyle().FramePadding;
            padding.x += ImGui::GetStyle().FrameBorderSize;
            if (multilineHeight > 0)
                padding.y = (CurrentStyle().padding ? CurrentStyle().padding->y : textareaPaddingY) * s;
            skin.Var(ImGuiStyleVar_FramePadding, padding);
        }
        const float width = skin.Width(opt.width);
        if (multilineHeight > 0 && !grouped && !resize)
            multilineHeight = CurrentStyle().height.value_or(multilineHeight);
        const auto pos = ImGui::GetCursorScreenPos();
        const float extent = multilineHeight > 0 ? multilineHeight * s : ImGui::GetFrameHeight();
        const bool hovered = !opt.disabled && ImGui::IsWindowHovered() &&
                             ImGui::IsMouseHoveringRect(pos, {pos.x + width, pos.y + extent});
        const auto focusKey = ImGui::GetID("##editor-focused");
        const bool wasFocused = ImGui::GetStateStorage()->GetInt(focusKey, -1) == ImGui::GetFrameCount() - 1;
        const auto paint = CurrentStyle().Resolve(
            {.hovered = hovered,
             .pressed = hovered && ImGui::IsMouseDown(ImGuiMouseButton_Left),
             .focused = !opt.disabled && wasFocused,
             .disabled = opt.disabled,
             .invalid = opt.invalid}
        );
        StateOpacity opacity(paint);
        if (!grouped && paint.background)
            skin.Color(ImGuiCol_FrameBg, *paint.background);
        if (paint.foreground)
            skin.Color(ImGuiCol_Text, *paint.foreground);
        if (!grouped && paint.border)
            skin.Color(ImGuiCol_Border, *paint.border);
        ImGuiInputTextFlags inputFlags = ImGuiInputTextFlags_CallbackResize;
        if (selectAll)
            inputFlags |= ImGuiInputTextFlags_AutoSelectAll;
        if (opt.readOnly)
            inputFlags |= ImGuiInputTextFlags_ReadOnly;
        if (opt.password && multilineHeight == 0)
            inputFlags |= ImGuiInputTextFlags_Password;
        ImGui::BeginDisabled(opt.disabled);
        const auto corners = grouped || multilineHeight > 0 ? 0 : GroupCorners();
        if (corners) {
            const auto a = ImGui::GetCursorScreenPos();
            JoinedFrame(
                a, {a.x + width, a.y + ImGui::GetFrameHeight()}, t.metrics.radius * s, corners, t.inputFill,
                opt.invalid ? t.destructive : t.inputBorder, s
            );
            skin.Var(ImGuiStyleVar_FrameBorderSize, 0);
            skin.Color(ImGuiCol_FrameBg, {});
        }
        bool changed;
        ImVec2 end;
        if (multilineHeight > 0) {
            inputFlags |= ImGuiInputTextFlags_WordWrap;
            float height = multilineHeight * s;
            if (resize) {
                const auto pos = ImGui::GetCursorScreenPos();
                end = {pos.x + width, pos.y + height};
                BeginResizableFrame(skin, pos, end, opt.disabled);
                // Keep the grip outside the editor child so it cannot start a selection.
                height -= gripHeight * s;
            }
            changed = ImGui::InputTextMultiline(
                "##editor", value.data(), value.capacity() + 1, {width, height}, inputFlags, ResizeText,
                &value
            );
            MultilineHint(value, opt.placeholder, hint);
        } else {
            ImGui::SetNextItemWidth(width);
            changed = ImGui::InputTextWithHint(
                "##editor", opt.placeholder ? opt.placeholder : "", value.data(), value.capacity() + 1,
                inputFlags, ResizeText, &value
            );
        }
        if (!grouped) {
            const bool focused = ImGui::IsItemActive() || KeyboardFocusVisible();
            if (focused)
                ImGui::GetStateStorage()->SetInt(focusKey, ImGui::GetFrameCount());
            if (resize)
                EndResizableFrame(end, width, s, *resize, hint);
            EditorFocus(skin.style, opt.invalid, focused, corners);
        }
        ImGui::EndDisabled();
        return changed;
    }

    bool InlineEditor(std::string& value, const InputOptions& options, bool selectAll, float paddingX) {
        return Editor("query", value, options, 0, true, nullptr, selectAll, paddingX);
    }
} // namespace ImGida::Detail
