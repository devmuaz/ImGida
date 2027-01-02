#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Helpers.hpp"
#include "support/Host.hpp"

#include <ImGida/Button.hpp>
#include <ImGida/Disclosure.hpp>
#include <ImGida/Feedback.hpp>
#include <ImGida/Forms.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/InputGroup.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Navigation.hpp>
#include <ImGida/Splitter.hpp>

#include <cmath>

namespace ImGida::Tests {
    namespace {
        void Navigation() {
            Host host;
            int hits = 0;
            ImVec2 point{};
            bool disabled = true;
            const Content body = [&] {
                Sidebar(
                    "sidebar",
                    [&] {
                        NavigationGroup("Account", [&] {
                            hits += NavigationItem("profile", "Profile", false, {.disabled = disabled});
                            point = Rect{ImGui::GetItemRectMin(), ImGui::GetItemRectMax()}.Center();
                        });
                    },
                    {.height = 200}
                );
            };
            host.Frame(body);
            host.Click(point, body);
            Check(hits == 0, "disabled navigation item ignores activation");
            disabled = false;
            host.Click(point, body);
            Check(hits == 1, "navigation item activates once");
            host.Key(ImGuiKey_Tab, body);
            host.Key(ImGuiKey_Space, body);
            Check(hits == 2, "navigation item supports keyboard activation");
        }

        void NavigationMotion() {
            Host host;
            constexpr auto idle = Color::Hex("#223344"), active = Color::Hex("#6688AA");
            bool selected = false;
            ImU32 fill = 0;
            const Content body = [&] {
                const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                const int start = vertices.Size;
                (void)NavigationItem(
                    "inbox", "Inbox", selected,
                    {.icon =
                         [](ImDrawList&, ImVec2, float, ImU32 color) {
                             Check(
                                 color == ImGui::GetColorU32(Color::Hex("#ABCDEF")), "independent icon tint"
                             );
                         },
                     .iconColor = Color::Hex("#ABCDEF"),
                     .style = {.background = idle, .selected = {.background = active}}}
                );
                for (int i = start; i < vertices.Size; ++i) {
                    if ((vertices[i].col & IM_COL32_A_MASK) == IM_COL32_A_MASK) {
                        fill = vertices[i].col;
                        break;
                    }
                }
            };
            host.Frame(body);
            const auto resting = fill;
            selected = true;
            host.Frame(body);
            const auto transition = fill;
            for (int i = 0; i < 10; ++i)
                host.Frame(body);
            Check(
                resting == ImGui::GetColorU32(idle) && fill == ImGui::GetColorU32(active),
                "custom navigation colors match both endpoints"
            );
            Check(transition != resting && transition != fill, "custom selection animates between fills");
        }

        void Search() {
            Host host;
            std::string query;
            int edits = 0;
            int submissions = 0;
            ImVec2 clear{};
            const auto submit = [&] {
                ++submissions;
            };
            const Content body = [&] {
                const bool invalid = query == "ab";
                edits += SearchField("search", query, {.width = 240, .invalid = invalid, .onSubmit = submit});
                bool errorBorder = false;
                for (const auto& vertex : ImGui::GetWindowDrawList()->VtxBuffer)
                    if (vertex.col == ImGui::GetColorU32(CurrentTheme().destructive))
                        errorBorder = true;
                Check(errorBorder == invalid, "search reports validation without changing the query");
                const auto end = ImGui::GetItemRectMax();
                clear = {end.x - 16, end.y - 16};
            };
            host.Frame(body);
            host.Click({60, 24}, body);
            host.io.AddInputCharactersUTF8("a");
            host.Frame(body);
            host.io.AddInputCharactersUTF8("b");
            host.Frame(body);
            Check(query == "ab" && edits == 2, "query retains focus when clear action appears");
            host.Click(clear, body);
            Check(query.empty() && edits == 3, "clear reports a single query edit");
            host.Frame(body);
            host.Frame(body);
            host.io.AddInputCharactersUTF8("c");
            host.Frame(body);
            Check(query == "c", "editor regains focus after clearing");
            host.Key(ImGuiKey_Enter, body);
            Check(submissions == 1 && edits == 4 && query == "c", "Enter submits once without editing");
            host.Click({60, 24}, body);
            host.Key(ImGuiKey_KeypadEnter, body);
            Check(submissions == 2 && edits == 4, "keypad Enter submits the focused search field");
        }

