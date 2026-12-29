#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Empty.hpp>

#include <cmath>

namespace ImGida::Tests {
    void EmptyInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {420 * scale, 440 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        int actions = 0, links = 0;
        ImVec2 media{}, action{}, link{}, panel{}, size{};
        float minHeight = 360;
        auto center = [] {
            const auto a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
            return ImVec2{(a.x + b.x) / 2, (a.y + b.y) / 2};
        };
        const Content body = [&] {
            ThemeScope scope(theme, scale);
            Empty(
                "empty", "No projects", "Create a project\nto get started.",
                [&] {
                    actions += Button("create", "Create Project");
                    action = center();
                },
                [&] {
                    EmptyMedia(TestIcon);
                    Check(ImGui::GetItemRectSize().x == 32 * scale, "empty media scales once");
                    media = center();
                },
                {.outline = true,
                 .background = theme.neutral.resting.background,
                 .minHeight = minHeight,
                 .footer = [&] {
                     links += Button("learn", "Learn", {.variant = ButtonVariant::Link});
                     link = center();
                 }}
            );
            panel = center();
            size = ImGui::GetItemRectSize();
        };
        auto settle = [&] {
            for (int i = 0; i < 5; ++i)
                host.Frame(body);
        };
        settle();
        Check(size.y == minHeight * scale, "empty panel honors its minimum height");
        for (auto point : {media, action, link})
            Check(std::abs(point.x - panel.x) <= 1, "empty rows center independently");
        Check(std::abs((media.y + link.y) / 2 - panel.y) <= 1.5f, "empty content centers vertically");
        Check(std::abs(link.y - action.y - 48 * scale) <= 1, "empty footer follows the action row");
        host.Click(action, body);
        host.Click(link, body);
        Check(actions == 1 && links == 1, "empty actions and footer handle independent clicks");
        minHeight = 80;
        settle();
        Check(size.y > minHeight * scale && size.y < 360 * scale, "empty panel grows to fit its content");
        Check(std::abs(panel.y + size.y / 2 - link.y - 40 * scale) <= 2, "empty footer keeps bottom padding");
    }
} // namespace ImGida::Tests
