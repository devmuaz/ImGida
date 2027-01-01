# Customizing ImGida

The [Theme Playground](PLAYGROUND.md) shows the same form in six presets. Start there to edit an appearance and copy the C++ function. The [gallery examples](USAGE.md#use-customization) show how to go further with individual controls. All examples use public C++20 APIs.

## 1. Set application defaults

Create a theme once. Keep it alive while its scope is active. The host still owns the Dear ImGui context, fonts, input and renderer. The following function can run directly between the host's frame setup and rendering.

```cpp
#include <ImGida/ImGida.hpp>

void DrawProject(bool& sync) {
    using namespace ImGida;
    static const Theme theme = [] {
        auto value = MakeTheme(Preset::Soft, true);
        value.typography.heading.size = 24;
        value.spacing.medium = 12;
        value.metrics.standard.height = 36;
        value.components[Component::Button] = {
            .radius = 8, .background = Color::Hex("#15786B"), .foreground = Color::Hex("#FFF"),
            .animated = true, .hovered = {.background = Color::Hex("#126656")},
            .pressed = {.background = Color::Hex("#0A5347")}
        };
        return value;
    }();

    ThemeScope scope(theme);
    Window("project", [&] {
        Stack([&] {
            Heading("Project files");
            SwitchFieldOptions field{.description = "Update shared copies automatically.", .fullRow = true};
            (void)SwitchField("sync", "Sync on save", sync, field);
            Row([&] {
                if (Button("enable", "Enable sync")) sync = true;
                if (Button("pause", "Pause", {.variant = ButtonVariant::Outline,
                    .style = {.background = theme.surface, .foreground = theme.text}})) sync = false;
            });
        });
    }, {.title = "Project settings", .size = {440, 260}});
}
```

Use `MakeTheme(preset, dark)` with `Default`, `Compact`, `Soft`, `Minimal`, `Industrial` or `HighContrast`. Each has light and dark appearances. High Contrast disables motion by default. You can also copy `LightTheme()` or `DarkTheme()`.

`Color::Hex` accepts RGB, RGBA, RRGGBB and RRGGBBAA with an optional leading hash. Invalid text yields transparent black. Use `Color::TryHex` to report invalid user input. `Color::FromRGB(0x15786B, .5f)` sets a separate alpha value.

## 2. Set component and section defaults

`theme.style` supplies common properties. `theme.components[Component::Button]` adds defaults for a particular component. For a temporary override, wrap a group of calls in a callback or an automatic scope.

```cpp
#include <ImGida/ImGida.hpp>

void DrawActions(bool& dirty) {
    using namespace ImGida;
    Styled(Component::Button, {.height = 28, .radius = 4}, [&] {
        Row([&] {
            if (Button("save", "Save")) dirty = false;
            if (Button("edit", "Edit")) dirty = true;
        });
    });
}
```

An equivalent `StyleScope compact(Component::Button, {.height = 28})` applies until it leaves scope. Omit the component to target the entire subtree. Styles are local to the current Dear ImGui context. `CurrentStyle()`, `CurrentTheme()` and `CurrentScale()` expose the effective settings while a component renders.

## 3. Override one instance or interaction state

Values are merged property by property, starting with the theme, then component defaults, outer to inner scopes and finally `.style`. A missing property inherits. Zero can explicitly remove a radius or border. For APIs without an options object, wrap just the call with `Styled`.

```cpp
#include <ImGida/Button.hpp>

bool ArchiveButton() {
    using namespace ImGida;
    return Button("archive", "Archive", {.style = {
        .width = 132, .height = 36, .padding = Padding{12, 6},
        .background = Color::Hex("#17283C"), .foreground = Color::Hex("#FFFFFF"),
        .hovered = {.background = Color::Hex("#255376")},
        .focused = {.border = Color::Hex("#42CBFB")}
    }});
}
```

State rules inherit separately. `Style::Resolve` starts with resting colors and applies selected, focused, hovered, pressed, invalid, busy and disabled in order. Later states win on properties they set. Components consume properties appropriate to their parts. For example, progress uses background for the track and foreground for the fill. A label has no pressed surface. Native text editing retains Dear ImGui's caret and text-selection behavior.

Control sizes and gaps are logical pixels. `ThemeScope(theme, scale)` applies display scaling. A compact control on a 2× display still uses the compact preset. Font metrics and padding can raise minimum control heights. See [layout and typography](LAYOUT.md) for font ownership and wrapping.

## 4. Compose parts or replace the renderer

| Goal                                                             | API                                                                                                                             |
| ---------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------- |
| Keep a button frame and replace its contents                     | `ButtonOptions::content`                                                                                                        |
| Paint an entire button, checkbox, switch, switch field or toggle | `render` on the control's options                                                                                               |
| Change a choice list                                             | `SelectOptions::trigger`, `item`, `footer`, `popupStyle`, or `ComboboxOptions::trigger` in popup mode and `item` in either mode |
| Replace a tab, navigation item, divider or text presentation     | `TabsOptions::item`, `NavigationItemOptions::render`, `SplitterOptions::render` or `TypographyOptions::render`                  |
| Embed interactive controls                                       | Content callbacks in `Card`, `FormRow`, `Field`, `InputGroup`, dialogs and other containers                                     |

A renderer runs synchronously for a visible item. Use its `RenderContext` to paint inside the supplied bounds. It receives the label, component, state, scale and a `Draw` object. A full replacement should draw its own focus and disabled cues. Keep activation and data changes in the caller. Use content callbacks for nested controls so each interactive target gets its own ID. [Custom button](USAGE.md#example-customrenderer) · [Custom picker](USAGE.md#example-custompicker)

## 5. Build a control from behavior and drawing

`Behavior::Button`, `Checkbox`, `Switch` and `Selectable` manage input and reserve space. `activated` is a single event, `pressed` tracks the held state and `selected` reflects the updated value. `Behavior::Region` reserves a passive area. `Behavior::Action` combines a button target with a painting callback. Use `Behavior::LastItem()` immediately after an item to inspect it.

```cpp
#include <ImGida/ImGida.hpp>

void AudioSwitch(bool& enabled) {
    using namespace ImGida;
    const auto item = Behavior::Switch("audio", enabled, {.width = 120, .height = 36});
    if (!item.visible) return;
    const auto fill = Animate("audio-fill", enabled ? Color::Hex("#14695B") : Color::Hex("#404958"));
    Draw draw;
    draw.RoundedRect(item.bounds, fill, 6 * CurrentScale());
    draw.TextCentered(item.bounds, enabled ? "Audio on" : "Audio off", Color::Hex("#FFF"));
    if (item.focused || item.hovered)
        draw.Outline(item.bounds.Inset(CurrentScale()), CurrentTheme().focus, 6 * CurrentScale(), 2 * CurrentScale());
}
```

Drawing coordinates, bounds, radii and stroke widths are screen pixels. Multiply your own logical constants by the scale once. `Draw` supports text, images, lines, polylines, rectangles, circles, triangles, gradients and clipping. `Draw::Native()` returns the underlying `ImDrawList&` for advanced rendering. [Animated switch](USAGE.md#example-custombehavior)

## Motion and identity

Give each animation a stable ID in its current window and ID scope. `Animate` interpolates a float or color. Its first frame, reappearance after a gap, zero duration and disabled motion snap to the target. Subsequent frames advance using the host's frame delta. A reversal starts from the current value.

Set `theme.motion.enabled = false` for reduced motion, or set `.animated = false` on a control. Use `theme.motion.fast`, `normal`, `slow` and `easing` to tune transitions. The ID-taking `Progress` overload animates changes. The original overload shows the supplied value immediately. [Motion example](USAGE.md#example-custommotion)
