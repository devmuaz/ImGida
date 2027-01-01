#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Empty.hpp>
#include <ImGida/Layout.hpp>

#include <cmath>

namespace ImGida::Tests {
    void EmptyInteractions(float scale) {
        Host host;
        host.io.DisplaySize = {420 * scale, 440 * scale};
        ImGui::GetStyle().FontSizeBase = 14;
        ImGui::GetStyle().FontScaleDpi = scale;
        const auto& theme = scale == 1.5f ? DarkTheme() : LightTheme();
        host.Frame([&] {
            ThemeScope scope(theme, scale);
            const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
            const auto checkMedia = [&](EmptyMediaVariant variant, ImVec4 background, ImVec4 foreground) {
                const int first = vertices.Size;
                EmptyMedia(TestIcon, variant);
                const auto tile = ImGui::GetItemRectSize();
                Check(tile.x == 32 * scale && tile.y == tile.x, "empty media variants share the same size");
                bool fill = false, glyph = false;
                for (int i = first; i < vertices.Size; ++i) {
                    fill |= vertices[i].col == ImGui::GetColorU32(background);
                    glyph |= vertices[i].col == ImGui::GetColorU32(foreground);
                }
                Check(fill && glyph, "empty media uses the theme colors for both tile and icon");
            };
            checkMedia(EmptyMediaVariant::Default, theme.neutral.resting.background, theme.text);
            ImVec4 tint = theme.destructive;
            tint.w = theme.destructiveOpacity;
            checkMedia(EmptyMediaVariant::Destructive, tint, theme.destructive);
        });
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

        // A single description line ends at a fractional height with a 14 px font.
        const Content noResults = [&] {
            ThemeScope scope(theme, scale);
            Empty(
                "results", "No matches", "Try a different name.", {},
                [&] {
                    EmptyMedia(TestIcon);
                    media = center();
                },
                {.minHeight = minHeight}
            );
        };
        auto settledY = [&](float height) {
            minHeight = height;
            for (int i = 0; i < 5; ++i)
                host.Frame(noResults);
            const float y = media.y;
            for (int i = 0; i < 6; ++i) {
                host.Frame(noResults);
                Check(media.y == y, "empty content stays still across idle frames");
            }
            return y;
        };
        const float tallY = settledY(390);
        Check(std::abs(tallY - settledY(310) - 40 * scale) <= 1, "empty content recenters after resizing");

        host.Frame([&] {
            ThemeScope scope(theme, scale);
            Spacer(40);
            const float height = ImGui::GetContentRegionAvail().y;
            Empty("remaining", "No matches", {}, {}, {}, {.fillHeight = true});
            Check(
                std::abs(ImGui::GetItemRectSize().y - height) <= 1,
                "empty state fills the space below other controls"
            );
        });

        // A previously tall result can bring up a scrollbar. Make the new text fit on one
        // line only when the scrollbar is absent, with room for exactly one line vertically.
        constexpr auto message = "Try a different name, version, or path.";
        bool tall = true;
        const Content wrapped = [&] {
            ThemeScope scope(theme, scale);
            const float width = ImGui::CalcTextSize(message).x / scale + 50;
            ScrollArea(
                "list",
                [&] {
                    Empty("matches", "", tall ? "One\nTwo\nThree" : message, {}, {}, {.fillHeight = true});
                    size = ImGui::GetItemRectSize();
                },
                {.width = width, .height = 80}
            );
        };
        host.Frame(wrapped);
        tall = false;
        for (int i = 0; i < 9; ++i)
            host.Frame(wrapped);
        const auto stable = size;
        for (int i = 0; i < 6; ++i) {
            host.Frame(wrapped);
            Check(
                size.x == stable.x && size.y == stable.y, "wrapped empty panel and scrollbar settle together"
            );
        }
    }
} // namespace ImGida::Tests
