# ImGida integration guide

[Browse all component previews and C++ examples](USAGE.md) or use the links below for API behavior, state management, and customization.

After [linking ImGida](DEVELOPMENT.md#link-from-a-host-application), submit controls once per frame inside an ImGida `Window` or an existing Dear ImGui window. Keep application data and actions in the host. The snippets below assume those values and actions are in scope.

Use `<ImGida/ImGida.hpp>` to include the full catalog. The public headers document defaults, return values, ownership, and component-specific options. [Component status and verification](COMPONENTS.md)

- **Application UI** · [Customization](#use-customization) · [Windows](#use-window) · [Layout](#use-layout) · [Typography](#use-typography) · [Sidebar](#use-navigation) · [Splitter](#use-splitter) · [Form helpers](#use-forms) · [Disclosure](#use-disclosure) · [Feedback](#use-feedback)
- **Actions and choices** · [Button](#use-button) · [Button Group](#use-button-group) · [Checkbox and Switch](#use-checkbox-and-switch) · [Toggle](#use-toggle) · [Toggle Group](#use-toggle-group) · [Select](#use-select) · [Combobox](#use-combobox) · [Radio Group](#use-radio-group)
- **Forms** · [Label](#use-label) · [Input](#use-input) · [Textarea](#use-textarea) · [Input Group](#use-input-group) · [Input OTP](#use-input-otp) · [Field](#use-field)
- **Display** · [Badge](#use-badge) · [Spinner](#use-spinner) · [Separator](#use-separator) · [Alert](#use-alert) · [Attachment](#use-attachment) · [Avatar](#use-avatar) · [Empty](#use-empty) · [Item](#use-item) · [Kbd](#use-kbd) · [Marker](#use-marker) · [Progress](#use-progress) · [Table](#use-table) · [Data Table](#use-data-table)
- **Navigation** · [Breadcrumb](#use-breadcrumb) · [Command](#use-command) · [Menubar](#use-menubar) · [Tabs](#use-tabs)
- **Overlays** · [Alert Dialog](#use-alert-dialog) · [Context Menu](#use-context-menu) · [Dialog](#use-dialog) · [Dropdown Menu](#use-dropdown-menu) · [Hover Card](#use-hover-card) · [Popover](#use-popover) · [Tooltip](#use-tooltip)
- **Customization** · [Icons](#use-icons) · [Themes](#use-a-theme) · [Interactive states](#inspect-interactive-states) · [Form example](#compose-a-form)

## Use Customization

Start with the [five levels of customization](CUSTOMIZATION.md) or try the [Theme Playground](PLAYGROUND.md). Choose light or dark, edit a live preset, then copy the generated C++. See [migration from v0.1.0](MIGRATION.md) when updating an existing application.

## Use Window

Use `Workspace` to fill the viewport work area, or `Window` and `ChildWindow` to scope contents to a named window. The host starts the frame. ImGida pairs window begin and end calls and skips the contents when collapsed. [Window example](LAYOUT.md#compose-a-window)

Call [`IsWindowAppearing()`](../include/ImGida/Window.hpp) inside the content callback to initialize a window each time it opens. For example, pass `.focusEditor = ImGida::IsWindowAppearing()` to a dialog's `SearchField` so it takes focus once. A nested `ScrollArea` reports its own first frame. Query it inside the list to call `ScrollToItem()` once after submitting the selected row.

## Use Layout

Use `Stack` or `Row` for a simple sequence. Use `Flex` for fixed and growing columns, `Grid` for equal columns, and `Wrap` for content-sized items. Group content in `Card`, `Panel`, `Container` or `ScrollArea`. [Choosing a layout](LAYOUT.md#choose-a-layout)

## Use Typography

Set font roles on `theme.typography`. Use `Heading`, `Text`, `Paragraph`, `Caption`, `Code` and `Link` with optional alignment and wrapping. [Fonts and links](LAYOUT.md#set-type-and-handle-links)

## Use Navigation

Group selectable `NavigationItem` calls inside a scrollable `Sidebar` using `NavigationGroup`. Store the active page in your application. [Sidebar example](PATTERNS.md#a-resizable-sidebar)

## Use Splitter

Pass the preferred pane extent by reference and supply one callback per pane. Set `anchorSecond` for a fixed right or bottom pane. Choose `SplitterView::First` or `SplitterView::Second` to give one pane the full region while retaining its control IDs. Drag the divider or focus it and press the arrow keys. [Resizable panes](PATTERNS.md#a-resizable-sidebar)

## Use Forms

Give `FormRow` a label, a control callback and an optional description. It stacks the control below the label at narrow widths. For a variable-width control, supply `measureControl` to return the preferred width in logical pixels under the row's font. It takes precedence over `controlWidth` and the control is drawn once. `SearchField` and `NumberInput` own the editor interactions. [Responsive controls](PATTERNS.md#responsive-controls-and-optional-details)

[`PasswordField`](USAGE.md#example-formspasswordfield) edits a null-terminated character buffer in place. Pass a persistent `bool` initialized to `false` for visibility. Supply `showIcon` and `hideIcon` to use icon buttons with localized tooltips. Only text edits return true. Enter calls `onSubmit`. Cut and copy are disabled while masked. Undo and redo stay disabled in both modes.

When clearing or replacing the buffer outside the editor, increment `revision` so an active edit cannot restore the previous value. Set `revealed` to `false` separately to mask the new value.

## Use Disclosure

Use `Collapsible` for an independently toggled section or `Accordion` for grouped sections. Pass an open flag to control expansion or omit it to store the state by ID. Use `.defaultOpen = true` to start expanded. [Optional details](PATTERNS.md#responsive-controls-and-optional-details)

## Use Feedback

Use `Skeleton` to reserve space during loading. Use `Toast` to show a temporary confirmation. [Feedback example](PATTERNS.md#loading-and-confirmation)

## Use Button

Set `theme.controlSize = ImGida::Size::Compact` before creating a `ThemeScope` to use compact buttons, navigation items, tabs, choice controls and single-line fields throughout the scope. The default is `Size::Standard`. On controls that offer `.size`, set it explicitly to override the theme. Use `theme.ControlDimensions()` to read the default logical height and padding when reserving slots.

Use `ButtonWidth(label, options)` to measure the preferred width in logical pixels before allocating a slot. It includes the icon, padding and keycaps, and honors an explicit width.

```cpp
#include <ImGida/Button.hpp>

// Inside an active Dear ImGui window, once per frame.
if (ImGida::Button("save", "Save")) {
    SaveDocument();
}

if (ImGida::Button("export", "Export", {
        .size = ImGida::Size::Compact,
        .variant = ImGida::ButtonVariant::Outline,
        .state = exporting ? ImGida::ButtonState::Busy : ImGida::ButtonState::Ready,
        .width = 112.0f,
        .radius = ImGida::Radius::Full,
    })) {
    StartExport();
}
```

| Contract              | Behavior                                                                                                                                                                                                                                                                                                                                                                                                          |
| --------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Purpose and ownership | An action control. The host owns the action and its availability or progress. `Button` returns `true` in the activation frame.                                                                                                                                                                                                                                                                                    |
| Identity and label    | Use a stable ID unique within the current ImGui ID scope. The visible UTF-8 label can change independently. Use `ImGui::PushID` around repeated rows. IDs follow Dear ImGui's `###` convention, and labels display hash characters literally.                                                                                                                                                                     |
| Sizes                 | ExtraSmall, Compact, Standard, Large, and Comfortable start at 24, 28, 32, 36, and 40 logical pixels. Standard is the default. Taller host fonts expand the control as needed.                                                                                                                                                                                                                                    |
| Radius                | `Radius::Default` uses 80% of the theme radius for ExtraSmall and Compact and the full radius for other sizes. Both built-in themes give 8 and 10 logical pixels respectively. Choose `None`, `Small`, `Large`, or `Full` for square, tighter, rounder, or pill-shaped corners. A value such as `.radius = 6.0f` sets a custom logical radius. Rounding fits within the button bounds.                            |
| Variants              | Primary is the default for principal actions and uses a high-contrast fill. Secondary uses a muted fill. Outline uses a surface fill with a thin border. Ghost starts transparent and picks up a muted fill on hover. Destructive uses a tinted fill and Link underlines on hover.                                                                                                                                |
| States                | Ready controls have distinct hover and press treatments. Disabled shows a leading slashed circle. Busy displays a spinner at half opacity with the rest of the button. Set `iconPosition` to place it before or after the label. Supply an `icon` in both states to reserve room for the spinner. Both inactive states suppress activation and preserve the button's footprint for an unchanged label and layout. |
| Keyboard              | Enable `ImGuiConfigFlags_NavEnableKeyboard` in the host. Dear ImGui handles Tab, directional navigation, and Space or Enter activation. Keyboard focus leaves the button appearance unchanged.                                                                                                                                                                                                                    |
| Long labels           | Width defaults to the natural label width plus padding and any supplied icon. A positive `width` requests a width in logical pixels. Both respect the remaining content width. Labels stay on one line with an ellipsis and expose the full label in a tooltip.                                                                                                                                                   |

## Use Button Group

[`ButtonGroup`](../include/ImGida/ButtonGroup.hpp) joins related actions. Give each action a stable ID. The group defaults to horizontal outline buttons. Set `orientation` to `Orientation::Vertical` for a stack. The group returns the activated index, or `-1` when no action fired.

```cpp
#include <ImGida/ButtonGroup.hpp>

int ClipboardActions() {
    using namespace ImGida;
    constexpr Option actions[] = {{"copy", "Copy"}, {"paste", "Paste"}};
    return ButtonGroup("clipboard", actions, {
        .size = Size::Compact, .variant = ButtonVariant::Secondary, .separator = true,
    });
}
```

The `separator` option draws a line between filled buttons. Outline buttons already share an edge. Disabled options keep their place. Use Tab to focus an enabled action and Space or Enter to activate it.

For a [search field with a button](../gallery/examples/button_group/ButtonGroupInput.cpp) or a [currency picker with an amount](../gallery/examples/button_group/ButtonGroupSelect.cpp), pass a list of drawing callbacks. Each callback submits one control and handles its result. Use standard heights and specify the widths of controls before the last one. Keep the values in your application. A [dropdown](../gallery/examples/button_group/ButtonGroupDropdown.cpp) or [popover](../gallery/examples/button_group/ButtonGroupPopover.cpp) in the last slot opens against the right edge.

Use `ButtonGroup(id, actions, more)` to attach an ellipsis menu to a horizontal group. Handle the menu items in the `more` callback. Opening the menu returns `-1`. [Button Group example](../gallery/examples/button/ButtonGrouped.cpp)

## Use Badge

Pass a label for a static badge. Add a stable ID before the label for an action that returns `true` on click or keyboard activation. Badges use the six `ButtonVariant` styles and start at 20 logical pixels high. Hover a shortened label to read the full text.

```cpp
#include <ImGida/Badge.hpp>
#include <Lucide/ImGui/BadgeCheck.hpp>
#include <ImGida/Spinner.hpp>

void DrawStatus() {
    using namespace ImGida;
    Badge("Verified", ButtonVariant::Secondary, Lucide::ImGui::BadgeCheck);
    Badge("Syncing", ButtonVariant::Secondary, SpinnerIcon, IconPosition::Trailing);
    if (Badge("inbox", "3 unread")) {
        // Open the inbox in your application.
    }
}
```

## Use icons

ImGida draws built-in indicators automatically. For application icons, pass a custom `ImGida::Icon` or [link the optional Lucide adapter](DEPENDENCIES.md#application-icons). The examples using `<Lucide/ImGui/...>` require `Lucide::ImGui`. Include one header per icon.

```cpp
#include <ImGida/Button.hpp>
#include <Lucide/ImGui/Download.hpp>

if (ImGida::Button("export", "Export", {.icon = Lucide::ImGui::Download})) {
    ExportDocument();
}
```

Use `IconPosition::Trailing` to put the icon after the label. An empty label gives an icon-only button. Set `.showDisabledIcon = false` to keep its glyph visible when disabled. Badge, Toggle, menu items, and collection options accept the same `ImGida::Icon` callback. Use `ImGida::DrawIcon(Lucide::ImGui::Download, 16)` to place a non-interactive icon in a content slot. Its size is in logical pixels and its default color is the current theme's text color.

A custom icon receives the target draw list, center in screen coordinates, **already-scaled** diameter, and foreground including alpha. Draw inside that square. The component handles layout, input, and state colors. Existing code using `ButtonIcon` remains source-compatible. [Icon API](../include/ImGida/Icon.hpp)

## Use Checkbox and Switch

Set `.wrapLabel = true` to fill the row, wrap a long label and make every line clickable.

```cpp
#include <ImGida/Checkbox.hpp>
#include <ImGida/Switch.hpp>

if (ImGida::Checkbox("include-attachments", "Include attachments", includeAttachments)) {
    SavePreferences();
}

if (ImGida::Switch("notifications", "Notifications", notificationsEnabled, {
        .size = ImGida::Size::Compact,
        .disabled = settingsLocked,
    })) {
    SavePreferences();
}
```

| Contract           | Behavior                                                                                                                                                                                                                                                           |
| ------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Purpose            | Checkbox selects or deselects an option. Switch turns an immediate setting on or off and places its thumb on the corresponding side of the track.                                                                                                                  |
| Values             | Both update the caller's `bool&` and return `true` in the change frame. Checkbox also accepts `CheckState&` for `Unchecked`, `Checked`, or `Indeterminate`. Activating an indeterminate checkbox checks it. The host sets the indeterminate state when applicable. |
| Sizes and states   | `ToggleOptions` selects ExtraSmall, Compact, Standard, Large or Comfortable. Both controls support `.invalid` for validation. Disabled takes precedence.                                                                                                           |
| Mouse and keyboard | The indicator and label share one hit target and ID. Use Tab, then Space or Enter. Disabled controls skip tab navigation and leave the value as-is.                                                                                                                |
| Labels             | Pass a stable ID and a UTF-8 label. Long labels truncate with an ellipsis and expose the full text in a tooltip. An empty label draws the indicator by itself.                                                                                                     |

The caller decides when to show an error. For example, a form can require acceptance after the first submission attempt.

```cpp
(void)ImGida::Checkbox("terms", "Accept terms and conditions", accepted,
                          {.invalid = submitted && !accepted});
```

The [Description example](../gallery/examples/checkbox/CheckboxDescription.cpp) uses `FieldDescription` from `<ImGida/Field.hpp>` to wrap helper text below the label. The standard box is 16 logical pixels wide and `theme.metrics.checkboxGap` defaults to 8.

### Switch fields and choice cards

Enable `SwitchFieldOptions::fullRow` to include the description in the switch target without drawing a card.

`Switch` draws the track before its label with an 8 px gap by default. The standard track measures 32 × 18.4 logical pixels. Pass `{.size = ImGida::Size::ExtraSmall}` for the small 24 × 14 track.

`SwitchField` places the track on the right. Its description wraps below the label. The default width is 384 logical pixels, capped at the available space. Set `.width = 0` to fill the row.

```cpp
#include <ImGida/Switch.hpp>

if (ImGida::SwitchField("sharing", "Share across devices", shared, {
        .description = "Sync your focus settings across devices.",
        .card = true,
        .control = {.disabled = settingsLocked}
    })) {
    SavePreferences();
}
```

The plain field leaves its helper text outside the hit target. A [choice card](../gallery/examples/switch/SwitchChoiceCard.cpp) makes the whole surface clickable with one keyboard stop. Pass size, disabled and invalid settings through `.control`. Both forms update the caller's `bool` and report changes on the activation frame.

[Checkbox examples](../gallery/examples/checkbox) · [Switch examples](../gallery/examples/switch)

## Use Label

[`Label`](../include/ImGida/Label.hpp) draws literal UTF-8 text and wraps it to the available width. It returns `true` on a left mouse press. To focus an editor from its label, request focus immediately before drawing the editor.

```cpp
#include <ImGida/Input.hpp>
#include <ImGida/Label.hpp>
#include <imgui.h>

void ContactEmail(std::string& email, bool locked) {
    if (ImGida::Label("Email address", locked))
        ImGui::SetKeyboardFocusHere();
    (void)ImGida::Input("email", email, {.disabled = locked});
}
```

The editor is the keyboard stop. A disabled label is muted and ignores clicks. Pass the same disabled state to its control. Use separate ImGui ID scopes for repeated labels. [Field](../include/ImGida/Field.hpp) handles the focus request automatically for the first control in its slot.

## Use Spinner

Show [Spinner](../include/ImGida/Spinner.hpp) while a task is pending. The host starts and stops the work. The indicator has no keyboard stop and rotates once per second using ImGui frame time.

```cpp
#include <ImGida/Spinner.hpp>
#include <Lucide/ImGui/Loader.hpp>

ImGida::Spinner();                            // 16 logical pixels
ImGida::Spinner(24);                          // Larger arc
ImGida::Spinner(16, Lucide::ImGui::Loader); // Rotating spokes
```

Pass a static `ImGida::Icon` to rotate a custom glyph. Use the already animated `ImGida::SpinnerIcon` in [badges](../gallery/examples/spinner/SpinnerBadge.cpp) and other icon slots. For a [busy button](../gallery/examples/spinner/SpinnerButton.cpp), set `ButtonState::Busy` to suppress repeat clicks. A spinner alone leaves surrounding controls interactive.

## Use Separator

[`Separator`](../include/ImGida/Separator.hpp) draws a divider in the theme's border color. It occupies layout space without taking focus. By default a horizontal divider fills the remaining width and a vertical divider uses the current text line height.

```cpp
#include <ImGida/Separator.hpp>

ImGida::Separator();

ImGui::TextUnformatted("Blog");
ImGui::SameLine();
ImGida::Separator(ImGida::Orientation::Vertical);
ImGui::SameLine();
ImGui::TextUnformatted("Docs");
```

Pass a length in logical pixels to span taller content, as in the [two-line menu](../gallery/examples/separator/SeparatorMenu.cpp). The theme scale applies to both the explicit length and the one-pixel thickness.

## Use Toggle

[`Toggle`](../include/ImGida/Toggle.hpp) updates a caller-owned `bool` and returns `true` on the frame it changes. Click the toggle or use Tab to focus it and Space or Enter to change it.

```cpp
#include <ImGida/Toggle.hpp>
#include <Lucide/ImGui/Bookmark.hpp>

bool DrawBookmark(bool& bookmarked) {
    return ImGida::Toggle("bookmark", "Bookmark", bookmarked,
                             ImGida::ToggleVariant::Outline,
                             {.size = ImGida::Size::Compact},
                             Lucide::ImGui::Bookmark);
}
```

The default variant starts transparent. Use `ToggleVariant::Outline` for a visible border. Leave the label empty for a square icon toggle. Long labels use an ellipsis and a tooltip. Set `.disabled = true` to preserve the current selection and skip the toggle during keyboard navigation.

## Use Toggle Group

[`ToggleGroup`](../include/ImGida/ToggleGroup.hpp) accepts either an index for single selection or one byte per item for independent toggles. The caller owns the values. Both overloads return true on the frame a value changes.

```cpp
#include <ImGida/ToggleGroup.hpp>

bool DrawCallFilter(int& selected) {
    using namespace ImGida;
    constexpr Option calls[] = {{"all", "All"}, {"missed", "Missed"}};
    return ToggleGroup("calls", calls, selected, Orientation::Horizontal,
                       {.variant = ToggleVariant::Outline});
}
```

Initialize `selected` to zero for All or to `-1` for no selection. Activating the selected item clears it. For [multiple selection](../gallery/examples/toggle_group/ToggleGroupVertical.cpp), pass a `std::uint8_t` array or span with one entry per option. An entry of one means pressed.

- Click or press Space or Enter to toggle. Arrow keys along the group axis, Home and End move focus. Disabled items are skipped.
- Choose `Orientation::Vertical` for a stack. Set `spacing` in logical pixels, or use zero for joined edges. Set `disabled` on the group to lock all values.
- Use `itemSize`, `radius` and `drawItem` for [custom cards](../gallery/examples/toggle_group/ToggleGroupCustom.cpp). The callback draws inside the current item rectangle. ImGida handles clipping, focus and activation. The gallery passes four host-owned fonts in Light, Regular, Medium and Bold order.

## Use Input

[`Input`](../include/ImGida/Input.hpp) edits a caller-owned UTF-8 string and returns true on the frame the text changes. Click or Tab to focus. Dear ImGui handles selection, scrolling, undo and clipboard operations. Pass `.onSubmit` to `Input` or `SearchField` to handle Enter independently of text edits. Use `.invalid` to mark a query that cannot be evaluated.

```cpp
#include <ImGida/Input.hpp>

bool DrawUsername(std::string& username) {
    return ImGida::Input("username", username, {.placeholder = "Enter your username"});
}
```

For fixed-capacity UTF-8 text, pass a writable character array or a `std::span<char>` covering the entire buffer. Keep the storage across frames and reserve one byte for the null terminator. For example, `char code[3] = {};` holds two ASCII letters. Call `ImGida::Input("code", code, {.placeholder = "US"})` to edit it in place. A multibyte character must fit in full.

The default width fills the row. Set `.width` in logical pixels for a fixed width. Use `.readOnly` to prevent edits and `.disabled` to block interaction. Setting `.password = true` masks the text and disables cut and copy. The caller's string or fixed-capacity buffer still holds plain text.

- [Field](../gallery/examples/input/InputField.cpp) associates a clickable label with the editor. Its helper text wraps to fit the available width.
- [Required](../gallery/examples/input/InputRequired.cpp) sets `FieldOptions::required` for the asterisk. Your application decides when validation runs. Set `.invalid` on both Field and Input to highlight the label and border together.
- [FileInput](../gallery/examples/input/InputFile.cpp) takes a stable ID and display name. On click, Space or Enter it returns true so the host can open a picker. The host owns the selected path and decides what to do with the file.
- [Input Group](../gallery/examples/input/InputAddons.cpp) places content inside the border. [Button Group](../gallery/examples/input/InputButtonGroup.cpp) joins the editor to an action with a shared edge.

Adjust `Theme::inputFocusBorder` to change the focus color. `ThemeMetrics::fieldLabelPaddingY` controls the space above and below stacked labels. Dialogs use compact labels.

## Use Textarea

For [read-only output](../gallery/examples/textarea/TextareaOutput.cpp), call `TextOutput("output", text, options)` with a persistent UTF-8 string. Set `options.scroll = TextScroll::Bottom` only when new output arrives so the reader can scroll back. To bring a match into view without taking focus, pass `.reveal = TextRange{begin, end}` on the search frame. The byte offsets include the start and exclude the end. Add `.select = true` to focus and select the match for copying. A font supplied through `.style.font` applies just to the output.

[`Textarea`](../include/ImGida/Textarea.hpp) edits multiline UTF-8 text. Enter inserts a newline and Tab moves to the next control. Long lines wrap, and the editor scrolls vertically when the text exceeds its height.

```cpp
#include <ImGida/Textarea.hpp>

bool DrawMessage(std::string& message, float& height) {
    return ImGida::Textarea("message", message,
        {.placeholder = "Type your message here."},
        {.height = height, .maxHeight = 176});
}
```

Initialize the caller's height to 64 logical pixels and keep it across frames. Dragging the lower-right grip updates that height. Only a text edit returns true. For a fixed height, pass a number as the fourth argument or omit it to use 64. Read-only editors still allow selection and resizing. Disabled editors block both.

Use [Field](../gallery/examples/textarea/TextareaField.cpp) with `.descriptionAbove = true` to place a hint between the label and the editor. For [validation](../gallery/examples/textarea/TextareaInvalid.cpp), pass the same `.invalid` flag to both controls. The label and border change together. Focus uses the theme's border color without an outer shadow.

## Use Input Group

`Input` and `InputGroup` accept a `filter` predicate on each typed or pasted Unicode code point. For example, `.filter = [](char32_t c) { return c >= '0' && c <= '9'; }` accepts decimal digits. Validate the whole value separately before submitting the form.

[`InputGroup`](../include/ImGida/InputGroup.hpp) draws one border around the editor and its add-ons. The editor reports text edits. A button or menu handles its own activation inside its slot.

```cpp
#include <ImGida/InputGroup.hpp>
#include <Lucide/ImGui/Search.hpp>
#include <ImGida/Theme.hpp>

bool DrawSearch(std::string& query, const ImGida::Theme& theme) {
    return ImGida::InputGroup("find", query, {.placeholder = "Search..."}, {
        .leading = [&] { ImGida::DrawIcon(Lucide::ImGui::Search, 16, theme.mutedText); },
    });
}
```

| Align example                                                             | InputGroupSlots member | Placement                                                |
| ------------------------------------------------------------------------- | ---------------------- | -------------------------------------------------------- |
| [inline-start](../gallery/examples/input_group/InputGroupInlineStart.cpp) | `leading`              | Before the editor                                        |
| [inline-end](../gallery/examples/input_group/InputGroupInlineEnd.cpp)     | `trailing`             | After the editor, with space reserved by `trailingWidth` |
| [block-start](../gallery/examples/input_group/InputGroupBlockStart.cpp)   | `above`                | Full-width header                                        |
| [block-end](../gallery/examples/input_group/InputGroupBlockEnd.cpp)       | `below`                | Full-width footer                                        |

Set `trailingWidth` to the suffix width. Use `addonInset` to adjust both inline edges or `trailingInset` to override only the right edge. Without an override, the right edge follows `addonInset`, which defaults to 10 logical pixels.

For equal top, bottom and right margins, subtract the add-on height from the row height and divide by two. The gallery uses these values for a 32-pixel row.

| Suffix                                                                                                                         | Height | Right inset |
| ------------------------------------------------------------------------------------------------------------------------------ | -----: | ----------: |
| [Inline button](../gallery/examples/input_group/InputGroupButton.cpp)                                                          |     22 |           5 |
| [Keyboard shortcut](../gallery/examples/input_group/InputGroupKbd.cpp)                                                         |     20 |           6 |
| [Icon](../gallery/examples/input_group/InputGroupIcon.cpp) or [spinner](../gallery/examples/input_group/InputGroupSpinner.cpp) |     16 |           8 |

The [Dropdown example](../gallery/examples/input_group/InputGroupDropdown.cpp) passes a custom trigger to [`DropdownMenu`](../include/ImGida/DropdownMenu.hpp). The callback receives the open state and returns the button's activation. Set `PopoverAlign::End` and add the inset to both offsets to align the panel to the field's right edge and keep a 4-pixel gap below it.

Use [`PopoverAtLastItem`](../include/ImGida/Popover.hpp) immediately after the trigger. Pass `PopoverOptions` to set width, corner radius, alignment and offsets. The info button uses `PopoverAlign::Start` with a horizontal offset of −9 and a gap of 11 logical pixels. `PopoverHeader` renders a medium-weight heading and wraps the description.

Set `multilineHeight` in logical pixels for a wrapping textarea. To focus the editor from a [keyboard shortcut](../gallery/examples/input_group/InputGroupKbd.cpp), set `focusEditor` on the shortcut frame. Clicking a passive add-on also requests editor focus. Disabled groups block all interaction. A read-only editor still allows actions such as Copy.

For read-only links, paths and identifiers, use [`CopyField`](../gallery/examples/input_group/InputGroupButton.cpp). Its button copies the entire value even when the editor shows only part of it. The check mark lasts up to 1.5 seconds and clears when the value changes. Users can also select and copy a substring with the keyboard. Set `copyLabel` and `copiedLabel` to localize the tooltips.

For a standalone copy action, use [`CanCopyToClipboard()`](../include/ImGida/Clipboard.hpp) to check whether the host provides a clipboard writer. `CopyToClipboard(text)` accepts a UTF-8 string view and returns true when it calls the writer. It skips empty text and ranges containing a null character.

For a [custom editor](../gallery/examples/input_group/InputGroupCustom.cpp), pass an `InputGroupControl` in place of the string. Its `ImVec2` argument is already scaled. Submit the editor as the last item and return its edit result. The group uses the item's focus state for its shared border. Your callback owns the buffer and editing behavior.

## Use Input OTP

[`InputOTP`](../include/ImGida/InputOTP.hpp) edits one caller-owned string. A two-argument call draws six numeric slots. Pass options for a different length, grouping, character filter or validation state.

```cpp
#include <ImGida/InputOTP.hpp>

bool DrawVerificationCode(std::string& code, bool invalid) {
    return ImGida::InputOTP("verification", code, {
        .groupSize = 3,
        .pattern = ImGida::OTPPattern::Alphanumeric,
        .invalid = invalid,
    });
}
```

The return value reports an edit in this frame. The host decides when to validate the code. Supply up to `length` matching ASCII characters. The built-in filters accept digits or letters and digits, preserving case. A custom predicate such as `[](char c) { return c >= 'A' && c <= 'F'; }` can restrict the printable ASCII set further.

- `groupSize = 2` splits six slots into three pairs. The numeric shorthand `InputOTP("code", code, 6, 2)` preserves its single split after the second slot.
- Click a filled slot to replace its character. Drag or use Shift and arrow keys to select across groups. Tab visits the editor once. Copy omits the dashes. Paste filters unsupported characters and a full-length paste replaces the code.
- `slotSize` defaults to 32 × 32 logical pixels. The [form](../gallery/examples/input_otp/InputOTPForm.cpp) uses 44 × 48 slots and a 40-pixel separator. Widths shrink with the available space. Leave enough room for one glyph per slot.
- `disabled` dims the control and skips editing. `invalid` highlights each group independently of the stored string.

## Use Field

[`Field`](../include/ImGida/Field.hpp) associates a label with a control. Click the label to move keyboard focus to the first control in the callback. The callback runs in the current frame. Keep the values and validation rules in your application.

```cpp
#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>

void Address(std::string& street, std::string& city, std::string& postal) {
    using namespace ImGida;
    FieldSet("address", "Address Information", [&] {
        Field("street", "Street Address", [&] {
            (void)Input("value", street);
        }, {.description = "Include the apartment number if applicable."});

        FieldRow("location", {
            {"city", "City", [&] { (void)Input("value", city); }},
            {"postal", "Postal Code", [&] { (void)Input("value", postal); }},
        });
    });
}
```

- `FieldGroup` stacks fields and actions with a configurable gap of 20 logical pixels by default. Use `Separator()` between sections. `FieldSet` adds a legend and optional description.
- `FieldRow` gives each `FieldColumn` equal width with a 16-pixel gap. If a column would be narrower than 96 logical pixels, the fields stack in order. Both dimensions are configurable. Keep column IDs unique within the row.
- Set `.descriptionAbove = true` to put help above an editor. Use `.error` for validation feedback and set `.invalid` on both the field and its editor for matching colors.
- [RadioCards](../gallery/examples/field/FieldChoiceCard.cpp) displays a single choice with a trailing indicator and wrapped description. Click the card or use Up, Down, Home and End to select an enabled option. The same index works with `RadioGroup`.

See [all 11 Field previews](COMPONENTS.md#field) for more combinations, including a custom range control.

## Use Select

Use `.fitContent = true` to size the trigger to its current selection and `.fitPopup = true` to size the popup independently. Explicit widths take priority. Set `Option::dotColor` to show a status dot beside the label in the trigger and menu. Both measurements include the dot. Supply `trigger` or `item` renderers to customize painting, and `footer` for extra controls. [Picker slots](USAGE.md#example-custompicker)

[`Select`](../include/ImGida/Select.hpp) picks one item from a list. Keep a zero-based index across frames and initialize it to `-1` to display the placeholder. The function returns true only when the index changes.

```cpp
#include <ImGida/Select.hpp>

bool ChooseFruit(int& selected) {
    constexpr ImGida::Option fruits[] = {
        {"apple", "Apple"}, {"banana", "Banana"}, {"berry", "Blueberry"},
    };
    return ImGida::Select("fruit", fruits, selected, "Select a fruit", 192,
                             {.clearable = true});
}
```

- Click or press Space, Enter or Down to open. Use arrows or type a prefix to find an option. Enter selects it and Escape closes the popup. With `.clearable = true`, choosing the placeholder restores `-1`.
- The selected row aligns with the trigger when space permits. Set `.alignSelected = false` to anchor the list below or above it. A zero trigger width fills the row. By default the popup matches the trigger width.
- Keep IDs unique across the entire list. A change in `Option::group` starts a section. Use `.groupSeparators = true` to draw dividers. Long lists scroll with the wheel, keyboard or by hovering the edge arrows. `maxPopupHeight` defaults to 320 logical pixels.
- Set `.disabled = true` on an individual option or on the entire control. For [validation feedback](../gallery/examples/select/SelectInvalid.cpp), set `.invalid` on the trigger and its containing field. The application decides when to clear the error.

Use [`SelectField`](../gallery/examples/forms/FormsResponsive.cpp) to place a Select beside a title and description. The trigger fits its current label or placeholder, the popup fits its longest option by default, and the control moves below the text on narrow rows. For a custom layout, call `SelectTriggerWidth(choices, selected, placeholder, options)` to measure the trigger in logical pixels.

Use `PickerButton("resource", value, {.placeholder = "Choose a resource"})` to open a custom selection dialog. Set the dialog's open flag when the button returns true. Supply `icon` and `trailingIcon` to identify the resource and action.

See [the six Select previews](COMPONENTS.md#select) for alignment, scrolling and field states.

## Use Combobox

[`Combobox`](../include/ImGida/Combobox.hpp) filters the list as you type. Keep the selected index and the temporary search string across frames. Start with `-1` for no selection. The function returns true when the selection changes.

```cpp
#include <ImGida/Combobox.hpp>

bool ChooseRenderer(int& selected, std::string& query) {
    constexpr ImGida::Option renderers[] = {
        {"opengl", "OpenGL"}, {"vulkan", "Vulkan"}, {"metal", "Metal"},
    };
    return ImGida::Combobox("renderer", renderers, selected, query,
                               "Select a renderer", 216, {.showClear = true});
}
```

- Type part of an option or group name. Use the arrow keys and Enter to choose, or Escape to cancel. Reopening shows the full list. Set `.autoHighlight = true` to highlight the first enabled match while typing.
- For [multiple selection](../gallery/examples/combobox/ComboboxMultiple.cpp), pass one `std::uint8_t` per option. Set each byte to zero or one. Selected items appear as chips inside the input. Click a chip to remove it or press Backspace when the query is empty.
- Set `.popup = true` for a [button with search inside the popup](../gallery/examples/combobox/ComboboxPopup.cpp). Use `Option::description` for a second line or `Option::group` for headings. The [gallery](COMPONENTS.md#combobox) also covers inline icons and validation.

## Use Radio Group

[`RadioGroup`](../include/ImGida/RadioGroup.hpp) lets the user select one option. Keep a zero-based index across frames or start with `-1` for no selection. The function returns true when the index changes. Choosing the current item again preserves the selection.

```cpp
#include <ImGida/RadioGroup.hpp>

bool ChooseSpacing(int& selected) {
    constexpr ImGida::Option sizes[] = {
        {"default", "Default"},
        {"comfortable", "Comfortable"},
        {"compact", "Compact"},
    };
    return ImGida::RadioGroup("spacing", sizes, selected,
                                 ImGida::Orientation::Vertical,
                                 {.spacing = 8, .labelGap = 12});
}
```

- Click the indicator, label or description. Use the arrow keys along the group axis to move between enabled choices. Home and End select the first and last enabled choices.
- Set `Option::description` to add [wrapped helper text](../gallery/examples/radio_group/RadioGroupDescription.cpp). Use [`RadioCards`](../gallery/examples/radio_group/RadioGroupChoiceCard.cpp) with the same options and index for full-width clickable cards.
- Set `Option::disabled` to lock one choice or `RadioGroupOptions::disabled` to lock them all. The [Invalid example](../gallery/examples/radio_group/RadioGroupInvalid.cpp) clears its error when the selection changes.

See [all six Radio Group previews](COMPONENTS.md#radio-group).

## Use Alert

[`Alert`](../include/ImGida/Alert.hpp) shows an inline message that wraps to fit the available width. Give each alert a stable ID. Pass an empty action callback when you only need an icon.

```cpp
#include <ImGida/Alert.hpp>
#include <ImGida/Icon.hpp>
#include <Lucide/ImGui/CircleCheck.hpp>

void SavedNotice() {
    using namespace ImGida;
    Alert("saved", "Account updated successfully", "Your profile changes are live.",
          AlertVariant::Default, {}, [] { DrawIcon(Lucide::ImGui::CircleCheck); });
}
```

Use `AlertVariant::Destructive` for errors. Handle button clicks inside the [action callback](../gallery/examples/alert/AlertAction.cpp). A [local theme](../gallery/examples/alert/AlertCustomColors.cpp) can change the alert colors without affecting surrounding controls.

See [all five Alert previews](COMPONENTS.md#alert).

## Use Attachment

[`Attachment`](../include/ImGida/Attachment.hpp) displays a file or image. The host owns the file, its upload state and any preview texture. A card click returns `Open`. Each action button returns its own event.

```cpp
#include <ImGida/Attachment.hpp>
#include <ImGida/Clipboard.hpp>
#include <ImGida/Dialog.hpp>
#include <Lucide/ImGui/FileSearch.hpp>

void FilePreview(bool& open) {
    using namespace ImGida;
    constexpr auto filename = "research-summary.pdf";
    const auto event = Attachment("report", filename, "Open preview dialog",
                                  {.icon = Lucide::ImGui::FileSearch, .copyable = CanCopyToClipboard()});
    if (event == AttachmentAction::Open)
        open = true;
    if (event == AttachmentAction::Copy)
        CopyToClipboard(filename);
    Dialog("preview", filename, "Research notes and findings.", open, {}, 448);
}
```

- Pass a borrowed `ImTextureRef` in `image` and use `Orientation::Vertical` for a [photo card](../gallery/examples/attachment/AttachmentImage.cpp). Keep the texture alive until rendering completes.
- Set `trigger = false` for a card with only button actions. Set `retryable` to offer Retry in the error state and `removable` to offer Remove.
- Set `.shimmer = true` to animate the filename with the same muted sweep as [Marker](#use-marker). Uploading and processing still show a spinner by default. They now leave the filename static unless you enable shimmer.
- Use [`AttachmentGroup`](../gallery/examples/attachment/AttachmentGroup.cpp) to scroll horizontally through cards. Check the event index before indexing the array. It is `-1` when no action occurred.

See [all six Attachment previews](COMPONENTS.md#attachment).

## Use Avatar

[`Avatar`](../include/ImGida/Avatar.hpp) draws a circular portrait. Supply a square texture or use `uvMin` and `uvMax` to crop one. An empty texture displays the initials.

```cpp
#include <ImGida/Avatar.hpp>

void UserPortrait(ImTextureRef photo, bool online) {
    ImGida::Avatar("CN", photo);
    if (online)
        ImGida::AvatarBadge({.14f, .62f, .25f, 1});
}
```

- Call `AvatarBadge` immediately after an avatar to add a status dot or [icon badge](../gallery/examples/avatar/AvatarBadgeWithIcon.cpp).
- Pass a sequence of `AvatarSource` values to `AvatarGroup`. Add a positive count or a trailing icon for people outside the visible group.
- Use [`AvatarButton` with `DropdownMenu`](../gallery/examples/avatar/AvatarDropdown.cpp) for a keyboard-accessible account menu.

See [all nine Avatar previews](COMPONENTS.md#avatar).

## Use Empty

[`Empty`](../include/ImGida/Empty.hpp) centers media, a title, a wrapping description, actions and an optional footer. Set `.fillHeight = true` to center the panel in the remaining space below a search field or toolbar. Use `EmptyMedia` for an icon tile or draw an avatar directly in the media callback.

```cpp
#include <ImGida/Empty.hpp>
#include <Lucide/ImGui/Cloud.hpp>

bool StorageEmpty() {
    using namespace ImGida;
    bool upload = false;
    Empty("storage", "Cloud Storage Empty", "Upload files to access them anywhere.",
          [&] { upload = Button("upload", "Upload Files", {.size = Size::Compact}); },
          [] { EmptyMedia(Lucide::ImGui::Cloud); }, {.outline = true});
    return upload;
}
```

For an error, call `EmptyMedia(Lucide::ImGui::CircleAlert, EmptyMediaVariant::Destructive)` in the media callback. The icon and tinted tile use the theme’s destructive colors. The heading, description and optional actions keep their usual appearance.

The panel fills the available width and grows to fit the content. Set `EmptyOptions::minHeight` to reserve vertical space and `background` for an RGBA fill. The [seven Empty previews](COMPONENTS.md#empty) include a retry action, a search field and a separate support link.

## Use Item

Use [`Item`](../include/ImGida/Item.hpp) for a row with independent actions. The media slot accepts icons, avatars and thumbnails. The description wraps between the media and the trailing controls.

```cpp
#include <ImGida/Item.hpp>
#include <Lucide/ImGui/ShieldAlert.hpp>

bool SecurityNotice() {
    using namespace ImGida;
    bool review = false;
    Item("security", "Security Alert", "New login detected from unknown device.",
         ItemVariant::Outline, [] { DrawIcon(Lucide::ImGui::ShieldAlert); },
         [&] {
             review = Button("review", "Review",
                             {.size = Size::Compact, .variant = ButtonVariant::Outline});
         });
    return review;
}
```

- Use [`ItemButton`](../gallery/examples/item/ItemLink.cpp) for a single click or keyboard target across the row. Pass `.selected = true` for the current item. Set `.trailingWidth = BadgeWidth(status, icon)` to reserve a badge on the first frame and `.minTextWidth` to move it below the text on narrow rows. Keep its media and trailing slots decorative. Handle navigation in the host.
- Set `.wrapTitle = true` on `Item` or `ItemButton` to keep a long heading readable as the text column narrows. The row grows to fit. A title that spans several lines omits its inline suffix.
- Use `ItemGroup` for a stack with a shared gap. Give each row a stable ID. The layout reuses slot measurements from the previous frame so that controls run once per frame.
- Pass a square host texture to `ItemImage` for a thumbnail or set `ItemOptions::header` for a full-width image above the text. Keep the texture alive through rendering.

See [all ten Item examples](COMPONENTS.md#item).

## Use Kbd

[`Kbd`](../include/ImGida/Kbd.hpp) displays one key. Pass a list to `KbdGroup` to give each label its own keycap. The host handles the shortcut.

```cpp
#include <ImGida/Kbd.hpp>

void KeyboardHints() {
    using namespace ImGida;
    Kbd("Esc");
    KbdGroup({"Ctrl", "B"}, {.separator = "+"});
    KbdGroup({"⌘", "⇧", "⌥", "⌃"});
}
```

For a button or tooltip, pass an array of `std::string_view` labels in `.keys`. Keep the array and labels alive through the call. `TooltipOptions::shortcut` displays plain text when no keys are supplied. Use `KbdWidth` or `KbdGroupWidth` to reserve space in an input group. See the [five examples](COMPONENTS.md#kbd).

## Use Marker

Use [`Marker`](../include/ImGida/Marker.hpp) for an inline note, a status row or a labeled divider. Use `MarkerButton` for an action with a stable ID.

```cpp
#include <Lucide/ImGui/GitBranch.hpp>
#include <ImGida/Marker.hpp>
#include <ImGida/Spinner.hpp>

bool ConversationStatus() {
    using namespace ImGida;
    Marker("Thinking...", {.icon = SpinnerIcon, .shimmer = true});
    Marker("Conversation compacted", MarkerVariant::Separator);
    return MarkerButton("view", "View the pull request",
                        {.icon = Lucide::ImGui::GitBranch, .underline = true});
}
```

`MarkerVariant::Border` adds a bottom rule across the available width. Set `.orientation = Orientation::Vertical` to center the icon above the text. The [eight gallery examples](COMPONENTS.md#marker) include both layouts and a pair of independent actions.

## Use Progress

Pass a stable ID before the value to animate changes, for example `ImGida::Progress("upload", fraction, "Uploading")`. The overload without an ID updates immediately.

Pass a fraction from 0 to 1 to [`Progress`](../include/ImGida/Progress.hpp). Add a label to show the task name and percentage above the track.

```cpp
#include <ImGida/Progress.hpp>

void UploadStatus(float fraction) {
    ImGida::Progress(fraction, "Upload progress", 384);
}
```

Omit the width to fill the available space. The [Controlled example](../gallery/examples/progress/ProgressControlled.cpp) updates the bar from a slider in the same frame. See [all four Progress examples](COMPONENTS.md#progress).

Use `SegmentedProgress` for parts of a total. Supply raw counts or fractions in display order. Nonpositive and nonfinite weights are ignored. If no positive weights remain, the track uses the neutral background.

```cpp
#include <ImGida/Progress.hpp>

void DiskUsage(double applications, double documents) {
    const ImGida::ProgressSegment parts[]{
        {applications, ImGida::Color::FromRGB(0x2980B9)},
        {documents, ImGida::Color::FromRGB(0x27AE60)},
    };
    ImGida::SegmentedProgress(parts, {.height = 10});
}
```

Use [`Steps`](../include/ImGida/Steps.hpp) when a process has named stages. Pass the zero-based current stage, or the number of stages when all are complete. The host controls navigation. Supply `.completedIcon` to replace the check mark. In narrow rows, hover over a marker to read its label.

```cpp
#include <ImGida/Steps.hpp>

void SetupStatus(int current) {
    constexpr std::string_view labels[]{"Location", "Packages", "Install"};
    ImGida::Steps("setup", labels, current);
}
```

Use [`Sparkline`](../gallery/examples/progress/ProgressHistory.cpp) to plot a history from oldest to newest. Omit the bounds for automatic scaling, or pass `.minimum` and `.maximum` for a consistent range. Nonfinite samples leave gaps. Set `.format` to include units in the tooltip.

## Use Table

[`Table`](../include/ImGida/Table.hpp) reserves each column’s minimum width and distributes extra space by weight. When the columns no longer fit, the table scrolls horizontally.

```cpp
#include <ImGida/Table.hpp>

void RecentInvoices() {
    using namespace ImGida;
    constexpr TableColumn columns[] = {
        {"Invoice", 100, 2, TableAlign::Left, true},
        {"Amount", 96, 1, TableAlign::Right},
    };
    constexpr std::string_view invoice[] = {"INV001", "$250.00"};
    const TableRow rows[] = {{"INV001", invoice}};
    constexpr std::string_view total[] = {"Total", "$250.00"};
    Table("recent", columns, rows, {.footer = total, .caption = "Recent invoices"});
}
```

By default, each body cell displays a single line. Hover over an ellipsis to read the full value. Set `.wrap = true` on a `TableColumn` to wrap at the padded column width and preserve explicit line breaks. Each row grows to fit its tallest cell, including when the table scrolls. Alignment applies to each line.

Set `TableColumn::textColor` to an RGBA `ImVec4` to override the theme text color for that column’s body cells. Headers, footers and action controls keep their own colors. See the [Wrapped cells example](../gallery/examples/table/TableWrapped.cpp).

Headers have no fill by default. Pass `.shadedHeader = true` in `TableOptions` to use the theme’s neutral colors for the header.

Use a stable ID per row. A row’s optional `action` callback replaces the last cell with a 32 px control. Set `maxHeight` to scroll longer lists under a fixed header. Keep cell text alive through the call and apply changes afterward, as in the [Actions example](../gallery/examples/table/TableActions.cpp).

### Large lists and trees

Use [`TreeTable`](../gallery/examples/table/TableTree.cpp) for fixed-height rows under a pinned header. Keep the hierarchy, expansion and selection in your application. Pass the number of rows after filtering and expanding branches. The provider receives a visible index and one empty `TableCell` per column. It only runs for rows needed for display or keyboard navigation, so you can format sizes and other values on demand.

Give each `TreeTableRow` a stable ID. Set `depth`, `expandable` and `expanded` for branches. The first column can include an icon and a tooltip. Set a cell’s `fraction` to show a bar alongside the text. Apply the returned event after the call. A chevron toggles a branch, a row click selects it, and a double-click does both. Left and Right collapse and expand the focused branch. Use `resetScroll` for one frame after filtering.

## Use Data Table

[`DataTable`](../include/ImGida/DataTable.hpp) adds filtering, sortable headers, a Columns menu, selection and pagination to the responsive grid. Keep a `DataTableState` for each instance. Give rows unique, stable IDs so their selection survives changes in order.

```cpp
#include <ImGida/DataTable.hpp>

void Payments() {
    using namespace ImGida;
    static DataTableState state;
    static const DataTableColumn columns[] = {
        {"Status"}, {.label = "Email", .minWidth = 190, .sortable = true},
        {"Amount", 88, 1, TableAlign::Right},
    };
    constexpr std::string_view first[] = {"Success", "ken99@example.com", "$316.00"};
    constexpr std::string_view second[] = {"Failed", "carmella@example.com", "$721.00"};
    const DataTableRow rows[] = {{"m5gr84i9", first}, {"bhqecj4p", second}};
    DataTable("payments", columns, rows, state,
              {.filterColumn = 1, .filterPlaceholder = "Filter emails..."});
}
```

Set `.sortable = true` on any combination of columns, or pass `.sortAll = true` in `DataTableOptions` for every data column. Supply a column’s `.less` comparator for numeric or domain-specific ordering. The [payments example](../gallery/examples/data_table/DataTableOverview.cpp) also adds a menu for each row.

## Use Breadcrumb

[`Breadcrumb`](../include/ImGida/Breadcrumb.hpp) renders a path from the root to the current page. It returns the activated ancestor’s index or `-1` when no link was activated. Use stable IDs to look up destinations after the call.

```cpp
#include <ImGida/Breadcrumb.hpp>

std::string_view NavigationRequest() {
    using namespace ImGida;
    constexpr Option path[] = {
        {"/", "Home"}, {"/components", "Components"}, {"/components/breadcrumb", "Breadcrumb"},
    };
    const int index = Breadcrumb("path", path);
    return index >= 0 ? path[index].id : "";
}
```

Pass `4` as the third argument to shorten a long path to the root, an overflow menu, the parent and the current page. Use `BreadcrumbOptions` to customize separators or render an ancestor as a [dropdown trigger](../gallery/examples/breadcrumb/BreadcrumbDropdown.cpp). See [all six Breadcrumb examples](COMPONENTS.md#breadcrumb).

## Use Command

Use [`Command`](../include/ImGida/Command.hpp) for an inline palette or `CommandDialog` for a centered modal. Both return the original index of the chosen command, or `-1` when there was no selection. The caller owns the search text, shortcut bindings and actions.

```cpp
#include <ImGida/Button.hpp>
#include <ImGida/Command.hpp>

int QuickActions() {
    using namespace ImGida;
    constexpr Option commands[] = {
        {"calendar", "Calendar", false, "Suggestions"},
        {"profile", "Profile", false, "Settings", "⌘P"},
    };
    static bool open = false;
    static std::string query;
    if (Button("open", "Open Menu", {.variant = ButtonVariant::Outline})) {
        query.clear();
        open = true;
    }
    return CommandDialog("quick-actions", commands, query, open);
}
```

Submit the dialog every frame. It focuses the search field when it opens and closes on selection, Escape or a click outside. The results area scrolls independently above its height limit. See the [five Command examples](COMPONENTS.md#command).

## Use Menubar

Pass a list of [`MenuSection` values](../include/ImGida/Menubar.hpp) to `Menubar` each frame. Each section draws its rows when open. The panel defaults to a minimum width of 144 logical pixels. Give longer menus their own width, as in View below.

```cpp
#include <ImGida/Menubar.hpp>

bool FileMenu(bool& bookmarks) {
    using namespace ImGida;
    bool save = false;
    const MenuSection menus[] = {
        {"File", [&] { save = MenuItem("Save", "⌘S"); }},
        {"View", [&] {
            (void)MenuItem("Always Show Bookmarks Bar", nullptr, true, &bookmarks);
        }, 256},
    };
    Menubar("main", menus);
    return save;
}
```

The host handles Save and binds its keyboard shortcut. Pass a boolean pointer to `MenuItem` for a checkbox or share an integer across `MenuRadioItem` calls for a single choice. Both keep the menu open by default. Use `Submenu` to nest actions. See the [five gallery examples](COMPONENTS.md#menubar).

Pass [trailing actions](../gallery/examples/menubar/MenubarWithIcons.cpp) in `MenubarOptions::actions`. Each visible action has a stable ID, a label and a callback. At narrow widths, actions with icons show tooltips in place of labels. Sections collapse into one dropdown, followed by the actions if needed. Choose `MenubarOptions::actionSize` to size the buttons, dropdown triggers and overflow control together. Use `MenubarWidth(menus, options)` for the full row width and `MenubarHeight(options.actionSize)` for the height in logical pixels. Use `MainMenubar` for a full-width application bar. Its optional `MenubarBrand` accepts a label and texture. An action can open a menu, display a separator or show a selection state. Submit the bar before `Workspace` to reserve its height.

## Use Tabs

Pass `TabsOptions{.fillWidth = true}` for equal-width tabs, or supply an `item` renderer for custom tab contents and appearance.

[`Tabs`](../include/ImGida/Tabs.hpp) updates a caller-owned index and returns true when it changes. Draw the corresponding panel each frame, including frames when the selection stays the same.

```cpp
#include <ImGida/Tabs.hpp>

void ProjectTabs() {
    using namespace ImGida;
    constexpr Option tabs[] = {
        {"overview", "Overview"}, {"analytics", "Analytics"}, {"reports", "Reports", true},
    };
    static int selected = 0;
    (void)Tabs("project", tabs, selected);
    if (selected == 0)
        ImGui::TextUnformatted("12 active projects");
    else if (selected == 1)
        ImGui::TextUnformatted("Page views are up 25% this month.");
}
```

Use `Orientation::Vertical` for a column or `TabVariant::Line` for a simple selection indicator. Each `Option` can include a leading icon. See the [five gallery examples](COMPONENTS.md#tabs).

## Use Alert Dialog

Use [`AlertDialog`](../include/ImGida/AlertDialog.hpp) when an action needs an explicit decision. Keep submitting the dialog each frame. Only `DialogResult::Confirm` authorizes the host to proceed.

For asynchronous work, set `.closeOnConfirm = false`. Start the task on confirmation, set `.busy` while it runs and optionally supply a `.busyLabel`. Busy dialogs ignore Escape, links and further actions. Clear the host's open flag on completion or release the busy state to let the user retry.

Use `.feedback` to render a progress caption or an inline `Alert` above the actions. Set `.link` to a phrase in the description and `.onLink` to its action. The first match stays clickable when it wraps across lines and takes one keyboard stop.

```cpp
#include <ImGida/AlertDialog.hpp>
#include <Lucide/ImGui/Trash2.hpp>

bool ConfirmDelete() {
    using namespace ImGida;
    static bool open = false;
    if (Button("trigger", "Delete Chat", {.variant = ButtonVariant::Destructive}))
        open = true;
    return AlertDialog("delete", "Delete chat?", "This permanently deletes the conversation.", open,
                       {.size = AlertDialogSize::Small, .confirm = "Delete",
                        .destructive = true, .icon = Lucide::ImGui::Trash2}) == DialogResult::Confirm;
}
```

For a standard prompt, pass just the ID, title, description and open flag. Cancel receives initial keyboard focus. Escape cancels, and clicking the backdrop leaves the decision pending. See the [six gallery examples](COMPONENTS.md#alert-dialog).

## Use Context Menu

Use `ContextMenuArea` for a dashed target, or call `ContextMenu` immediately after an existing item. Right-click to open at the pointer. Press Menu or Shift+F10 to open at the focused item.

```cpp
#include <ImGida/ContextMenu.hpp>

bool ReloadMenu() {
    using namespace ImGida;
    bool reload = false;
    ContextMenuArea("browser", "Right click here", [&] {
        reload = MenuItem("Reload", "⌘R");
    }, {320, 180}, {.width = 144, .side = ContextMenuSide::Top});
    return reload;
}
```

Pass a width or `ContextMenuOptions` as the last argument. The default panel opens 4 logical pixels below the anchor. Set `side`, `align` and `sideOffset` to change its placement. The menu flips when it would run off the edge. Shortcut labels are hints. Your application handles the key bindings and actions. See the [ten gallery examples](COMPONENTS.md#context-menu).

## Use Dialog

Submit [`Dialog`](../include/ImGida/Dialog.hpp) every frame. Set `open` to show the panel. Escape, a click outside or the corner button clears it. The backdrop dims the window without blur.

```cpp
#include <ImGida/Dialog.hpp>

void ShowNotes(std::string_view notes) {
    using namespace ImGida;
    static bool open = false;
    if (Button("show", "Read notes", {.variant = ButtonVariant::Outline}))
        open = true;
    const auto close = [&] {
        if (Button("done", "Close"))
            open = false;
    };
    Dialog("notes", "Notes", "Project updates", open, [&] {
        DialogParagraph(notes);
    }, {.scrollHeight = 320, .footer = close});
}
```

The default body sizes to its content. A positive `scrollHeight` sets the height of a scrolling body in logical pixels. It shrinks to fit the viewport while the header and `footer` stay visible. Use `footerAlign = DialogFooterAlign::Start` for left-aligned actions. Set `showCloseButton = false` to hide the corner button. See the [five gallery examples](COMPONENTS.md#dialog).

To fit an entire preferences panel, set `height` instead of `scrollHeight`. The dialog limits its size and header drag to the viewport work area. Set `movable = true` to enable dragging. Reopening centers the dialog. Use `bodyPadding = {0, 0}` and `showHeaderSeparator = true` to place a splitter directly below the header.

Set `showBodyScrollbar = true` to show a scrollbar when a form overflows. Pass `resetScroll = true` for one frame to reveal a message above the form.

For variable-length content such as [Markdown release notes](DEPENDENCIES.md#optional-markdown), set `maxBodyHeight` to let the body grow until it reaches that height or the viewport limit. The footer remains visible. Explicit `height` or `scrollHeight` values take precedence. Enable `horizontalBodyScroll` for wide tables or code in a scrolling body. Both axes then show a scrollbar when needed.

Set `dismissOnBackdrop = false` to keep a dialog open after an outside click. A nested Select can still dismiss its list. Escape dismisses the topmost popup first. During an operation that must finish before dismissal, set `dismissOnEscape` and `showCloseButton` to false as well. Use `Disabled(controls, busy)` around the form to keep its layout while blocking interaction.

## Use Dropdown Menu

[`DropdownMenu`](../include/ImGida/DropdownMenu.hpp) opens an anchored menu from a button. Pass a minimum width in logical pixels to customize the panel. The default is 160.

```cpp
#include <ImGida/DropdownMenu.hpp>

bool FileMenu() {
    using namespace ImGida;
    static bool showSidebar = true;
    bool save = false;
    DropdownMenu("files", "Open", [&] {
        MenuLabel("File");
        save = MenuItem("Save", "⌘S");
        MenuSeparator();
        (void)MenuItem("Show Sidebar", nullptr, true, &showSidebar);
    }, 144);
    return save;
}
```

An action closes the menu. Checkboxes and radio choices stay open by default. Use `Submenu` to nest actions and `MenuItemOptions::icon` for leading icons on actions, checkboxes and radio choices. Shortcut labels are hints. The host handles the actual key bindings. See the [12 examples](COMPONENTS.md#dropdown-menu) for custom triggers, nested menus and local selection state.

`MenuRadioItem` returns true only when the value changes. Use `MenuItemOptions::onActivate` to handle every activation, including choosing the same value again. Set `closeOnActivate` to dismiss the menu in either case. Use `description` for muted detail after the label and `dotColor` for a status dot beside the checkmark. Set `MenubarDropdown::width` to zero for a panel that fits its widest row. A custom `trailing` renderer takes precedence over the dot and receives a clipped slot. Set `trailingWidth` to change its width.

## Use Hover Card

Call [`HoverCard`](../include/ImGida/HoverCard.hpp) immediately after a trigger each frame. Hover for 350 ms or focus the trigger with Tab to open the preview. Move the pointer into the card to keep it open. Escape dismisses it.

```cpp
#include <ImGida/Button.hpp>
#include <ImGida/HoverCard.hpp>

void KitPreview() {
    using namespace ImGida;
    (void)Button("kit", "Hover Here", {.variant = ButtonVariant::Link});
    HoverCard("preview", [] {
        HoverCardContent("ImGida", "Build native tools with reusable Dear ImGui components.", "C++20");
    }, {.side = HoverCardSide::Bottom});
}
```

Use `HoverCardContent` for a heading, wrapping description and optional caption, or draw your own content in the callback. See the [three examples](COMPONENTS.md#hover-card) for placement and timing options.

## Use Popover

[`Popover`](../include/ImGida/Popover.hpp) opens an interactive panel from an outline button. Click outside or press Escape to dismiss it. Keep editable values in the caller so they survive reopening.

```cpp
#include <ImGida/Input.hpp>
#include <ImGida/Popover.hpp>

void LayerWidth(std::string& width) {
    using namespace ImGida;
    Popover("dimensions", "Open Popover", [&] {
        PopoverHeader("Width", "Set the width of the layer.");
        (void)Input("width", width);
    }, {.width = 256, .align = PopoverAlign::Start});
}
```

Use `PopoverOptions` to adjust the alignment, offsets, width and corner radius. A final `ButtonOptions` argument customizes the built-in trigger. For an existing control, call `PopoverAtLastItem` immediately after it. See the [four gallery examples](COMPONENTS.md#popover).

## Use Tooltip

Call [`Tooltip`](../include/ImGida/Tooltip.hpp) immediately after its trigger each frame. It returns true while the hint is visible. The hint appears after 350 ms of hovering or immediately on keyboard focus. Press Escape to dismiss it.

```cpp
#include <ImGida/Button.hpp>
#include <Lucide/ImGui/Plus.hpp>
#include <ImGida/Tooltip.hpp>

bool AddMember() {
    using namespace ImGida;
    const bool add = Button("add-member", "", {.variant = ButtonVariant::Outline,
                                              .radius = Radius::Full, .icon = Lucide::ImGui::Plus});
    Tooltip("Add team member", {.side = TooltipSide::Right, .delay = .2f});
    return add;
}
```

The bubble flips to the opposite side when it needs more room. Set `Theme::tooltip` to change the background and text colors throughout a theme, including automatic hints for truncated labels. Use `TooltipOptions` to customize individual hints. The [five examples](COMPONENTS.md#tooltip) cover placement, shortcuts, disabled controls and styling.

## Use a theme

```cpp
#include <ImGida/Theme.hpp>

// Use the host's logical-to-ImGui scale for this window or section.
const ImGida::ThemeScope theme{ImGida::LightTheme(), uiScale};
if (ImGida::Button("save", "Save")) {
    SaveDocument();
}
```

Without a scope, controls use `DarkTheme()` at scale `1`. `ThemeScope` is a nestable, context-local selection for ImGida controls. The host owns the actual window background and can use the theme's `canvas` or `surface` token to match it. Copy a built-in `Theme` to customize its color pairs, focus color, or control metrics, and keep that copy alive through its scope.

The built-in [light and dark palettes](../src/Theme.cpp) list the same color settings in the same order. Each palette defines its own values.

To tune the focused border for Input, Textarea, Input Group, Input OTP, Combobox, Command, and Select, set `inputFocusBorder` on a theme copy. The built-in light theme uses `#C4C8CE` and the dark theme uses `#737373`. Invalid editors retain their error color.

```cpp
auto palette = ImGida::LightTheme();
palette.inputFocusBorder = ImGui::ColorConvertU32ToFloat4(IM_COL32(196, 200, 206, 255));
const ImGida::ThemeScope scope{palette, uiScale};
// Draw controls here.
```

Pass the scale that converts ImGida logical metrics to ImGui layout units. For example, a scale of `1.5` makes a standard control start at `48` ImGui units. Button already uses the active font at its host-selected size. A framebuffer pixel ratio belongs to the renderer and is independent of this layout scale.

## Inspect interactive states

In **Context Menu**, right-click the dashed target or focus it and press Shift+F10. Hover **More Tools** to open its submenu. **Show Bookmarks** toggles in place. In **Dialog**, open **Edit profile** and press Tab to move focus from Name to Username, Cancel, and Save changes. [Interaction and layout details](COMPONENTS.md#interaction-and-layout)

```cpp
#include <ImGida/ContextMenu.hpp>

ImGida::ContextMenuArea("document-actions", "Right click here", [&] {
    if (ImGida::MenuItem("Save", "⌘S")) SaveDocument();
    ImGida::MenuSeparator();
    (void)ImGida::MenuItem("Show bookmarks", nullptr, true, &showBookmarks);
});
```

## Compose a form

```cpp
#include <ImGida/Field.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Combobox.hpp>

// Inside a frame. The host keeps name, renderer, and search across frames.
ImGida::Field("profile", "Display name", [&] {
    if (ImGida::Input("name", name, {.placeholder = "Your name"})) {
        MarkDocumentDirty();
    }
}, {.description = "Shown on shared documents."});

constexpr ImGida::Option renderers[] = {{"opengl", "OpenGL"}, {"vulkan", "Vulkan"}};
if (ImGida::Combobox("renderer", renderers, renderer, search, "Select a renderer")) {
    ApplyRenderer(renderer);
}
```
