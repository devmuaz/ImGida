#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>
#include <ImGida/Window.hpp>

#include <algorithm>
#include <cmath>

namespace ImGida::Tests {
    namespace {
        Rect LastRect() {
            return {ImGui::GetItemRectMin(), ImGui::GetItemRectMax()};
        }

        void LinearLayouts(Host& host) {
            host.Frame([] {
                ThemeScope scope(LightTheme(), 1.5f);
                Rect first, second, nested, last;
                Row({.gap = 8}, [&] {
                    (void)Button("first", "First");
                    first = LastRect();
                    Stack({.gap = 6}, [&] {
                        Text("A");
                        second = LastRect();
                        Caption("B");
                        nested = LastRect();
                    });
                    Spacer(14);
                    last = LastRect();
                });
                Check(
                    first.min.y == second.min.y && second.min.x == first.max.x + 12,
                    "a nested stack consumes one row position with a scaled gap"
                );
                Check(
                    nested.min.x == second.min.x && nested.min.y == second.max.y + 9,
                    "stack controls share a left edge and a scaled gap"
                );
                Check(
                    last.min.x == std::max(second.max.x, nested.max.x) + 12 && last.Width() == 21,
                    "row resumes after nested stack and interprets a spacer horizontally"
                );
                Check(LastRect().max.y >= nested.max.y, "row reserves room for its tallest child");
            });

            int calls = 0;
            Rect cells[3];
            const Content wrap = [&] {
                Wrap("chips", {.gap = 8, .estimatedWidth = 50}, [&] {
                    ++calls;
                    for (auto& rect : cells) {
                        Spacer({230, 32});
                        rect = LastRect();
                    }
                });
            };
            host.Frame(wrap);
            host.Frame(wrap);
            Check(calls == 2, "measuring wrapped controls never replays the callback");
            Check(
                cells[0].min.y == cells[1].min.y && cells[1].min.x == cells[0].max.x + 8 &&
                    cells[2].min.x == cells[0].min.x && cells[2].min.y == cells[0].max.y + 8,
                "wrap uses previous measurements to start the next line"
            );

            const Content clipped = [&] {
                Wrap("longer", {.gap = 8, .estimatedWidth = 50}, [&] {
                    Spacer({500, 20});
                    cells[0] = LastRect();
                    Text("Wider than estimated", {.width = 180});
                    cells[1] = LastRect();
                });
            };
            host.Frame(clipped);
            host.Frame(clipped);
            Check(
                cells[1].Width() == 180 && cells[1].min.y > cells[0].max.y,
                "a width clipped by the previous estimate gets another line to measure"
            );
        }

        void ResponsiveLayouts(Host& host) {
            Rect cells[3];
            const Content grid = [&] {
                Grid("cards", {.columns = 2, .minWidth = 220, .gap = 10}, [&] {
                    Stack([&] {
                        Text("Title");
                        Caption("Subtitle");
                    });
                    cells[0] = LastRect();
                    Heading("Value");
                    cells[1] = LastRect();
                    Spacer({16, 24});
                    cells[2] = LastRect();
                });
            };
            host.Frame(grid);
            Check(
                cells[0].min.y == cells[1].min.y && cells[1].min.x > cells[0].max.x,
                "grid advances once per top-level child"
            );
            Check(
                cells[2].min.y == std::max(cells[0].max.y, cells[1].max.y) + 10,
                "grid starts the next row below the tallest cell"
            );

            int calls = 0;
            float widths[3]{};
            const auto cell = [&](int index) {
                return [&, index] {
                    ++calls;
                    widths[index] = ImGui::GetContentRegionAvail().x;
                    Text("Cell");
                    cells[index] = LastRect();
                };
            };
            const Content flex = [&] {
                Flex(
                    "profile",
                    {{.width = 96, .content = cell(0)},
                     {.grow = 1, .content = cell(1)},
                     {.grow = 2, .content = cell(2)}},
                    {.gap = 8, .minWidth = 80}
                );
            };
            host.Frame(flex);
            Check(
                calls == 3 && widths[0] == 96 && std::abs(widths[2] - widths[1] * 2) <= 2,
                "flex reserves a fixed slot and divides the remainder by weight"
            );

            host.io.DisplaySize.x = 320;
            host.Frame(grid);
            Check(
                cells[0].min.x == cells[1].min.x && cells[1].min.y > cells[0].max.y,
                "grid reduces the column count when the window narrows"
            );
            host.Frame(flex);
            Check(
                calls == 6 && cells[1].min.y > cells[0].max.y && cells[2].min.y > cells[1].max.y,
                "flex stacks its slots and still calls each exactly once"
            );
            host.io.DisplaySize.x = 600;
        }