        void Password(float scale, bool icons) {
            Host host;
            auto theme = DarkTheme();
            theme.controlSize = Size::Compact;
            ImGui::GetStyle().FontScaleDpi = scale;
            char buffer[5]{};
            int edits = 0, submissions = 0;
            bool revealed = false, disabled = false;
            unsigned revision = 0;
            ImVec2 input{}, action{};
            const Content body = [&] {
                ThemeScope scope(theme, scale);
                edits += PasswordField(
                    "password", buffer, revealed,
                    {.width = 240,
                     .disabled = disabled,
                     .showIcon = icons ? TestIcon : nullptr,
                     .hideIcon = icons ? TestIcon : nullptr,
                     .onSubmit = [&] { ++submissions; },
                     .revision = revision}
                );
                const auto size = ImGui::GetItemRectSize();
                Check(size.x == 240 * scale && size.y == 28 * scale, "compact password field fits one row");
                const auto end = ImGui::GetItemRectMax();
                input = {end.x - 150 * scale, end.y - 14 * scale};
                action = {end.x - 14 * scale, input.y};
            };
            const auto type = [&](const char* text) {
                host.io.AddInputCharactersUTF8(text);
                host.Frame(body);
            };
            host.Frame(body);
            host.Click(input, body);
            type("abcde");
            Check(std::string_view(buffer) == "abcd" && edits == 1, "password reserves its terminator");
            host.Key(ImGuiKey_Enter, body);
            Check(submissions == 1 && edits == 1, "Enter submits the password independently of edits");
            host.Click(action, body);
            Check(revealed && edits == 1 && submissions == 1, "revealing only toggles visibility");
            host.Click(input, body);
            host.Key(ImGuiKey_Backspace, body);
            const auto modifier = host.io.ConfigMacOSXBehaviors ? ImGuiMod_Super : ImGuiMod_Ctrl;
            host.io.AddKeyEvent(modifier, true);
            host.Key(ImGuiKey_Z, body);
            host.io.AddKeyEvent(modifier, false);
            host.Frame(body);
            Check(std::string_view(buffer) == "abc" && edits == 2, "revealed passwords disable undo");
            buffer[0] = '\0';
            ++revision;
            host.Frame(body);
            type("x");
            Check(!buffer[0] && edits == 2, "a new revision drops the previous active editor");
            host.Click(action, body);
            Check(!revealed, "visibility button masks the password again");
            disabled = true;
            host.Click(action, body);
            host.Click(input, body);
            type("y");
            host.Key(ImGuiKey_KeypadEnter, body);
            Check(!revealed && !buffer[0] && edits == 2 && submissions == 1, "disabled password is inert");
            disabled = false;
            host.Click(input, body);
            type("z");
            host.Key(ImGuiKey_KeypadEnter, body);
            Check(std::string_view(buffer) == "z" && submissions == 2, "new password submits by keypad");
            host.Frame([&] {
                char invalid[] = {'x', 'y'};
                Check(!PasswordField("empty", {}, revealed), "empty password buffer is skipped");
                Check(!PasswordField("invalid", invalid, revealed), "unterminated password is skipped");
            });
        }

        void Numeric() {
            Host host;
            int value = 7, edits = 0;
            double locked = .5;
            float narrow = 3;
            ImVec2 plus{}, readOnly{};
            const Content body = [&] {
                edits += NumberInput("count", value, {.min = 1, .max = 8, .step = 2, .width = 170});
                const auto end = ImGui::GetItemRectMax();
                plus = {end.x - 14, end.y - 14};
                Check(
                    !NumberInput("locked", locked, {.step = .25, .width = 170, .readOnly = true}),
                    "read-only stepper"
                );
                const auto other = ImGui::GetItemRectMax();
                readOnly = {other.x - 14, other.y - 14};
                Check(
                    !NumberInput("narrow", narrow, {.min = 5, .max = 4, .width = 48}),
                    "invalid range disables edits"
                );
                Check(ImGui::GetItemRectSize().x <= 48, "narrow editor hides step buttons");
            };
            host.Frame(body);
            host.Click(plus, body);
            host.Click(plus, body);
            Check(edits == 1 && value == 8, "step clamps and reports only a real change");
            host.Click(readOnly, body);
            Check(locked == .5 && narrow == 3, "passive steppers leave host values intact");
        }

