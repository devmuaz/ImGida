# ImGida architecture

**ImGida is a C++20 UI kit built on Dear ImGui.** It provides reusable, immediate-mode components with a shared design system. Applications can adopt one control at a time and keep their existing Dear ImGui windows, widgets and rendering setup.

A theme changes how existing widgets look. ImGida also defines what controls do, how they fit together and what state they expose. For example, a busy button blocks repeated activation, and a data table keeps rows selected as the user sorts and filters them. Both behaviors are part of the component API.

This document guides component design and review. See the [component catalog](COMPONENTS.md) for individual controls and the [host integration guide](DEVELOPMENT.md#link-from-a-host-application) for CMake setup.

## Where ImGida fits

| Layer                          | Responsibilities                                                                                                                      |
| ------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------- |
| Host application               | Creates the Dear ImGui context, drives the frame loop, supplies fonts and textures, owns application data and executes actions.       |
| ImGida                         | Provides component APIs, layout within components, visual states, interaction policies, composition and shared drawing helpers.       |
| Dear ImGui                     | Tracks items and IDs, processes input, manages focus and navigation, provides widgets and layout primitives, and produces draw lists. |
| Platform and renderer backends | Forward platform events and render Dear ImGui draw data using the host's graphics setup.                                              |

The library requires Dear ImGui 1.92.7 or newer. The [gallery](../gallery/main.cpp) is one host application. Its GLFW and OpenGL choices belong to the gallery. Applications linking `ImGida::ImGida` supply their own Dear ImGui target and backends. Built-in indicators are private to ImGida. The gallery links [Lucide separately](DEPENDENCIES.md) for application icons.

## Three ways to implement a component

Dear ImGui provides both complete widgets and lower-level primitives. ImGida chooses which to use based on the layout and behavior each component needs.

### 1. Draw a custom control

Use this approach when the control needs precise geometry, content placement or visual states. Preserve Dear ImGui's input and navigation behavior wherever possible.

[`Button`](../src/Button.cpp) measures the label, optional icon and keycaps, then fits them to the available width. It submits an `ImGui::InvisibleButton` with keyboard navigation enabled. Dear ImGui supplies the item rectangle, hover state and activation. ImGida draws the surface, text, border and indicators through the window draw list.

The component also decides what happens under pressure. It drops optional shortcut hints before truncating the label and suppresses activation while busy or disabled. The [public API](../include/ImGida/Button.hpp) exposes those choices through options and a per-frame activation result.

[Checkbox and Switch](../src/detail/ChoiceControl.cpp) share interaction handling while drawing different indicators. [Radio Group](../src/RadioGroup.cpp) shares selection and layout logic with other choices through [ChoiceStrip](../src/detail/ChoiceStrip.cpp).

### 2. Extend an existing Dear ImGui widget

Use this approach when an existing widget already handles important interaction details.

| ImGida component                                   | Dear ImGui mechanism                      | What ImGida adds                                                                     |
| -------------------------------------------------- | ----------------------------------------- | ------------------------------------------------------------------------------------ |
| [Input and Textarea](../src/detail/TextEditor.cpp) | `InputTextWithHint`, `InputTextMultiline` | Resizable string buffers, themed frames, focus and validation treatment, and sizing. |
| [Dialog and Alert Dialog](../src/detail/Modal.cpp) | `BeginPopupModal`                         | Panel layout, header and footer, scrollable content and dismissal rules.             |
| [Table](../src/detail/TableGrid.cpp)               | `BeginTable`                              | Shared grid layout, column styling, wrapping and row sizing.                         |
| [Menu items](../src/Menu.cpp)                      | `Selectable`                              | Icons, checkmarks, shortcuts, destructive actions and menu-closing behavior.         |

Keeping text editing in Dear ImGui preserves selection, undo, clipboard handling and integration with the host's input method. ImGida can improve the field's presentation without maintaining a second editor.

### 3. Compose a higher-level component

Use this approach when users need several controls to work together.

[`DataTable`](../src/DataTable.cpp) combines Input, Button, Checkbox, Dropdown Menu and the shared table grid. It filters, sorts and paginates a view of borrowed rows. The caller keeps a [`DataTableState`](../include/ImGida/DataTable.hpp) across frames. Selection uses stable row IDs, so sorting preserves the connection between a checkmark and its record.

A column opts into sorting with `DataTableColumn::sortable`. A host can also enable sorting across all data columns with `DataTableOptions::sortAll`. The host supplies any domain-specific comparison and row actions.

Command, Combobox, Input Group and Attachment also coordinate multiple pieces of UI. A composite component may use all three implementation approaches internally.

## The design system in code

The [gallery](USAGE.md) has 301 examples across 48 topics. Application code can compose an entire window from public ImGida callbacks. The host initializes Dear ImGui, starts and renders frames, and owns model data and platform services.

Each component enters a [ComponentScope](../src/Style.cpp) before measuring its available space. The scope advances the active layout once, suspends it during the component's internal work, resolves the theme and restores the parent on exit. Anchored overlays can opt out of consuming space. Nested layouts use the current context and window. Wrap stores measured widths between frames so callbacks never have to run twice for measurement.

[Styles](CUSTOMIZATION.md) merge explicit values and state rules separately. `ThemeScope` borrows a theme. `StyleScope` stores a partial override. The component resolves those properties into a local palette and metrics so effects stay scoped. [Behavior](../include/ImGida/Behavior.hpp) exposes the same input primitives to user controls. [Draw](../include/ImGida/Draw.hpp) submits geometry to a draw list in screen coordinates. [Motion](../src/Motion.cpp) keeps transition state in the window's ID-scoped storage.

| Concern               | How to use it                                                                                                                                                                                                          |
| --------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Colors and themes     | Copy `LightTheme()` or `DarkTheme()`, customize semantic colors such as `surface` and `mutedText`, then select the theme with a nested [ThemeScope](../src/Theme.cpp). Keep the theme alive for the scope's lifetime.  |
| Typography and sizing | The gallery uses Geist. The host supplies the active font and can set `Theme::mediumFont`. [ThemeMetrics](../include/ImGida/Theme.hpp) defines shared heights, padding, gaps and radii in logical pixels.              |
| Icons                 | Pass a [Lucide callback](GUIDE.md#use-icons) or a custom [Icon callback](../include/ImGida/Icon.hpp). The callback receives a draw list, center, scaled diameter and foreground color.                                 |
| Motion and feedback   | Use [Spinner](../include/ImGida/Spinner.hpp) for indeterminate progress. Marker and Attachment can animate text independently of the underlying operation. The application decides when work begins and ends.          |
| Keyboard and focus    | Enable keyboard navigation in the host. Use stable IDs and preserve visible focus when customizing interactive controls. [Kbd](../include/ImGida/Kbd.hpp) displays key hints while the host handles shortcut bindings. |

## Six design principles

These principles apply to new components and changes to existing ones.

1. **Own the design language.** Start with the semantic colors, typography and logical dimensions in [Theme](../include/ImGida/Theme.hpp). Use shared sizes, icon conventions and interaction states. Apply scale once. Check both light and dark themes. Compare new controls with the existing [gallery examples](../gallery/examples).
2. **Reuse proven infrastructure.** Prefer Dear ImGui's public APIs for item registration, editing, navigation, clipping, popups and draw lists. Keep the host in control of the context, event loop and backends.
3. **Own component behavior where it matters.** Define activation, focus, disabled states, dismissal and state changes from the user's perspective. For example, [Dialog](../src/Dialog.cpp) allows backdrop dismissal while [Alert Dialog](../src/AlertDialog.cpp) keeps the confirmation open.
4. **Prioritize composition.** Build larger controls from existing components. Offer synchronous content slots or icon callbacks when callers need custom content. Share a behavior once it serves multiple controls. [Marker](../src/Marker.cpp) and [Attachment](../src/Attachment.cpp) both expose `.shimmer` and use the same drawing helper.
5. **Preserve interoperability.** Support ordinary Dear ImGui widgets before, inside and after ImGida controls. Scope IDs, style changes, clipping, fonts and disabled state. Restore host settings when the call returns, including on early exits.
6. **Keep the public API independent of implementation details.** Express caller intent through documented options, state and results. Keep drawing algorithms and internal widget IDs private. A change to the primitive used inside a control should leave its caller's code intact.

## Using ImGida and Dear ImGui together

Call this function once per frame inside an active Dear ImGui window. The application keeps `updatesEnabled` alive across frames and handles the save request.

```cpp
#include <ImGida/Button.hpp>
#include <ImGida/Field.hpp>
#include <ImGida/Theme.hpp>
#include <imgui.h>

bool DrawPreferences(bool& updatesEnabled, bool saving) {
    ImGida::ThemeScope theme{ImGida::LightTheme()};

    ImGida::Field("updates", "Automatic updates", [&] {
        ImGui::Checkbox("Enabled", &updatesEnabled);
    }, {.disabled = saving});

    return ImGida::Button("save", "Save changes", {
        .state = saving ? ImGida::ButtonState::Busy : ImGida::ButtonState::Ready,
    });
}
```

The field calls its content immediately. The embedded checkbox inherits the field's ID scope and disabled state. The button has its own stable ID and returns `true` on activation. The application starts the save operation and passes its progress back through `saving`.

Enable `ImGuiConfigFlags_NavEnableKeyboard` in the host for keyboard traversal. Keep IDs stable when labels change, and scope repeated controls by persistent record IDs. The host also binds any shortcuts displayed as keycaps.

## Public and private boundaries

- **Public API** lives in [include/ImGida](../include/ImGida). Applications can include individual headers or [ImGida.hpp](../include/ImGida/ImGida.hpp). [Composition.hpp](../include/ImGida/Composition.hpp) defines reusable content slots, orientation and borrowed options.
- **Component implementations** live in [src](../src). Keep a helper local to its component while it has a single consumer.
- **Shared internals** live in [src/detail](../src/detail). Reuse these for common editing, popup, menu, table and drawing behavior. Applications should only need installed public headers.
- **Future public primitives** should address a concrete need for application-defined components. Before exposing a helper, define its state ownership, lifetime, scaling, interaction and compatibility guarantees. Add a public example and a test for those guarantees.

## Component review checklist

- [ ] Identify which behavior comes from Dear ImGui, which belongs to ImGida and which decisions stay with the host.
- [ ] Choose a custom control, an extended widget or a composition. Check for existing shared helpers and public options first.
- [ ] Document stable IDs, borrowed data, callbacks, return values and any state the caller keeps across frames.
- [ ] Check both themes, scaled layouts, narrow widths, long labels and relevant interaction states.
- [ ] Exercise pointer and keyboard input, including disabled controls and focus or dismissal behavior where applicable.
- [ ] Mix the control with ordinary Dear ImGui widgets and verify that surrounding controls retain their IDs and behavior. See [ImGuiInterop.cpp](../tests/integration/ImGuiInterop.cpp).
- [ ] Follow the [source layout](DEVELOPMENT.md#source-layout), update the [catalog](COMPONENTS.md) and provide a [gallery example](../gallery/examples) that uses only the public API.
- [ ] Run the relevant [build, interaction and quality checks](DEVELOPMENT.md#development-tools). Verify public API changes from a consuming application.
