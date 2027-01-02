# Layout, windows and typography

Submit the interface once per frame, after the host starts its Dear ImGui frame. Include
`<ImGida/ImGida.hpp>` or use the individual headers below. All dimensions, gaps and font sizes
are logical pixels. The current `ThemeScope` supplies the scale.

## Fill the work area

Submit `MainMenubar` first when using an application menu. `Workspace` uses the remaining
viewport on every frame. It has no outer padding or scrollbars. Use a `Splitter` or
`ScrollArea` for independently scrollable content. `WorkspaceShortcut` yields to open
popups and active text editors.

```cpp
#include <ImGida/Splitter.hpp>
#include <ImGida/Window.hpp>

void ShowWorkspace(float& inspectorWidth, bool& showInspector,
                   const ImGida::Content& list, const ImGida::Content& inspector) {
    using namespace ImGida;
    Workspace("devices", [&] {
        if (WorkspaceShortcut(ImGuiMod_Ctrl | ImGuiKey_I))
            showInspector = !showInspector;
        (void)Splitter("split", inspectorWidth, list, inspector,
                       {.minFirst = 280, .minSecond = 220, .resetSize = 300,
                        .anchorSecond = true,
                        .view = showInspector ? SplitterView::Both : SplitterView::First});
    });
}
```

## Compose a window

Pass callbacks to describe the contents. Each callback runs at most once per call. Closed or
collapsed windows and clipped regions can skip their contents, so keep persistent state in the
application.

```cpp
#include <ImGida/Button.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>
#include <ImGida/Window.hpp>

void ExportSettings(bool& open, bool& exportRequested) {
    using namespace ImGida;
    Window("export", [&] {
        Stack({.gap = 12}, [&] {
            Heading("Export report");
            Card("summary", [] {
                Text("Year in review");
                Caption("12 pages, PDF");
            });
            Row({.gap = 8}, [&] {
                if (Button("download", "Export"))
                    exportRequested = true;
                if (Button("cancel", "Cancel", {.variant = ButtonVariant::Outline}))
                    open = false;
            });
        });
    }, {.title = "Export", .size = {400, 280}, .open = &open});
}
```

Keep the window ID stable when its title changes. The close button clears the supplied `open`
flag. Omit the pointer to leave visibility entirely under application control. A resizable
window uses `size` on first use. A movable window likewise uses `position` as an initial
offset from the main viewport's work area. Set `saveState = false` to skip geometry persistence.

For docked windows, use `.nativeTitleBar = true` to let Dear ImGui manage the tab caption and its controls. The window and native title use the same canvas color.

## Choose a layout

`AvailableWidth()` and `AvailableHeight()` return the remaining space in logical pixels. The values can be passed directly to component sizes without applying a scale factor.

| Function | Behavior                                                                                                                                                                       |
| -------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `Stack`  | Place children vertically. Use it to group several controls in a single row position or grid cell.                                                                             |
| `Row`    | Place direct children side by side at their natural sizes. A fill-width control can consume the remaining space.                                                               |
| `Spacer` | Add a fixed extent along the current axis, in addition to the parent's gap. Pass a `Vec2` to set both dimensions.                                                              |
| `Wrap`   | Flow direct children across lines. It uses `estimatedWidth` initially, then each child's measured width in submission order. Changing the contents can take a frame to settle. |
| `Grid`   | Give each direct child an equal-width cell. Set `minWidth` to drop columns when space runs out.                                                                                |
| `Flex`   | Assign a slot to each callback. Positive widths reserve fixed space. Other slots divide the remaining width by their `grow` weights.                                           |

`Row`, `Wrap` and `Grid` detect direct ImGida components automatically. To embed native Dear ImGui
widgets in one of these layouts, put them in a `Stack` callback. Supply distinct control IDs among
siblings. A `Stack` or `Row` groups its children visually and keeps the existing ID scope.