        void ResponsiveRow() {
            Host host;
            std::string value;
            const Content body = [&] {
                const auto start = ImGui::GetCursorScreenPos();
                int calls = 0;
                FormRow(
                    "identity", "Display name",
                    [&] {
                        ++calls;
                        (void)Input("name", value);
                        const auto editor = ImGui::GetItemRectMin();
                        if (host.io.DisplaySize.x > 400)
                            Check(editor.x > start.x + 200, "wide row places editor to right of its label");
                        else
                            Check(
                                editor.x == start.x && editor.y > start.y + 30, "narrow row stacks the editor"
                            );
                    },
                    {.description = "Shown on shared documents and comments."}
                );
                Check(calls == 1, "responsive row submits the callback once");
            };
            host.Frame(body);
            host.Click({24, 20}, body);
            host.io.AddInputCharactersUTF8("Sam");
            host.Frame(body);
            Check(value == "Sam", "row label focuses its editor");
            host.io.DisplaySize.x = 250;
            host.Frame(body);
            host.Frame(body);
        }

        void GroupedFormRow(float scale) {
            Host host;
            host.io.DisplaySize = {660 * scale, 400 * scale};
            ImGui::GetStyle().FontSizeBase = 14;
            ImGui::GetStyle().FontScaleDpi = scale;
            std::string value = "8080";
            float inputY = 0, buttonY = 0;
            const Content body = [&] {
                ThemeScope theme(LightTheme(), scale);
                FormRow(
                    "endpoint", "Connection",
                    [&] {
                        Row({.gap = 8}, [&] {
                            (void)InputGroup("port", value, {.width = 110});
                            inputY = ImGui::GetItemRectMin().y;
                            (void)Button("connect", "Connect");
                            buttonY = ImGui::GetItemRectMin().y;
                        });
                    },
                    {.description = "Choose an address.\nInclude a port number.", .controlWidth = 250}
                );
            };
            host.Frame(body);
            host.Frame(body);
            const float top = inputY;
            for (int i = 0; i < 8; ++i) {
                host.Frame(body);
                Check(inputY == top && buttonY == top, "grouped row controls stay on the same pixel");
            }
        }

        void Disclosure() {
            Host host;
            int current = 0;
            bool open = false;
            ImVec2 group{}, header{};
            int shown = -1, changes = 0;
            const Content body = [&] {
                header = ImGui::GetCursorScreenPos();
                bool ran = false;
                (void)Collapsible("detail", "Details", open, [&] { ran = true; });
                Check(ran == open, "disclosure runs the body only when open");
                group = ImGui::GetCursorScreenPos();
                int calls = 0;
                changes += Accordion(
                    "topics", current,
                    {{"one", "First",
                      [&] {
                          ++calls;
                          shown = 0;
                      }},
                     {"two", "Second", [&] {
                          ++calls;
                          shown = 1;
                      }}}
                );
                Check(calls <= 1, "accordion never runs two bodies during a transition");
            };
            host.Frame(body);
            host.Click({header.x + 20, header.y + 14}, body);
            Check(open, "click opens disclosure");
            const ImVec2 second{group.x + 20, group.y + 48};
            host.Click(second, body);
            host.Frame(body);
            Check(current == 1 && shown == 1 && changes == 1, "accordion changes the active index");
            host.Click(second, body);
            Check(current == -1 && changes == 2, "clicking the active heading collapses it");

            bool first, other;
            const char* title = "Files";
            const Content remembered = [&] {
                header = ImGui::GetCursorScreenPos();
                first = other = false;
                (void)Collapsible("folders", title, [&] { first = true; }, {.defaultOpen = true});
                (void)Collapsible("other", title, [&] { other = true; }, {.defaultOpen = true});
            };
            host.Frame(remembered);
            Check(first && other, "uncontrolled sections use the initial open state");
            host.Click({header.x + 20, header.y + 14}, remembered);
            title = "Fichiers";
            host.Frame(remembered);
            Check(!first && other, "each section remembers its state by ID when captions change");

            bool expanded = true;
            ImVec2 edge{};
            const auto tree = [&] {
                const auto start = ImGui::GetCursorScreenPos();
                edge = {start.x + ImGui::GetContentRegionAvail().x - 14, start.y + 16};
                bool submitted = false;
                (void)Collapsible(
                    "tree", "Network", expanded,
                    [&] {
                        submitted = true;
                        Check(ImGui::GetCursorScreenPos().x > start.x, "tree bodies are indented");
                        ImGui::TextUnformatted("Latency");
                    },
                    {.variant = CollapsibleVariant::Tree, .badge = "2"}
                );
                Check(submitted == expanded, "only expanded tree sections submit their children");
                Check(ImGui::GetCursorScreenPos().x == start.x, "a tree restores its parent's indentation");
            };
            host.Frame(tree);
            host.Click(edge, tree);
            Check(!expanded, "the trailing tree count is part of the heading target");
            host.Key(ImGuiKey_Tab, tree);
            host.Key(ImGuiKey_Space, tree);
            Check(expanded, "keyboard activation reopens a tree heading");
        }

