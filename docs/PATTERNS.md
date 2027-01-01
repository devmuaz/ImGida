# Building a settings workspace

These examples use [ImGida layouts and controls](USAGE.md) inside an active window. Keep one copy of the state per workspace and call the drawing functions every frame. Widths, heights and spacing are in logical pixels.

## A resizable sidebar

The host owns the selected page, search query and divider position. Filtering the destinations leaves the selection intact. The same page ID stays attached to a destination if you change its title or move it to another group.

```cpp
#include <ImGida/ImGida.hpp>

struct Preferences {
    float sidebarWidth = 220;
    std::string query;
    bool editing = false;
    int copies = 3;
    bool advanced = false;
    int topic = 0;
    bool saved = false;
};

void DrawPreferences(Preferences& state) {
    using namespace ImGida;
    (void)Splitter("workspace", state.sidebarWidth, [&] {
        Sidebar("sidebar", [&] {
            (void)SearchField("search", state.query, {.placeholder = "Find a page"});
            NavigationGroup("Workspace", [&] {
                auto page = [&](std::string_view id, std::string_view name, bool editing) {
                    if (name.find(state.query) != std::string_view::npos &&
                        NavigationItem(id, name, state.editing == editing))
                        state.editing = editing;
                };
                page("appearance", "Appearance", false);
                page("editing", "Editing", true);
            });
        }, {.width = 0});
    }, [&] {
        Heading(state.editing ? "Editing" : "Appearance");
    }, {.height = 360, .minFirst = 140, .minSecond = 240, .resetSize = 220});
}
```

Drag the divider or focus it and press Left or Right. For stacked panes use `Orientation::Vertical` and Up or Down. When both minima cannot fit, the splitter shrinks them proportionally and preserves the preferred size for a wider window.

Double-click the line to return the sidebar to 220 logical pixels. Omit `resetSize` to skip the reset. The line has an eight-pixel drag area by default. Adjust `thickness` to change the drag area and `style.borderWidth` to change the stroke.

Set `.style = {.padding = Padding{12, 16}}` on the splitter to give each pane 12 pixels of horizontal padding and 16 pixels of vertical padding. Override each pane independently through `first` and `second`. [The mail example](../gallery/examples/splitter/SplitterHorizontal.cpp) gives the first pane a background with rounded left corners. Its second pane checks `resetScroll` after the first pane runs, so a folder change resets the message list in the same frame.

`SearchField` reports edits and clear actions. Pass `.focusEditor = true` on the frame a shortcut fires. The example uses a case-sensitive substring match. Replace the predicate with your application's search rules.

## Responsive controls and optional details

Call this function in the second pane when `state.editing` is true. The title and description wrap within their column. Clicking either focuses the next keyboard target. When room runs out, the control moves underneath. Set `controlWidth` to zero to always stack the row.

```cpp
void DrawEditing(Preferences& state) {
    using namespace ImGida;
    FormRow("copies", "Backup copies", [&] {
        (void)NumberInput("count", state.copies, {.min = 1, .max = 10});
    }, {.description = "Keep recent versions on this device.", .controlWidth = 140});

    (void)Collapsible("advanced", "Advanced", state.advanced, [&] {
        (void)Accordion("help", state.topic, {
            {"storage", "Where are backups kept?", [] {
                Paragraph("Backups live in the workspace folder.");
            }},
            {"restore", "Can I restore an older version?", [] {
                Paragraph("Choose a copy from Version history.");
            }}
        });
    });
}
```

`NumberInput` accepts `int`, `float` and `double`. Bounds apply on edits. Use a positive step to show the minus and plus buttons when they fit. Entering a value directly does not round it to a step. A disabled or read-only input leaves the host value untouched.

Each disclosure scopes its children by ID. An accordion uses the expanded index at the beginning of the frame and reports a new index on activation. At most one body runs per frame. Use `-1` to start closed and `.collapsible = false` to keep an open section from closing when clicked again.

## Loading and confirmation

While loading data, show placeholders sized for the final content. After a successful save set `state.saved = true` once. Draw the notification from a stable host scope so that switching pages does not reset the timer.

```cpp
void DrawFeedback(Preferences& state, bool loading) {
    using namespace ImGida;
    if (loading) {
        Stack([] {
            Skeleton("title", {144, 22});
            Skeleton("detail", {0, 16});
        });
    }
    Toast("saved", state.saved, "Preferences saved", "Changes apply to this workspace.",
          {.duration = std::chrono::seconds{4}});
}
```

A theme with `motion.enabled = false` keeps placeholders static. Toasts stack in the lower right when submitted from the same ID scope. Hovering or focusing a notification pauses its timer. Dismissing it or reaching the timeout clears the visibility flag. Choose a zero duration to require manual dismissal or `.inlineNotice = true` to reserve space in the current layout.

See [custom navigation colors](../gallery/examples/navigation/NavigationItems.cpp), [a toast with an action](../gallery/examples/feedback/FeedbackOverlay.cpp) and [a vertical editor preview](../gallery/examples/splitter/SplitterVertical.cpp).
