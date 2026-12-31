#include "Interactions.hpp"
#include "support/Check.hpp"
#include "support/Host.hpp"

#include <ImGida/Disclosure.hpp>
#include <ImGida/Feedback.hpp>
#include <ImGida/Forms.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Navigation.hpp>
#include <ImGida/Splitter.hpp>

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
            ImVec2 clear{};
            const Content body = [&] {
                edits += SearchField("search", query, {.width = 240});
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
        Numeric();
        ResponsiveRow();
        Disclosure();
        Feedback();
        ScaledStyles();
        PaneNavigation(LightTheme(), 1);
        PaneNavigation(DarkTheme(), 2);
        Divider(Orientation::Horizontal);
        Divider(Orientation::Vertical);
        Panes();
    }
} // namespace ImGida::Tests