        void Feedback() {
            Host host;
            bool visible = true, sticky = true;
            int calls = 0;
            const Content body = [&] {
                Skeleton("loading", {120, 16});
                const auto size = ImGui::GetItemRectSize();
                Check(size.x == 120 && size.y == 16, "skeleton reserves the requested space");
                Toast(
                    "saved", visible, "Saved", "Changes applied.",
                    {.duration = std::chrono::milliseconds{60}, .action = [&] { ++calls; }}
                );
                Toast("sticky", sticky, "Waiting", {}, {.duration = std::chrono::milliseconds::zero()});
            };
            for (int i = 0; i < 10; ++i)
                host.Frame(body);
            Check(!visible && sticky && calls > 0, "timed and persistent toasts have independent lifetimes");
            visible = true;
            host.Frame(body);
            Check(visible, "reopened toast receives a fresh timer");
        }

        void ScaledStyles() {
            Host host;
            host.io.DisplaySize = {1000, 720};
            ImGui::GetStyle().FontScaleDpi = 2;
            auto theme = DarkTheme();
            theme.motion.enabled = false;
            float width = 120;
            int renders = 0;
            bool selected = false;
            std::string query = "locked";
            ImVec2 clear{};
            const Content body = [&] {
                ThemeScope scope(theme, 2);
                const auto painted = [](int start, Color expected) {
                    const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                    for (int i = start; i < vertices.Size; ++i)
                        if (vertices[i].col == ImGui::GetColorU32(expected))
                            return true;
                    return false;
                };
                const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                constexpr auto accent = Color::Hex("#aa4499"), idle = Color::Hex("#225588");
                int start = vertices.Size;
                (void)NavigationItem(
                    "active", "Item", selected,
                    {.style = {
                         .width = 160, .height = 40, .background = idle, .selected = {.background = accent}}}
                );
                Check(painted(start, selected ? accent : idle), "reduced motion snaps to selected paint");
                Check(
                    ImGui::GetItemRectSize().x == 320 && ImGui::GetItemRectSize().y == 80,
                    "navigation dimensions scale exactly once"
                );
                (void)NavigationItem(
                    "custom", "Custom", true,
                    {.disabled = true, .render = [&](const RenderContext& context) {
                         ++renders;
                         Check(
                             context.disabled && context.selected && context.scale == 2,
                             "navigation renderer receives disabled selection and scale"
                         );
                     }}
                );
                start = vertices.Size;
                Skeleton("skeleton", {120, 12}, {.background = accent});
                Check(
                    painted(start, accent) && ImGui::GetItemRectSize().x == 240,
                    "reduced motion leaves the scaled placeholder at its specified color"
                );
                Check(
                    !SearchField("locked", query, {.width = 176, .disabled = true}),
                    "disabled search ignores edits"
                );
                const auto end = ImGui::GetItemRectMax();
                clear = {end.x - 32, end.y - 32};
                Check(
                    !Splitter(
                        "locked panes", width, {}, {},
                        {.width = 340,
                         .height = 112,
                         .disabled = true,
                         .render =
                             [&](const RenderContext& context) {
                                 ++renders;
                                 Check(
                                     context.disabled && context.bounds.Width() == 16 &&
                                         context.bounds.Height() == 224,
                                     "locked splitter passes scaled bounds to its renderer"
                                 );
                             }}
                    ),
                    "locked divider preserves the preferred size"
                );
            };
            host.Frame(body);
            selected = true;
            host.Click(clear, body);
            Check(
                query == "locked" && renders == 8,
                "clear respects disabled state and drawing runs once per frame"
            );
        }

