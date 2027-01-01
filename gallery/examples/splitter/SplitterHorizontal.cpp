#include <ImGida/Layout.hpp>
#include <ImGida/Splitter.hpp>
#include <ImGida/Typography.hpp>
#include <Lucide/ImGui/Inbox.hpp>
#include <Lucide/ImGui/FilePenLine.hpp>
#include "../../SplitterStyle.hpp"
#include "../../SidebarItem.hpp"

void SplitterHorizontal() {
    using namespace ImGida;
    const auto& theme = CurrentTheme();
    const SplitterStyle colors{theme.canvas.x < .5f};
    constexpr float initialWidth = 210, thickness = 8;
    static float width = initialWidth;
    static bool draft = false;
    const bool previous = draft;
    auto folders = [] {
        Stack({.gap = 2}, [] {
            if (SidebarItem("inbox", "Inbox", !draft, Lucide::ImGui::Inbox))
                draft = false;
            if (SidebarItem("drafts", "Drafts", draft, Lucide::ImGui::FilePenLine))
                draft = true;
        });
    };
    auto messages = [] {
        Stack({.gap = 4}, [] {
            Heading(draft ? "Drafts" : "Inbox", {.style = {.fontSize = 18}});
            Paragraph(
                draft ? "Write a new message." : "Your inbox is up to date.",
                {.style = {.foreground = CurrentTheme().mutedText}}
            );
        });
    };
    Card(
        "mail",
        [&] {
            (void)Splitter(
                "folders", width, folders, messages,
                {.height = 100,
                 .minFirst = 116,
                 .minSecond = 184,
                 .thickness = thickness,
                 .resetSize = initialWidth,
                 .style = colors.Divider({10, 17}),
                 .first = {.background = colors.sidebar,
                           .radius = theme.metrics.radius,
                           .corners = ImDrawFlags_RoundCornersLeft},
                 .second = {.resetScroll = [&] { return previous != draft; }}}
            );
        },
        {.padding = {1, 1},
         .style = {.background = colors.dark ? theme.canvas : theme.surface, .border = colors.rule}}
    );
}