        void TypographyAndLinks(Host& host) {
            host.Frame([] {
                Text("Name##literal");
                Check(
                    LastRect().Width() == ImGui::CalcTextSize("Name##literal").x,
                    "text displays the full label including ID markers"
                );
                Paragraph("This sentence wraps into several lines.", {.width = 80, .lineHeight = 20});
                Check(
                    LastRect().Width() == 80 && LastRect().Height() >= 40,
                    "paragraphs measure wrapped lines against the requested width"
                );
                Code("A long command should be clipped", {.width = 80, .wrap = false, .lineHeight = 20});
                Check(
                    LastRect().Width() == 80 && LastRect().Height() == 24,
                    "unwrapped code reserves the padded single line"
                );
                ThemeScope theme(LightTheme(), 2);
                int renders = 0;
                Heading("Scaled", {.render = [&](const RenderContext& c) {
                            ++renders;
                            Check(
                                c.component == Component::Heading && ImGui::GetFontSize() == 44,
                                "heading role and scale apply to a custom renderer"
                            );
                        }});
                Check(renders == 1, "a visible heading invokes its renderer once");
            });

            int activations = 0;
            Rect link;
            const Content show = [&] {
                if (Link("read", "Read more"))
                    ++activations;
                link = LastRect();
            };
            host.Frame(show);
            host.Click(link.Center(), show);
            Check(activations == 1, "a link activates once on pointer release");
            host.Key(ImGuiKey_Tab, show);
            host.Frame(show);
            host.Key(ImGuiKey_Space, show);
            Check(activations == 2, "a focused link activates from the keyboard");

            host.io.AddMousePosEvent(link.Center().x, link.Center().y);
            host.Frame([] {
                bool rendered = false;
                (void)Link(
                    "read", "Read more",
                    {.style = {.opacity = .9f, .hovered = {.opacity = .6f}},
                     .render = [&](const RenderContext& c) {
                         rendered = true;
                         Check(
                             c.hovered && ImGui::GetStyle().Alpha == .6f,
                             "hover replaces resting link opacity"
                         );
                     }}
                );
                Check(rendered, "hovered link paints with its custom renderer");
            });
        }

        void NestedTypography(Host& host) {
            ImGui::GetStyle().FontScaleDpi = 2;
            host.Frame([] {
                auto base = LightTheme();
                base.typography.body.size = 14;
                ThemeScope scope(base, 2);
                Stack([] {
                    Check(ImGui::GetFontSize() == 28, "body size uses the active scale once");
                    {
                        auto alt = DarkTheme();
                        alt.typography.body.size = 18;
                        alt.typography.heading.size = 24;
                        alt.components[Component::Caption].fontSize = 10;
                        ThemeScope nested(alt, 1.5f);
                        int calls = 0;
                        const auto expect = [&](float size) {
                            return [&, size](const RenderContext& context) {
                                ++calls;
                                Check(
                                    context.scale == 1.5f && ImGui::GetFontSize() == size,
                                    "nested typography honors theme, component and instance sizes"
                                );
                            };
                        };
                        Text("Body", {.render = expect(27)});
                        Heading("Heading", {.render = expect(36)});
                        Caption("Caption", {.render = expect(15)});
                        Heading("Override", {.style = {.fontSize = 20}, .render = expect(30)});
                        Check(calls == 4, "all nested renderers received their chosen font size");
                    }
                    Check(
                        CurrentScale() == 2 && ImGui::GetFontSize() == 28,
                        "nested theme restores font and scale"
                    );
                });
            });
            ImGui::GetStyle().FontScaleDpi = 1;
        }