        void PaneNavigation(const Theme& theme, float scale) {
            Host host;
            ImGui::GetStyle().FontScaleDpi = scale;
            float width = 120;
            ImVec2 inbox{}, drafts{};
            int hits = 0, inboxHits = 0;
            const Content body = [&] {
                ThemeScope scope(theme, scale);
                const auto origin = ImGui::GetCursorScreenPos();
                (void)Splitter(
                    "mail", width,
                    [&] {
                        const auto start = ImGui::GetCursorScreenPos();
                        Check(
                            start.x == origin.x + 12 * scale && start.y == origin.y + 16 * scale,
                            "pane padding uses logical coordinates"
                        );
                        const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                        const int before = vertices.Size;
                        inboxHits += NavigationItem("inbox", "Inbox", true);
                        inbox = Rect{ImGui::GetItemRectMin(), ImGui::GetItemRectMax()}.Center();
                        const unsigned rgb = ~IM_COL32_A_MASK;
                        const auto tint = ImGui::GetColorU32(theme.accent.resting.background);
                        bool translucent = false;
                        for (int i = before; i < vertices.Size; ++i) {
                            const auto color = vertices[i].col;
                            const unsigned alpha = (color & IM_COL32_A_MASK) >> IM_COL32_A_SHIFT;
                            if ((color & rgb) == (tint & rgb) && alpha >= 30 && alpha <= 60)
                                translucent = true;
                        }
                        Check(translucent, "selection keeps the accent tint throughout hover transitions");
                        hits += NavigationItem("drafts", "Drafts", false);
                        drafts = Rect{ImGui::GetItemRectMin(), ImGui::GetItemRectMax()}.Center();
                    },
                    [&] {
                        const auto start = ImGui::GetCursorScreenPos();
                        Check(
                            start.x == origin.x + (width + 8 + 12) * scale &&
                                start.y == origin.y + 16 * scale,
                            "both panes use the same insets"
                        );
                    },
                    {.width = 280, .height = 124, .style = {.padding = Padding{12, 16}}}
                );
            };
            host.Frame(body);
            host.io.AddMousePosEvent(inbox.x, inbox.y);
            for (int i = 0; i < 10; ++i)
                host.Frame(body);
            host.Click(drafts, body);
            Check(hits == 1 && width == 120, "clicking a navigation row never resizes its pane");
            host.Click({inbox.x + (width / 2 + 4) * scale, inbox.y}, body);
            host.Key(ImGuiKey_Tab, body); // Reveal focus on the clicked divider.
            host.Key(ImGuiKey_Tab, body); // Move directly into the first pane.
            host.Key(ImGuiKey_Space, body);
            Check(inboxHits == 1 && hits == 1, "tab from divider goes directly to the first pane control");
        }

