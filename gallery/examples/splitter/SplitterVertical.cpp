#include <ImGida/Layout.hpp>
#include <ImGida/Splitter.hpp>
#include <ImGida/Textarea.hpp>
#include <ImGida/Typography.hpp>
#include "../../SplitterStyle.hpp"

void SplitterVertical() {
    using namespace ImGida;
    const auto& theme = CurrentTheme();
    const SplitterStyle colors{theme.canvas.x < .5f};
    static float height = 104;
    static std::string notes = "Today we shipped the new theme.";
    constexpr Padding inset{14, 12};
    auto editor = [=] {
        (void)Textarea("notes", notes, {}, height - 2 * inset.y);
    };
    auto preview = [] {
        Stack({.gap = 4}, [] {
            Caption("Preview");
            Paragraph(notes);
        });
    };
    Card(
        "notes",
        [&] {
            (void)Splitter(
                "editor", height, editor, preview,
                {.orientation = Orientation::Vertical,
                 .height = 204,
                 .minFirst = 76,
                 .minSecond = 72,
                 .resetSize = 104,
                 .style = colors.Divider(inset)}
            );
        },
        {.padding = {0, 0},
         .style = {.background = colors.dark ? theme.canvas : theme.surface, .border = colors.rule}}
    );
}
