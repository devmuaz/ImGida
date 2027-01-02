#include <ImGida/Input.hpp>
#include <ImGida/Theme.hpp>
#include "detail/TextEditor.hpp"
#include <algorithm>

namespace ImGida {
    bool Input(std::string_view id, std::string& value, const InputOptions& opt) {
        ComponentScope componentScope(Component::Input, opt.style);
        return Detail::Editor(id, value, opt, 0, false);
    }

    bool Input(std::string_view id, std::span<char> buffer, const InputOptions& opt) {
        if (std::find(buffer.begin(), buffer.end(), '\0') == buffer.end())
            return false;
        ComponentScope componentScope(Component::Input, opt.style);
        return Detail::Editor(id, buffer, opt, 0, false);
    }

    bool FileInput(std::string_view id, std::string_view filename, const FileInputOptions& opt) {
        ComponentScope componentScope(Component::Input, opt.style);
        Detail::Skin skin(id);
        skin.Surface();
        const auto& [t, s] = skin.style;
        skin.Color(ImGuiCol_NavCursor, {});
        skin.Var(ImGuiStyleVar_DisabledAlpha, .5f);
        ImGui::BeginDisabled(opt.disabled);
        const bool clicked = ImGui::InvisibleButton(
            "##file", {skin.Width(opt.width), ImGui::GetFrameHeight()}, ImGuiButtonFlags_EnableNav
        );
        if (ImGui::IsItemVisible()) {
            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            auto* draw = ImGui::GetWindowDrawList();
            const float radius = t.metrics.radius * s;
            const auto fill = ImGui::IsItemActive() ? t.neutral.pressed
                              : opt.disabled || ImGui::IsItemHovered(ImGuiHoveredFlags_NoNavOverride)
                                  ? t.neutral.resting.background
                                  : t.inputFill;
            draw->AddRectFilled(a, b, ImGui::GetColorU32(fill), radius);
            draw->AddRect(
                a, b, ImGui::GetColorU32(opt.invalid ? t.destructive : t.inputBorder), radius, 0, s
            );
            Detail::EditorFocus(skin.style, opt.invalid, Detail::KeyboardFocusVisible());

            float x = a.x + 10 * s;
            const float end = b.x - 10 * s;
            auto part = [&](std::string_view text) {
                Detail::Label label(text);
                const auto fitted = label.Fit(std::max(0.f, end - x));
                fitted.Draw(
                    {x, (a.y + b.y - ImGui::GetFontSize()) / 2}, {a.x, a.y, b.x, b.y},
                    ImGui::GetColorU32(t.text)
                );
                if (fitted.truncated)
                    label.ShowTooltip();
                x += fitted.width + 4 * s;
            };
            {
                Detail::FontScope face(t.mediumFont);
                part(opt.buttonText);
            }
            part(filename.empty() ? opt.placeholder : filename);
        }
        ImGui::EndDisabled();
        return clicked;
    }
} // namespace ImGida