        void TitleControls(Host& host, const Theme& theme, float scale, ImGuiDir side) {
            const auto originalSide = ImGui::GetStyle().WindowMenuButtonPosition;
            ImGui::GetStyle().WindowMenuButtonPosition = side;
            ImGui::GetStyle().FontScaleDpi = scale;
            bool open = true;
            int calls = 0;
            const auto body = [&] {
                ThemeScope scope(theme, scale);
                const float fontSize = ImGui::GetFontSize();
                const auto padding = ImGui::GetStyle().FramePadding;
                Window(
                    side == ImGuiDir_Left ? "left-title" : "right-title",
                    [&] {
                        ++calls;
                        Check(
                            ImGui::GetFontSize() == fontSize && ImGui::GetStyle().FramePadding.y == padding.y,
                            "title target sizing stays local to the header"
                        );
                        Text("Contents");
                    },
                    {.title = "Inspector",
                     .size = {232, 156},
                     .position = Vec2{24, 24},
                     .open = &open,
                     .saveState = false}
                );
            };
            const Vec2 arrow{(side == ImGuiDir_Left ? 45.f : 205.f) * scale, 44 * scale};
            const Vec2 close{235 * scale, 44 * scale};
            auto hasInk = [&](Vec2 target, Color color) {
                const auto ink = ImGui::GetColorU32(color);
                for (const auto* list : ImGui::GetDrawData()->CmdLists)
                    for (const auto& v : list->VtxBuffer)
                        if (v.col == ink && std::abs(v.pos.x - target.x) <= 13 * scale &&
                            std::abs(v.pos.y - target.y) <= 13 * scale)
                            return true;
                return false;
            };
            host.Frame(body);
            host.io.AddMousePosEvent(arrow.x, arrow.y);
            host.Frame(body);
            Check(hasInk(arrow, theme.neutral.hovered), "collapse action uses the theme hover fill");
            host.Click(arrow, body);
            calls = 0;
            host.io.AddMousePosEvent(close.x, close.y);
            host.Frame(body);
            Check(open && !calls, "collapsing hides the body and keeps the title bar open");
            Check(hasInk(close, theme.neutral.hovered), "collapsed close action stays styled");
            host.Click(arrow, body);
            host.Frame(body);
            Check(calls == 1, "expanding restores the window contents once");
            host.Click(close, body);
            Check(!open, "title close action clears the host flag");
            ImGui::GetStyle().WindowMenuButtonPosition = originalSide;
            ImGui::GetStyle().FontScaleDpi = 1;
        }

        void Surfaces(Host& host) {
            int calls = 0;
            const Content content = [&] {
                ++calls;
                Text("Body");
            };
            const Content show = [&] {
                Stack({.gap = 10}, [&] {
                    Container("inner", content, {.width = 210, .height = 44, .gap = 2});
                    const auto box = LastRect();
                    Check(box.Width() == 210 && box.Height() == 44, "a container honors explicit dimensions");
                    Card("card", content);
                    Check(LastRect().min.y == box.max.y + 10, "container spacing stays inside the container");
                    Panel("panel", content);
                    ChildWindow("child", content, {.size = {180, 64}, .border = true});
                    ScrollArea("scroll", content, {.height = 80});
                    Check(LastRect().Height() == 80, "scroll viewport reserves its specified height");
                });
            };
            host.Frame(show);
            calls = 0;
            host.Frame(show);
            Check(calls == 5, "visible surfaces submit their contents once");

            bool open = false;
            ImGuiID key = 0;
            const auto window = [&](std::string_view title) {
                host.Frame([&] {
                    Window(
                        "editor",
                        [&] {
                            ++calls;
                            const auto id = ImGui::GetID("inside");
                            Check(!key || key == id, "changing a title preserves window identity");
                            key = id;
                        },
                        {.title = title, .size = {240, 160}, .open = &open, .saveState = false}
                    );
                });
            };
            window("Closed");
            Check(calls == 5, "closed windows skip their contents");
            open = true;
            window("Draft");
            window("Edited");
            Check(calls == 7, "an open window submits once per frame");
        }
    } // namespace

    void LayoutInteractions() {
        Host host;
        LinearLayouts(host);
        ResponsiveLayouts(host);
        TypographyAndLinks(host);
        NestedTypography(host);
        Surfaces(host);
        TitleControls(host, LightTheme(), 1, ImGuiDir_Left);
        TitleControls(host, DarkTheme(), 2, ImGuiDir_Right);
    }
} // namespace ImGida::Tests
