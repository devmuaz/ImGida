#include <ImGida/Kbd.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Icons.hpp"
#include "detail/Primitives.hpp"
#include <algorithm>
#include <cmath>

namespace ImGida {
    namespace {
        // Geist and many host fonts omit keyboard symbols. Keep common keys legible
        // without requiring the host to install a symbol font.
        bool Symbol(std::string_view key) {
            return key == "⌘" || key == "⇧" || key == "⌥" || key == "⌃" || key == "↵" || key == "⌫";
        }

        void DrawSymbol(ImDrawList& draw, ImVec2 center, std::string_view key, float s, ImVec4 color) {
            const ImU32 ink = ImGui::GetColorU32(color);
            const auto [x, y] = center;
            if (key == "⌘")
                Detail::Icons::CommandKey(draw, center, 12 * s, ink);
            else if (key == "↵")
                Detail::Icons::ReturnKey(draw, center, 16 * s, ink);
            else if (key == "⌃") {
                const ImVec2 points[] = {{x - 3.5f * s, y}, {x, y - 3.5f * s}, {x + 3.5f * s, y}};
                draw.AddPolyline(points, 3, ink, 0, 1.3f * s);
            } else if (key == "⌥") {
                const ImVec2 points[] = {{x - 5 * s, y - 4 * s},
                                         {x - 2 * s, y - 4 * s},
                                         {x + 2 * s, y + 4 * s},
                                         {x + 5 * s, y + 4 * s}};
                draw.AddPolyline(points, 4, ink, 0, s);
                draw.AddLine({x + s, y - 4 * s}, {x + 5 * s, y - 4 * s}, ink, s);
            } else {
                Detail::Shortcut(draw, {x + Detail::ShortcutWidth(key) / 2, y}, key, color);
            }
        }
    } // namespace

    ImVec2 Detail::Keycaps(
        ImDrawList* draw,
        ImVec2 pos,
        std::span<const std::string_view> keys,
        const KbdGroupOptions& options
    ) {
        if (keys.empty())
            return {};
        const auto [theme, s] = ThemeSelection::Current();
        const auto colors =
            options.colors.value_or(ColorPair{theme.neutral.resting.background, theme.mutedText});
        const auto sep = options.separator;
        const float gap = std::max(0.f, options.gap) * s;
        const float height = 20 * s;
        const float center = pos.y + height / 2;
        float width = 0;
        for (auto key : keys) {
            if (key.empty())
                continue;
            if (width > 0) {
                width += gap;
                if (!sep.empty()) {
                    const auto size = ImGui::CalcTextSize(sep.data(), sep.data() + sep.size());
                    if (draw)
                        draw->AddText(
                            {pos.x + width, center - size.y / 2}, ImGui::GetColorU32(theme.text), sep.data(),
                            sep.data() + sep.size()
                        );
                    width += size.x + gap;
                }
            }
            const bool symbol = Symbol(key);
            FontScope face(symbol ? nullptr : theme.mediumFont, symbol ? 0 : 12);
            const float text = symbol ? 0 : ImGui::CalcTextSize(key.data(), key.data() + key.size()).x;
            const float w = std::max(height, std::ceil(text + 8 * s));
            if (draw) {
                const float x = pos.x + width;
                draw->AddRectFilled(
                    {x, pos.y}, {x + w, pos.y + height}, ImGui::GetColorU32(colors.background), 5 * s
                );
                if (symbol)
                    DrawSymbol(*draw, {x + w / 2, center}, key, s, colors.foreground);
                else
                    draw->AddText(
                        {x + (w - text) / 2, center - ImGui::GetFontSize() / 2},
                        ImGui::GetColorU32(colors.foreground), key.data(), key.data() + key.size()
                    );
            }
            width += w;
        }
        return {width, width > 0 ? height : 0};
    }

    void KbdGroup(std::span<const std::string_view> keys, const KbdGroupOptions& options) {
        ComponentScope componentScope(Component::Kbd, options.style);
        const auto size =
            Detail::Keycaps(ImGui::GetWindowDrawList(), ImGui::GetCursorScreenPos(), keys, options);
        if (size.x > 0)
            ImGui::Dummy(size);
    }

    void Kbd(std::string_view key) {
        ComponentScope componentScope(Component::Kbd);
        KbdGroup({key});
    }

    float KbdWidth(std::string_view key) {
        return KbdGroupWidth({&key, 1});
    }

    float KbdGroupWidth(std::span<const std::string_view> keys, const KbdGroupOptions& options) {
        return Detail::Keycaps(nullptr, {}, keys, options).x / Detail::ThemeSelection::Current().scale;
    }
} // namespace ImGida
