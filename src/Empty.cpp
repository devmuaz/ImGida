#include <ImGida/Empty.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Primitives.hpp"
#include <algorithm>

namespace ImGida {
    void EmptyMedia(Icon icon, EmptyMediaVariant variant) {
        ComponentScope componentScope(Component::Empty);
        if (!icon)
            return;
        const auto [t, s] = Detail::ThemeSelection::Current();
        ImGui::Dummy({32 * s, 32 * s});
        if (!ImGui::IsItemVisible())
            return;
        auto& draw = *ImGui::GetWindowDrawList();
        const auto a = ImGui::GetItemRectMin();
        const auto colors = variant == EmptyMediaVariant::Destructive
                                ? Detail::VariantColors(t, ButtonVariant::Destructive).resting
                                : ColorPair{t.neutral.resting.background, t.text};
        draw.AddRectFilled(
            a, ImGui::GetItemRectMax(), ImGui::GetColorU32(colors.background), t.metrics.radius * s
        );
        icon(draw, {a.x + 16 * s, a.y + 16 * s}, 16 * s, ImGui::GetColorU32(colors.foreground));
    }

    void Empty(
        std::string_view id,
        std::string_view title,
        std::string_view description,
        const Content& actions,
        const Content& media,
        const EmptyOptions& options
    ) {
        ComponentScope componentScope(Component::Empty, options.style);
        const auto [t, s] = Detail::ThemeSelection::Current();
        constexpr float padding = 24, radius = 14;
        const float minimum =
            options.fillHeight ? std::max(options.minHeight, AvailableHeight()) : options.minHeight;
        auto body = [&] {
            ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, 16 * s);
            Detail::CenterSlot("media", media);
            auto centered = [&](std::string_view text, ImVec4 color, float lineHeight) {
                if (text.empty())
                    return;
                const float width = ImGui::GetContentRegionAvail().x;
                auto size = Detail::TextBlock(
                    text, width, ImGui::GetFontSize() * lineHeight, true, ImGui::GetCursorScreenPos(),
                    ImGui::GetColorU32(color), true
                );
                ImGui::Dummy({width, size.y});
            };
            {
                Detail::FontScope face(t.mediumFont);
                ImGui::PushStyleVarY(ImGuiStyleVar_ItemSpacing, description.empty() ? 16 * s : 8 * s);
                centered(title, t.text, 20.f / 14);
                ImGui::PopStyleVar();
            }
            centered(description, t.mutedText, 1.625f);
            Detail::CenterSlot("actions", actions);
            Detail::CenterSlot("footer", options.footer);
            ImGui::PopStyleVar();
        };
        Detail::Panel(
            id, options.background, false, {padding, padding},
            [&] {
                const float innerHeight = (minimum - 2 * padding) * s;
                if (innerHeight > 0)
                    Detail::CenterSlot("body", body, innerHeight);
                else
                    body();
            },
            0, radius, minimum
        );
        if (options.outline && ImGui::IsItemVisible())
            Detail::DashedRect(
                *ImGui::GetWindowDrawList(), ImGui::GetItemRectMin(), ImGui::GetItemRectMax(), radius * s,
                ImGui::GetColorU32(t.border), s
            );
    }
} // namespace ImGida
