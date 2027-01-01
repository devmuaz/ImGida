#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Alert.hpp>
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
                const auto available = ImGui::GetContentRegionAvail();
                Check(
                    AvailableWidth() == available.x / 1.5f && AvailableHeight() == available.y / 1.5f,
                    "available space is measured in logical pixels"
                );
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

        void CenteredFlex(Host& host) {
            Rect alert{}, button{};
            int calls = 0;
            const char* message = "Ready";
            const Content body = [&] {
                const auto status = [&] {
                    ++calls;
                    Alert("status", message, "");
                    alert = LastRect();
                };
                const auto close = [&] {
                    ++calls;
                    (void)Button("close", "Close");
                    button = LastRect();
                };
                Flex(
                    "footer", {{.content = status}, {.width = 80, .content = close}},
                    {.gap = 12, .minWidth = 180, .centerVertically = true}
                );
            };
            const auto settle = [&] {
                for (int i = 0; i < 6; ++i) {
                    calls = 0;
                    host.Frame(body);
                    Check(calls == 2, "centering calls each slot once");
                }
                Check(
                    std::abs(alert.Center().y - button.Center().y) <= .5f,
                    "a button is vertically centered beside a status message"
                );
            };
            settle();
            const auto initial = button.min.y;
            message = "First line\nSecond line\nThird line";
            settle();
            Check(button.min.y > initial, "a taller neighbor moves the button down");
            message = "Ready";
            settle();
            Check(button.min.y == initial, "the centered row shrinks back to its original height");
            host.io.DisplaySize.x = 240;
            host.Frame(body);
            Check(button.min.y == alert.max.y + 12, "stacked slots get the configured gap only");
            host.io.DisplaySize.x = 600;
        }

        void TypographyAndLinks(Host& host) {
            host.Frame([] {
                auto palette = LightTheme();
                palette.typography.body.size = 14;
                ThemeScope theme(palette, 1.5f);
                int calls = 0;
                const TypographyOptions options{.style = {.padding = Padding{4, 2}, .fontSize = 16},
                                                .render = [&](const RenderContext&) { ++calls; }};
                const float width = TextWidth("Value##literal", options);
                Check(calls == 0 && TextWidth("Value", {.width = 90}) == 90, "text measurement is passive");
                Text("Value##literal", options);
                Check(
                    calls == 1 && std::abs(LastRect().Width() - width * 1.5f) <= 1,
                    "text width matches scaled literal labels including padding"
                );
                const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                const int start = vertices.Size;
                Property("Load", "25%", {.style = {.width = 210}});
                const auto row = LastRect();
                Check(row.Width() == 315 && row.Height() == 30, "a short property uses one scaled line");
                float labelRight = row.min.x, valueLeft = row.max.x;
                for (int i = start; i < vertices.Size; ++i) {
                    const auto& v = vertices[i];
                    if (v.col == ImGui::GetColorU32(LightTheme().mutedText))
                        labelRight = std::max(labelRight, v.pos.x);
                    if (v.col == ImGui::GetColorU32(LightTheme().text))
                        valueLeft = std::min(valueLeft, v.pos.x);
                }
                Check(
                    labelRight > row.min.x && valueLeft < row.max.x && labelRight < row.Center().x &&
                        valueLeft > row.Center().x,
                    "the label and value occupy opposite edges"
                );
                Property("Load", "25%", {.stacked = true});
                Check(LastRect().Height() == 60, "a forced stack puts the label above its value");
                Property("Memory usage", "12345678901234567890", {.style = {.width = 80}});
                Check(
                    LastRect().Height() > 60 && LastRect().Width() == 120,
                    "narrow properties wrap long values"
                );
            });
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

        void ScrollTargets(Host& host) {
            bool reveal = true, reset = false;
            float scroll = 0, center = 0;
            const Content body = [&] {
                ScrollArea(
                    "results",
                    [&] {
                        scroll = ImGui::GetScrollY();
                        ImGui::Dummy({8, 160});
                        ImGui::Dummy({8, 16});
                        center = LastRect().Center().y - ImGui::GetWindowPos().y;
                        if (reveal)
                            ScrollToItem();
                        ImGui::Dummy({8, 160});
                    },
                    {.height = 80, .resetScroll = reset}
                );
            };
            host.Frame(body);
            reveal = false;
            host.Frame(body);
            Check(scroll > 0 && center == 40, "scroll area reveals the requested item in the center");
            reset = true;
            host.Frame(body);
            Check(scroll == 0, "scroll area resets before submitting new results");
        }

        void WorkArea(Host& host) {
            const auto original = host.io.DisplaySize;
            int calls = 0, shortcuts = 0;
            const auto frame = [&] {
                Workspace("test", [&] {
                    shortcuts += WorkspaceShortcut(ImGuiKey_Slash);
                    const auto* viewport = ImGui::GetMainViewport();
                    const auto origin = ImGui::GetCursorScreenPos();
                    const auto extent = ImGui::GetContentRegionAvail();
                    Check(
                        origin.x == viewport->WorkPos.x && origin.y == viewport->WorkPos.y,
                        "workspace starts at the work area"
                    );
                    Check(
                        extent.x == viewport->WorkSize.x && extent.y == viewport->WorkSize.y,
                        "workspace fills the work area without padding"
                    );
                    ++calls;
                });
            };
            host.Frame(frame);
            host.io.DisplaySize = {410, 325};
            host.Frame(frame);
            Check(calls == 2, "workspace follows viewport resizing");
            host.io.DisplaySize = original;
            host.Key(ImGuiKey_Slash, frame);
            Check(shortcuts == 1, "workspace routes an idle shortcut");
            const auto popup = [&] {
                ImGui::OpenPopup("block");
                if (ImGui::BeginPopup("block"))
                    ImGui::EndPopup();
                frame();
            };
            host.Frame(popup);
            host.Key(ImGuiKey_Slash, popup);
            Check(shortcuts == 1, "workspace leaves shortcuts to open popups");
        }

        void MinimumSurfaceHeight(Host& host) {
            float contentHeight = 20;
            float height = 0;
            const Content frame = [&] {
                ThemeScope scope(LightTheme(), 1.5f);
                Container("summary", [&] { Spacer(contentHeight); }, {.padding = {.y = 6}, .minHeight = 32});
                height = LastRect().Height();
            };
            host.Frame(frame);
            Check(height == 48, "an auto-height container reserves its padded minimum on first use");
            host.Frame(frame);
            Check(height == 48, "the first measurement does not shift a single row");
            contentHeight = 46;
            host.Frame(frame);
            host.Frame(frame);
            Check(height == 87, "wrapped content expands past the minimum");
            contentHeight = 10;
            host.Frame(frame);
            host.Frame(frame);
            Check(height == 48, "the container shrinks back to its minimum");
            host.Frame([] {
                Container("fixed", [] {}, {.height = 24, .minHeight = 32});
                Check(LastRect().Height() == 24, "a fixed height takes precedence over the minimum");
            });
        }

        void CenteredSurfaces(Host& host) {
            const auto original = host.io.DisplaySize;
            float height = 60, scale = 1.5f, minimum = 0;
            int calls = 0;
            Rect bounds;
            float scroll = 0, offset = 0;
            bool scrollToEnd = false, parentScrolls = false;
            const auto show = [&] {
                ThemeScope scope(LightTheme(), scale);
                const auto origin = ImGui::GetCursorScreenPos();
                const auto room = ImGui::GetContentRegionAvail();
                const float margin = 12 * scale;
                const int before = calls;
                Card(
                    "center",
                    [&] {
                        ++calls;
                        scroll = ImGui::GetScrollMaxY();
                        offset = ImGui::GetScrollY();
                        Spacer(height);
                        if (scrollToEnd)
                            ImGui::SetScrollY(scroll);
                    },
                    {.width = 300, .padding = {10, 10}, .centered = true, .margin = 12, .minHeight = minimum}
                );
                bounds = LastRect();
                parentScrolls = ImGui::GetScrollMaxX() > 0 || ImGui::GetScrollMaxY() > 0;
                Check(calls == before + 1, "centered surfaces measure without replaying content");
                Check(
                    std::abs(bounds.min.x + bounds.max.x - 2 * origin.x - room.x) <= 2 &&
                        std::abs(bounds.min.y + bounds.max.y - 2 * origin.y - room.y) <= 2,
                    "centered card stays centered during measurement and updates"
                );
                Check(
                    bounds.Width() == std::floor(std::min(300 * scale, room.x - 2 * margin)) &&
                        bounds.Height() <= room.y - 2 * margin,
                    "centered card respects scaled margins"
                );
            };
            const auto settle = [&] {
                // Parent scroll ranges are based on the previous frame, even across resizes.
                host.Frame(show);
                host.Frame(show);
                Check(!parentScrolls, "a centered card never scrolls the parent");
                const auto settled = bounds;
                host.Frame(show);
                Check(
                    bounds.min.y == settled.min.y && bounds.max.y == settled.max.y &&
                        bounds.min.x == settled.min.x && bounds.max.x == settled.max.x,
                    "centered bounds settle after measuring content"
                );
            };
            host.io.DisplaySize = {337, 263};
            settle();
            Check(bounds.Height() == 120 && scroll == 0, "centered card fits short content");
            minimum = 96;
            settle();
            Check(bounds.Height() == 144, "a centered card honors its scaled minimum");
            minimum = 0;
            host.io.DisplaySize = original;
            height = 2000;
            scrollToEnd = true;
            settle();
            Check(scroll > 0 && offset == scroll, "overflow scrolls within the centered surface");
            scrollToEnd = false;
            height = 60;
            settle();
            Check(
                bounds.Height() == 120 && scroll == 0 && offset == 0,
                "shrinking content recenters and discards the old scroll offset"
            );
            scale = 2;
            host.io.DisplaySize = {321, 223};
            settle();
            Check(bounds.Height() == 159 && scroll > 0, "a DPI change constrains the centered card");
            host.io.DisplaySize = original;
            settle();
            Check(bounds.Height() == 160 && scroll == 0, "a taller viewport restores the natural height");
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
            const auto window = [&](std::string_view title, bool native = false) {
                host.Frame([&] {
                    Window(
                        "editor",
                        [&] {
                            ++calls;
                            const auto id = ImGui::GetID("inside");
                            Check(!key || key == id, "changing a title preserves window identity");
                            key = id;
                            if (native)
                                Check(
                                    ImGui::GetColorU32(ImGuiCol_TitleBgActive) ==
                                        ImGui::GetColorU32(ImGuiCol_WindowBg),
                                    "native tab captions use the window background"
                                );
                        },
                        {.title = title,
                         .size = {240, 160},
                         .open = &open,
                         .saveState = false,
                         .nativeTitleBar = native}
                    );
                });
            };
            window("Closed");
            Check(calls == 5, "closed windows skip their contents");
            open = true;
            window("Draft");
            window("Edited");
            window("Docked", true);
            Check(calls == 8, "an open window submits once per frame");
        }
    } // namespace

    void LayoutInteractions() {
        Host host;
        LinearLayouts(host);
        ResponsiveLayouts(host);
        CenteredFlex(host);
        TypographyAndLinks(host);
        NestedTypography(host);
        Surfaces(host);
        MinimumSurfaceHeight(host);
        CenteredSurfaces(host);
        ScrollTargets(host);
        TitleControls(host, LightTheme(), 1, ImGuiDir_Left);
        TitleControls(host, DarkTheme(), 2, ImGuiDir_Right);
        WorkArea(host);
    }
} // namespace ImGida::Tests