        void PaneSurfaces(Orientation orientation) {
            Host host;
            constexpr float scale = 2, height = 200, thickness = 8;
            constexpr auto first = Color::Hex("#123456"), second = Color::Hex("#789ABC");
            float preferred = 90, firstScroll = 0, secondScroll = 0;
            bool navigate = false, reset = false;
            const bool horizontal = orientation == Orientation::Horizontal;
            const Content body = [&] {
                ThemeScope scope(LightTheme(), scale);
                const auto origin = ImGui::GetCursorScreenPos();
                const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                const int start = vertices.Size;
                reset = false;
                (void)Splitter(
                    "styled", preferred,
                    [&] {
                        const auto pad = ImGui::GetCursorPos();
                        Check(pad.x == 12 && pad.y == 16, "first pane inherits only the unspecified inset");
                        reset = navigate;
                        firstScroll = ImGui::GetScrollY();
                        ImGui::Dummy({8, 800});
                        ImGui::SetScrollY(40);
                    },
                    [&] {
                        const auto pad = ImGui::GetCursorPos();
                        Check(pad.x == 4 && pad.y == 0, "second pane can override both insets");
                        secondScroll = ImGui::GetScrollY();
                        ImGui::Dummy({8, 800});
                        ImGui::SetScrollY(40);
                    },
                    {.orientation = orientation,
                     .width = 244,
                     .height = height,
                     .thickness = thickness,
                     .style = {.padding = Padding{10, 8}},
                     .first = {.padding = {6, -1},
                               .background = first,
                               .radius = 12,
                               .corners = ImDrawFlags_RoundCornersBottomLeft},
                     .second = {
                         .padding = {2, 0}, .background = second, .resetScroll = [&] { return reset; }}}
                );
                const float middle = (preferred + thickness / 2) * scale;
                const float bottom = horizontal ? height * scale : middle;
                bool square = false, rounded = true, firstEdge = false, secondEdge = false;
                for (int i = start; i < vertices.Size; ++i) {
                    const auto& v = vertices[i];
                    const float x = v.pos.x - origin.x, y = v.pos.y - origin.y;
                    const float along = horizontal ? x : y;
                    const bool atDivider = std::abs(along - middle) < 1;
                    if (v.col == ImGui::GetColorU32(first)) {
                        firstEdge |= atDivider;
                        square |= x < 1 && y < 1;
                        rounded &= x > 1 || y < bottom - 1;
                    } else if (v.col == ImGui::GetColorU32(second))
                        secondEdge |= atDivider;
                }
                Check(square && rounded, "only the chosen corner is rounded");
                Check(firstEdge && secondEdge, "both backgrounds reach the center of the grip");
            };
            host.Frame(body);
            host.Frame(body);
            Check(firstScroll == 40 && secondScroll == 40, "both panes scroll independently");
            navigate = true;
            host.Frame(body);
            Check(firstScroll == 40 && secondScroll == 0, "navigation resets only the next pane immediately");
        }

        void Divider(Orientation orientation) {
            Host host;
            constexpr float scale = 2;
            float preferred = 96;
            int changes = 0;
            ImVec2 point{};
            const bool horizontal = orientation == Orientation::Horizontal;
            SplitterOptions options{
                .orientation = orientation, .width = 240, .height = 200, .resetSize = 112};
            const Content body = [&] {
                ThemeScope scope(LightTheme(), scale);
                const auto origin = ImGui::GetCursorScreenPos();
                const auto& vertices = ImGui::GetWindowDrawList()->VtxBuffer;
                const auto before = vertices.Size;
                changes += Splitter("divider", preferred, {}, {}, options);
                // Sample just inside the hit target, away from the visible line.
                const float edge = preferred * scale + 1;
                point = horizontal ? ImVec2{origin.x + edge, origin.y + 32}
                                   : ImVec2{origin.x + 32, origin.y + edge};
                const float span = (horizontal ? options.height : options.width) * scale;
                bool start = false, end = false;
                for (int i = before; i < vertices.Size; ++i) {
                    const auto& vertex = vertices[i];
                    if (!(vertex.col & IM_COL32_A_MASK))
                        continue;
                    const float along = horizontal ? vertex.pos.y - origin.y : vertex.pos.x - origin.x;
                    Check(along <= 2 || along >= span - 2, "plain divider has no middle handle");
                    start |= along <= 2;
                    end |= along >= span - 2;
                }
                Check(start && end, "divider line spans both panes");
            };
            host.Frame(body);
            host.Click(point, body);
            Check(changes == 0 && preferred == 96, "single click leaves divider in place");
            host.Click(point, body);
            Check(changes == 1 && preferred == 112, "double click resets once in logical units");
            options.disabled = true;
            options.resetSize = 96;
            host.Click(point, body);
            host.Click(point, body);
            Check(changes == 1 && preferred == 112, "disabled divider ignores double click");
        }