```cpp
#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>

void Activity() {
    using namespace ImGida;
    Grid("summary", {.columns = 2, .minWidth = 160, .gap = 12}, [] {
        Card("orders", [] {
            Caption("Orders");
            Heading("128");
        });
        Card("shipments", [] {
            Caption("In transit");
            Heading("32");
        });
    });
    Flex("delivery", {
        {.width = 100, .content = [] { Caption("Destination"); }},
        {.grow = 2, .content = [] { Text("Baghdad"); }},
        {.grow = 1, .content = [] { Text("Iraq"); }},
    }, {.minWidth = 80});
}
```

Each flex slot gets its own ID scope by index. Leave a slot's `content` empty to insert flexible
space. If the fixed slots and gaps leave too little room for the smallest growing slot,
`Flex` stacks the content vertically and skips empty slots. Use `.centerVertically = true`
to align controls of different heights, such as an alert and a button. The tallest slot sets
the row height for alignment on the next frame. Each callback still runs once per frame.

## Group and scroll content

`Container` provides a transparent region. `Panel` adds a surface and medium padding.
`Card` adds an outline and large padding. These regions fit their contents vertically by
default and fill the available width. Set `minHeight` to reserve space from the first frame
while allowing wrapped content to grow taller. The minimum includes vertical padding.
Use `padding`, `gap` and `style` to change their appearance.

Use `.centered = true` on a container to center it within the remaining space. An optional
`margin` sets the minimum clearance from each edge. The width and height shrink to fit
and overflow scrolls inside the region. The callback runs once per visible frame.

```cpp
Card("setup", [] {
    Heading("Welcome");
    Paragraph("Choose a project to get started.");
}, {.width = 480, .centered = true, .margin = 24});
```

`ScrollArea` and `ChildWindow` fill the remaining space on each unspecified axis. Set a positive
height to leave room for controls underneath. Each of these five regions has its own clipping
and ID scope.

```cpp
#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>

#include <span>

void RecentFiles(std::span<const std::string_view> names) {
    using namespace ImGida;
    Panel("files", [&] {
        Heading("Recent files");
        ScrollArea("list", [&] {
            for (auto name : names)
                Text(name);
        }, {.height = 140, .gap = 4});
    }, {.padding = {16, 12}, .style = {.radius = 12}});
}
```

Pass `.resetScroll = changed` to `ScrollArea` to return to the first result on the frame a filter changes. To reveal a selected result on opening, call `ScrollToItem()` immediately after drawing that row. Pass `0` to align it at the top or `1` for the bottom. The default centers the item.

## Set type and handle links

`TextWidth(text, options)` measures a single text item before wrapping. `Property("Memory", "256 MB")` aligns the value to the right and stacks the pair when space is tight. Use `.stacked = true` to keep the value below the label at every width.

`Heading`, `Text`, `Paragraph`, `Caption`, `Code` and `Link` display literal UTF-8 text.
Set fonts and sizes in `theme.typography` or override them on a single block. To display fixed-width
code, supply a monospace font from the host's font atlas. Keep borrowed fonts alive while in use.

The font you set for `Heading` in the theme also applies to the titles of `Dialog` and `AlertDialog`
and to the legend of `FieldSet`.
An explicit `Style::font` on the component takes priority, followed by `theme.typography.heading.font`,
`theme.mediumFont` and finally the current font. For a field set, apply the style to `Component::Field`.
Only `Heading` uses `theme.typography.heading.size`. Titles and legends scale with the active base
font size, using 16 pixels at a 14-pixel base.

```cpp
#include <ImGida/Typography.hpp>

bool BuildHelp(ImFont* monospace) {
    using namespace ImGida;
    Heading("Build", {.align = Alignment::Center});
    Paragraph("Run these commands from the project root.", {.lineHeight = 22});
    Code("cmake --preset dev\ncmake --build --preset dev", {
        .align = Alignment::Stretch,
        .style = {.padding = Padding{12, 8}, .font = monospace},
    });
    return Link("guide", "Read the build guide");
}
```

`Alignment::Start` uses the measured width unless an explicit width is supplied.
`Center`, `End` and `Stretch` reserve the full available line by default. Stretch leaves the text
left-aligned. Set `wrap = false` to clip long lines. A `render` callback replaces drawing and
receives the measured bounds. A link returns true on activation, leaving navigation to the host.