        void AnchoredPanes() {
            Host host;
            float size = 80;
            SplitterOptions options{.orientation = Orientation::Vertical,
                                    .width = 240,
                                    .height = 200,
                                    .resetSize = 100,
                                    .anchorSecond = true};
            int first = 0, second = 0;
            ImGuiID firstID = 0, secondID = 0;
            ImVec2 point{};
            const Content body = [&] {
                auto record = [](ImGuiID& id, int& calls, float height) {
                    const auto key = ImGui::GetID("control");
                    Check(!id || id == key, "solo and split views keep pane identity");
                    id = key;
                    ++calls;
                    Check(ImGui::GetWindowHeight() == height, "anchored pane keeps its logical extent");
                };
                const bool both = options.view == SplitterView::Both;
                const auto origin = ImGui::GetCursorScreenPos();
                (void)Splitter(
                    "anchored", size,
                    [&] {
                        record(
                            firstID, first, both ? options.height - options.thickness - size : options.height
                        );
                    },
                    [&] {
                        record(secondID, second, both ? size : options.height);
                        point = {origin.x + 40, ImGui::GetWindowPos().y - 4};
                    },
                    options
                );
            };
            host.Frame(body);
            options.height = 280;
            host.Frame(body);
            options.view = SplitterView::First;
            host.Frame(body);
            options.view = SplitterView::Second;
            host.Frame(body);
            Check(
                first == 3 && second == 3 && size == 80, "solo views skip hidden content and preserve size"
            );
            options.view = SplitterView::Both;
            host.Frame(body);
            host.Click(point, body);
            host.Click(point, body);
            Check(size == 100, "double-click restores the second pane size");
            host.Key(ImGuiKey_DownArrow, body);
            Check(size == 92, "moving the divider down reduces the second pane");
        }

        void Panes() {
            Host host;
            float preferred = 120, width = 300;
            int changes = 0;
            ImVec2 grip{};
            bool vertical = false;
            const Content body = [&] {
                const auto origin = ImGui::GetCursorScreenPos();
                int calls = 0;
                changes += Splitter(
                    "panes", preferred,
                    [&] {
                        const auto size = ImGui::GetWindowSize();
                        grip = vertical ? ImVec2{origin.x + 40, origin.y + size.y + 4}
                                        : ImVec2{origin.x + size.x + 1, origin.y + 40};
                        ++calls;
                    },
                    [&] { ++calls; },
                    {.orientation = vertical ? Orientation::Vertical : Orientation::Horizontal,
                     .width = width,
                     .height = 220}
                );
                Check(calls == 2, "splitter invokes both visible pane callbacks once");
            };
            host.Frame(body);
            host.io.AddMousePosEvent(grip.x, grip.y);
            host.Frame(body);
            host.io.AddMouseButtonEvent(ImGuiMouseButton_Left, true);
            host.Frame(body);
            host.io.AddMousePosEvent(grip.x + 24, grip.y);
            host.Frame(body);
            host.io.AddMouseButtonEvent(ImGuiMouseButton_Left, false);
            host.Frame(body);
            Check(changes == 1 && preferred == 144, "dragging from the edge updates preferred size once");
            host.Key(ImGuiKey_LeftArrow, body);
            Check(preferred == 136, "focused divider accepts the left arrow");
            width = 80;
            host.Frame(body);
            Check(preferred == 136, "temporary size constraints preserve preferred pane size");
            vertical = true;
            host.Frame(body);
            host.Click(grip, body);
            host.Key(ImGuiKey_DownArrow, body);
            Check(preferred == 144, "vertical divider follows the down arrow");
        }
    } // namespace

    void PatternsInteractions() {
        Navigation();
        NavigationMotion();
        Search();
        Password(1, false);
        Password(1.5f, true);
        Numeric();
        ResponsiveRow();
        GroupedFormRow(1);
        GroupedFormRow(1.5f);
        Disclosure();
        Feedback();
        ScaledStyles();
        PaneNavigation(LightTheme(), 1);
        PaneNavigation(DarkTheme(), 2);
        PaneSurfaces(Orientation::Horizontal);
        PaneSurfaces(Orientation::Vertical);
        Divider(Orientation::Horizontal);
        Divider(Orientation::Vertical);
        AnchoredPanes();
        Panes();
    }
} // namespace ImGida::Tests
