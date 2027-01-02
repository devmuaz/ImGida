# ImGida component status

Browse 301 examples across 48 topics, including the original controls and the new layout, typography, navigation and customization APIs. The gallery runs locally, including its fonts and attachment previews.

## Integration contract

See [ImGida architecture](ARCHITECTURE.md) for how the application, Dear ImGui and ImGida divide responsibilities and how to choose an implementation for a new control.

- Submit components once per frame inside an ImGida `Window` or an active Dear ImGui window. Keep the model, selection, text, textures, and actions in the application. An action returns activation for the current frame. A value control writes through its reference and reports a change. Menus and layout components invoke their content slots synchronously.
- Give interactive widgets stable IDs within the current ImGui ID scope. Collection options borrow NUL-terminated UTF-8 IDs and labels. Single-choice APIs use a zero-based index and accept `-1` for an empty selection. Multiple-choice APIs take one zero/one byte per option. Remap indices by stable ID when reordering an application model.
- Enable `ImGuiConfigFlags_NavEnableKeyboard` for keyboard traversal. Buttons and choices support mouse and keyboard activation. Text controls use Dear ImGui editing, undo, selection, clipboard, and host IME integration. The host dispatches actual shortcut commands and provides the corresponding platform services.
- Layout uses logical pixels. Zero width fills the available space for editors and pickers. Controls with natural width measure the active font. Long action labels fit with an ellipsis. Form copy and panel descriptions wrap. Text editors scroll their content. Option lists scroll within their popup or list region.
- `ThemeScope` chooses tokens and scale for the current context. Set `Theme::mediumFont` to a host-owned medium face when available. Keep font and texture resources alive through rendering. The gallery's 14 px Geist setup accounts for the font's em and ascent/descent metrics. The library installs no font or backend.

## Application UI

| Topic                                                                          | Public APIs                                                                                  | Guide                                                                       |
| ------------------------------------------------------------------------------ | -------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------- |
| [Styles and behavior](USAGE.md#use-customization)                              | `MakeTheme`, `StyleScope`, `Styled`, `Behavior`, `Draw`, `Animate`                           | [Customization](CUSTOMIZATION.md)                                           |
| [Window](USAGE.md#use-window)                                                  | `Window`, `ChildWindow`, `Workspace`, `WorkspaceShortcut`, `IsWindowAppearing`                   | [Window composition](LAYOUT.md#compose-a-window)                            |
| [Clipboard](../include/ImGida/Clipboard.hpp)                                   | `CanCopyToClipboard`, `CopyToClipboard`                                                        | [Copy actions](GUIDE.md#use-input-group)                                    |
| [Layout](USAGE.md#use-layout)                                                  | `Row`, `Stack`, `Flex`, `Grid`, `Wrap`, `Spacer`, `Container`, `Card`, `Panel`, `ScrollArea` | [Layout](LAYOUT.md#choose-a-layout)                                         |
| [Typography](USAGE.md#use-typography)                                          | `Heading`, `Text`, `Paragraph`, `Caption`, `Code`, `Link`                                    | [Text roles](LAYOUT.md#set-type-and-handle-links)                           |
| [Navigation](USAGE.md#use-navigation) and [split panes](USAGE.md#use-splitter) | `Sidebar`, `NavigationGroup`, `NavigationItem`, `Splitter`                                   | [Resizable sidebar](PATTERNS.md#a-resizable-sidebar)                        |
| [Forms](USAGE.md#use-forms) and [disclosure](USAGE.md#use-disclosure)          | `FormRow`, `SearchField`, `PasswordField`, `NumberInput`, `Collapsible`, `Accordion`         | [Responsive controls](PATTERNS.md#responsive-controls-and-optional-details) |
| [Feedback](USAGE.md#use-feedback)                                              | `Skeleton`, `Toast`                                                                          | [Loading and confirmation](PATTERNS.md#loading-and-confirmation)            |

## Icons

Checkbox, Input OTP, Select, Combobox, menus, Breadcrumb, Dialog, Attachment, Spinner, and Button use the built-in control icons. Checkboxes use a 14 px check or minus inside the standard 16 px box. Select and menu indicators use a 16 px slot. Busy buttons, transfers, and Spinner share the same rotating arc. The gallery passes Lucide callbacks to action buttons, formatting controls, search fields and status messages.

ImGida keeps 15 built-in icons private. Applications can pass any [icon callback](GUIDE.md#use-icons) or link [Lucide’s ImGui adapter](DEPENDENCIES.md#application-icons) for the full collection.

## Component coverage

Browse [previews and C++ code](USAGE.md) for every example. See the [integration guide](GUIDE.md) for API behavior and customization.

Each component links to its public header. The examples column links to the rendered previews and original source files.

| Component                                           | Implemented API and behavior                                                                                                                                                                                                                                                                                                                                        | Examples                                                                             |
| --------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------ |
| [Badge](../include/ImGida/Badge.hpp)                | 20 px pill, six variants, leading or trailing icons including `SpinnerIcon`, and a tooltip for shortened labels. Add an ID for mouse and keyboard activation.                                                                                                                                                                                                       | [Previews](USAGE.md#use-badge) · [Source](../gallery/examples/badge)                 |
| [Button](../include/ImGida/Button.hpp)              | Six variants, five heights, natural or explicit width, themed/named/custom radius, leading or trailing glyph, square icon-only button, busy and disabled cues.                                                                                                                                                                                                      | [Previews](USAGE.md#use-button) · [Source](../gallery/examples/button)               |
| [Combobox](../include/ImGida/Combobox.hpp)          | Inline or popup search, grouped suggestions, two-line options, checkmarks, clear button, optional first-match highlighting and removable chips. [Ten examples](#combobox).                                                                                                                                                                                          | [Previews](USAGE.md#use-combobox) · [Source](../gallery/examples/combobox)           |
| [Checkbox](../include/ImGida/Checkbox.hpp)          | Unchecked, checked and indeterminate. The indicator and label share a hit target. Supports disabled state and caller-controlled validation with a ring and error label.                                                                                                                                                                                             | [Previews](USAGE.md#use-checkbox) · [Source](../gallery/examples/checkbox)           |
| [Empty](../include/ImGida/Empty.hpp)                | Centered title, wrapping description, optional media above the text and caller-drawn actions below. Neutral or error icons, optional outline, background, minimum height and footer. [Seven examples](#empty).                                                                                                                                                      | [Previews](USAGE.md#use-empty) · [Source](../gallery/examples/empty)                 |
| [Input](../include/ImGida/Input.hpp)                | Single-line UTF-8 editor for strings and fixed buffers with placeholder, focus border, invalid, disabled, read-only, and password states. FileInput provides a host-controlled file chooser trigger.                                                                                                                                                                | [Previews](USAGE.md#use-input) · [Source](../gallery/examples/input)                 |
| [Item](../include/ImGida/Item.hpp)                  | Rows with media, header images, inline secondary text, descriptions and actions. Use ItemButton for whole-row activation. [Ten examples](#item).                                                                                                                                                                                                                    | [Previews](USAGE.md#use-item) · [Source](../gallery/examples/item)                   |
| [Kbd](../include/ImGida/Kbd.hpp)                    | Keycaps, grouped shortcuts, separators, custom colors and width measurement. [Five examples](#kbd)                                                                                                                                                                                                                                                                  | [Previews](USAGE.md#use-kbd) · [Source](../gallery/examples/kbd)                     |
| [Marker](../include/ImGida/Marker.hpp)              | Inline notes, labeled dividers and bordered rows with optional shimmer, spinners, stacked icons and keyboard actions. [Eight examples](#marker).                                                                                                                                                                                                                    | [Previews](USAGE.md#use-marker) · [Source](../gallery/examples/marker)               |
| [Alert](../include/ImGida/Alert.hpp)                | Inline default or destructive message with a leading icon, title, wrapping description, and trailing action. [Five examples](#alert).                                                                                                                                                                                                                               | [Previews](USAGE.md#use-alert) · [Source](../gallery/examples/alert)                 |
| [Attachment](../include/ImGida/Attachment.hpp)      | File and image cards, transfer states, independent actions and a snapping horizontal strip. [Six examples](#attachment).                                                                                                                                                                                                                                            | [Previews](USAGE.md#use-attachment) · [Source](../gallery/examples/attachment)       |
| [Breadcrumb](../include/ImGida/Breadcrumb.hpp)      | Clickable ancestors, custom separators and links, a current-page label and optional overflow. [Six examples](#breadcrumb).                                                                                                                                                                                                                                          | [Previews](USAGE.md#use-breadcrumb) · [Source](../gallery/examples/breadcrumb)       |
| [Button Group](../include/ImGida/ButtonGroup.hpp)   | Horizontal or vertical actions with five sizes, icons, disabled entries, optional dividers and an overflow menu. Horizontal slots can join buttons, inputs, selects and popup triggers.                                                                                                                                                                             | [Previews](USAGE.md#use-button-group) · [Source](../gallery/examples/button_group)   |
| [Command](../include/ImGida/Command.hpp)            | Inline or modal search with grouped results, icons, shortcut hints and keyboard selection. [Five examples](#command).                                                                                                                                                                                                                                               | [Previews](USAGE.md#use-command) · [Source](../gallery/examples/command)             |
| [Input Group](../include/ImGida/InputGroup.hpp)     | Shared border for inline and block add-ons, passive click focus, shortcut focus requests, single-line and wrapping multiline input, a custom editor callback and `CopyField` for read-only values.                                                                                                                                                                  | [Previews](USAGE.md#use-input-group) · [Source](../gallery/examples/input_group)     |
| [Field](../include/ImGida/Field.hpp)                | Label, required marker, invalid label styling, control, description, error and inherited disabled state. Horizontal and vertical layouts. FieldGroup stacks controls, FieldSet adds a legend and FieldRow stacks equal columns when space is tight. FieldDescription wraps muted helper text at an optional width. Clicking a label requests focus for its control. | [Previews](USAGE.md#use-field) · [Source](../gallery/examples/field)                 |
| [Menubar](../include/ImGida/Menubar.hpp)            | Top-level menu sections with native menu navigation, submenus, checkbox and radio items, disabled and destructive actions, labels, full-width separators, and shortcut hints. [Five examples](#menubar)                                                                                                                                                             | [Previews](USAGE.md#use-menubar) · [Source](../gallery/examples/menubar)             |
| [Popover](../include/ImGida/Popover.hpp)            | Interactive panel with a built-in button or custom anchor, horizontal alignment, offsets and corner radius. [Four examples](#popover)                                                                                                                                                                                                                               | [Previews](USAGE.md#use-popover) · [Source](../gallery/examples/popover)             |
| [Radio Group](../include/ImGida/RadioGroup.hpp)     | Single selection, two orientations, clickable descriptions and cards, disabled choices or groups, validation and keyboard navigation. [Six examples](#radio-group).                                                                                                                                                                                                 | [Previews](USAGE.md#use-radio-group) · [Source](../gallery/examples/radio_group)     |
| [Select](../include/ImGida/Select.hpp)              | Single selection, optional clearable placeholder, checked row, headings, group dividers, disabled choices or trigger and invalid border. Supports selected-row or edge alignment, typeahead and scrolling by wheel, arrow hover or keyboard.                                                                                                                        | [Previews](USAGE.md#use-select) · [Source](../gallery/examples/select)               |
| [Table](../include/ImGida/Table.hpp)                | Responsive columns, wrapping, summaries, actions and virtualized tree rows. [Five examples](#table).                                                                                                                                                                                                                                                                | [Previews](USAGE.md#use-table) · [Source](../gallery/examples/table)                 |
| [Data Table](../include/ImGida/DataTable.hpp)       | Filtering, configurable sorting, column visibility, row selection, pagination and actions. [Payments example](#data-table).                                                                                                                                                                                                                                         | [Previews](USAGE.md#use-data-table) · [Source](../gallery/examples/data_table)       |
| [Tabs](../include/ImGida/Tabs.hpp)                  | Muted-track and line variants in either orientation. Arrow keys change tabs. The caller renders the panel for the selected index. [Five examples](#tabs)                                                                                                                                                                                                            | [Previews](USAGE.md#use-tabs) · [Source](../gallery/examples/tabs)                   |
| [Toggle](../include/ImGida/Toggle.hpp)              | Default and outline variants, leading or standalone icons, five sizes, keyboard activation and disabled state. The caller owns the selection.                                                                                                                                                                                                                       | [Previews](USAGE.md#use-toggle) · [Source](../gallery/examples/toggle)               |
| [Spinner](../include/ImGida/Spinner.hpp)            | Indeterminate arc with a 16 px default diameter, configurable size and support for rotating custom icons. SpinnerIcon fits icon slots.                                                                                                                                                                                                                              | [Previews](USAGE.md#use-spinner) · [Source](../gallery/examples/spinner)             |
| [Alert Dialog](../include/ImGida/AlertDialog.hpp)   | Controlled confirmation modal. Cancel receives initial focus, Escape cancels, and backdrop clicks preserve the prompt. Confirm and Cancel are distinct results. [Six examples](#alert-dialog)                                                                                                                                                                       | [Previews](USAGE.md#use-alert-dialog) · [Source](../gallery/examples/alert_dialog)   |
| [Avatar](../include/ImGida/Avatar.hpp)              | Circular portraits, fallback initials, badges, overlapping groups, counts, icons and an interactive trigger. [Nine examples](#avatar).                                                                                                                                                                                                                              | [Previews](USAGE.md#use-avatar) · [Source](../gallery/examples/avatar)               |
| [Context Menu](../include/ImGida/ContextMenu.hpp)   | Attach to the preceding item or use ContextMenuArea. Right-click, Menu or Shift+F10 opens the menu. Includes nested navigation, prefix search, labels, shortcuts, check/radio rows that stay open, destructive actions, and outside/Escape dismissal. [Ten examples](#context-menu)                                                                                 | [Previews](USAGE.md#use-context-menu) · [Source](../gallery/examples/context_menu)   |
| [Dialog](../include/ImGida/Dialog.hpp)              | Movable modal with a close button, optional header divider and pinned actions. The body can fit its content up to a height limit and scroll on both axes. [Five examples](#dialog).                                                                                                                                                                                 | [Previews](USAGE.md#use-dialog) · [Source](../gallery/examples/dialog)               |
| [Dropdown Menu](../include/ImGida/DropdownMenu.hpp) | Anchored action menu, nested and checkable entries, native keyboard navigation, outline or caller-supplied trigger. [12 examples](#dropdown-menu)                                                                                                                                                                                                                   | [Previews](USAGE.md#use-dropdown-menu) · [Source](../gallery/examples/dropdown_menu) |
| [Hover Card](../include/ImGida/HoverCard.hpp)       | Delayed pointer hover or keyboard focus reveals a preview. A short grace period lets the pointer enter the card. Escape dismisses it until a fresh hover or focus. [Three examples](#hover-card)                                                                                                                                                                    | [Previews](USAGE.md#use-hover-card) · [Source](../gallery/examples/hover_card)       |
| [Input OTP](../include/ImGida/InputOTP.hpp)         | One editor with 1–32 slots, ASCII filters, repeated separators, custom sizing, selection, clipboard, caret, invalid and disabled states.                                                                                                                                                                                                                            | [Previews](USAGE.md#use-input-otp) · [Source](../gallery/examples/input_otp)         |
| [Label](../include/ImGida/Label.hpp)                | Literal wrapping UTF-8 text, disabled treatment, click result for host-defined focus association.                                                                                                                                                                                                                                                                   | [Previews](USAGE.md#use-label) · [Source](../gallery/examples/label)                 |
| [Progress](../include/ImGida/Progress.hpp)          | Rounded progress track with an optional caption and percentage. SegmentedProgress divides the track by weight. Sparkline displays history. [Four examples](#progress).                                                                                                                                                                                              | [Previews](USAGE.md#use-progress) · [Source](../gallery/examples/progress)           |
| [Separator](../include/ImGida/Separator.hpp)        | Horizontal or vertical rule in the theme border color. Thickness is one logical pixel. Length can be automatic or explicit.                                                                                                                                                                                                                                         | [Previews](USAGE.md#use-separator) · [Source](../gallery/examples/separator)         |
| [Switch](../include/ImGida/Switch.hpp)              | Animated track, inline labels, disabled and invalid states. SwitchField supports wrapped descriptions, a trailing track and fully clickable choice cards.                                                                                                                                                                                                           | [Previews](USAGE.md#use-switch) · [Source](../gallery/examples/switch)               |
| [Textarea](../include/ImGida/Textarea.hpp)          | Multiline UTF-8 editor with word wrap, vertical scrolling, fixed or draggable height, placeholder, validation, read-only and disabled states.                                                                                                                                                                                                                       | [Previews](USAGE.md#use-textarea) · [Source](../gallery/examples/textarea)           |
| [Toggle Group](../include/ImGida/ToggleGroup.hpp)   | Single or multiple selection, icons, horizontal or vertical layout, spacing, joined edges, group and item disabling, size presets and custom item drawing.                                                                                                                                                                                                          | [Previews](USAGE.md#use-toggle-group) · [Source](../gallery/examples/toggle_group)   |
| [Tooltip](../include/ImGida/Tooltip.hpp)            | Anchored hints with four preferred sides, automatic flipping, text wrapping, optional shortcuts and theme overrides. [Five examples](#tooltip).                                                                                                                                                                                                                     | [Previews](USAGE.md#use-tooltip) · [Source](../gallery/examples/tooltip)             |

## Current limitations

- Font rasterization, popup shadows and spacing can vary across platforms. Busy and disabled buttons include explicit state glyphs.
- Native keyboard navigation and editing use the host's Dear ImGui configuration. Popup transitions and screen-reader integration are unimplemented.
- Combobox and Command use case-insensitive byte comparisons for ASCII text. Locale-aware matching, ranking, async loading, and virtualization are outside the current implementation. Command shortcuts are display hints. Menu and Select typeahead match ASCII prefixes.
- Input OTP supports printable ASCII. Mobile autofill, code delivery and verification services are outside the component.
- The higher-level recipes cover selected examples. Button Group joins standard-height controls horizontally. Vertical groups support action entries only. Custom widgets do not automatically adopt the shared edges. The host handles file transfers. Item supports square image headers. Custom header and footer callbacks are unavailable. Textarea supports fixed and manually resizable heights. Automatic growth with content is unimplemented. Gallery forms show native examples rather than a full payment or file-import workflow.
- Popup placement adapts to the space around the trigger. Available side and alignment options vary by component. RTL is outside the current scope.
- Calendar, Carousel, Date Picker, Drawer, Sheet and Slider are still unimplemented.

## Gallery examples

Use **Find a component** to filter the sidebar by name or category. In narrow windows, choose a component from the top bar. Use the example picker or the arrows beside it to change the live preview.

The **Code** tab shows the C++ source compiled into the gallery. **Copy code** includes the headers and example function. The **API reference** tab shows the signature, return behavior and parameter details. Use **Copy signature** to copy the declaration.

Drag the vertical divider to resize the sidebar or the horizontal divider to resize the preview and lower pane. Focus a divider and use the arrow keys for small adjustments. Double-click either line to restore its default position. In short windows the lower pane starts collapsed. Select either tab to open it or use the panel button to hide it.

The [13 Button examples](../gallery/examples/button) cover Basic, Size, Default, Outline, Secondary, Ghost, Destructive, Link, Icon, With Icon, Rounded, Spinner and Button Group. Size pairs four text buttons with matching square icon buttons. Spinner shows both placements.

The [Button Group example](../gallery/examples/button/ButtonGrouped.cpp) joins Snooze to an overflow menu. Open **Label As...** and choose Personal, Work or Other. The example keeps the selection across frames.

The [five Badge previews](../gallery/examples/badge) are **Variants**, **With Icon**, **With Spinner**, **Link** and **Custom Colors**. **Link** reports activation so the host can handle navigation.

The [Custom Colors example](../gallery/examples/badge/BadgeColors.cpp) pairs a pale background with darker text in light mode and reverses the contrast in dark mode. Each badge sets its sRGB colors in a separate theme scope.

The [six Checkbox examples](../gallery/examples/checkbox) are **Invalid State**, **Basic**, **Description**, **Disabled**, **Group** and **Table**. The table uses Dear ImGui columns and one ImGida checkbox per row. The header is checked when every row is selected and toggles the entire selection. Narrow windows allow horizontal scrolling.

The [six Switch previews](../gallery/examples/switch) cover **Basic**, **Description**, **Choice Card**, **Disabled**, **Invalid** and **Size**. Each card toggles independently. The **Invalid** example derives its validation state from the caller's setting. **Size** compares the tracks for `Size::ExtraSmall` and `Size::Standard`.

The [six Label examples](../gallery/examples/label) cover **With Input**, **With Checkbox**, **Required**, **Optional**, **Disabled** and **Long Label**. Click a label to focus its editor or toggle the checkbox. Clear the workspace name to see an error, or enable the custom sender to edit its name. The examples own validation and hints. [Label usage](GUIDE.md#use-label)

The [seven Spinner examples](../gallery/examples/spinner) cover **Basic**, **Customization**, **Size**, **Button**, **Badge**, **Input Group** and **Empty**. Compare the rotating arc with Lucide's spoked Loader and try the 12, 16, 24 and 32 px sizes. The payment and validation states are illustrative. In Empty, **Cancel** stops the simulated request and **Try again** restarts it. [Spinner usage](GUIDE.md#use-spinner)

The [four Separator examples](../gallery/examples/separator) cover **Basic**, **Vertical**, **Menu** and **List**. Basic and List fill a column up to 384 logical pixels wide. Vertical uses 20 px dividers between labels. Menu extends the dividers to 40 px to include the descriptions. [Separator usage](GUIDE.md#use-separator)

The [five Toggle examples](../gallery/examples/toggle) cover **Basic**, **Outline**, **With Text**, **Size** and **Disabled**. Bookmark uses the compact outline variant. In Outline, Italic and Bold toggle independently. Size compares 28, 32 and 36 logical pixels. [Toggle usage](GUIDE.md#use-toggle)

### Button Group

The 11 previews use the same [Basic toolbar](../gallery/examples/button/ButtonGrouped.cpp) as Button and [ten more examples](../gallery/examples/button_group). [Button Group usage](GUIDE.md#use-button-group)

| Example       | Try it                                                                             |
| ------------- | ---------------------------------------------------------------------------------- |
| Basic         | Open the ellipsis menu and change the label under **Label As...**.                 |
| Orientation   | Use the vertical plus and minus buttons.                                           |
| Size          | Compare compact, standard and large actions with square icon buttons.              |
| Nested        | Type a message beside a separate tool group.                                       |
| Separator     | Compare the divider between Copy and Paste with the outline borders in Size.       |
| Split         | Activate the text and icon halves independently.                                   |
| Input         | Focus the search editor and click its attached search action.                      |
| Input Group   | Compare the round attachment button and pill-shaped field with Nested.             |
| Dropdown Menu | Toggle Follow or open the adjacent menu and hover Delete Conversation.             |
| Select        | Choose a currency and type an amount. The popup shows the name beside each symbol. |
| Popover       | Open the chevron, enter a task and reopen the panel to see the saved draft.        |

The examples keep state locally. Action counters demonstrate activation. The previews do not record audio, access a clipboard through the mock Copy and Paste actions, modify conversations, submit payments or create pull requests.

### Toggle Group

The [seven previews](../gallery/examples/toggle_group) show how to compose a group with one selection or several independent toggles. [Toggle Group usage](GUIDE.md#use-toggle-group)

- **Basic** starts with Bold, Italic and Underline off. Select any combination.
- **Outline** starts with All selected. Choose Missed, then choose it again to clear the filter.
- **Size** gives the compact and standard rows separate selections. **Spacing** uses an 8 px gap.
- **Vertical** starts with Bold and Italic on and uses a 4 px gap. **Disabled** locks all three controls.
- **Custom** draws four 64 × 64 font cards using the gallery's Geist faces. Its inline hint shows the C++ font array entry for the active weight. The host supplies the fonts.

Each Copy action includes the option definitions shared by the examples. The copied snippets compile independently of the gallery.

### Input

[14 examples](../gallery/examples/input) cover single-line editing, validation, composition and form actions. [Input usage](GUIDE.md#use-input)

| Preview      | What to try                                                                                                       |
| ------------ | ----------------------------------------------------------------------------------------------------------------- |
| API Key      | Type a test value to see masking. The demo keeps the string in memory and provides no encrypted storage.          |
| Basic        | Enter text, select a range and undo an edit.                                                                      |
| Field        | Click Username to focus the editor.                                                                               |
| Field Group  | Edit both fields and choose Reset.                                                                                |
| Disabled     | Tab past the disabled email field.                                                                                |
| Invalid      | Enter text to clear the red label and border.                                                                     |
| File         | Choose a PNG, JPEG, WebP or GIF from the local browser. The example displays the name without uploading the file. |
| Inline       | Press Enter or click Search.                                                                                      |
| Grid         | Tab between the two name fields.                                                                                  |
| Required     | Leave the field empty and move focus away to trigger validation.                                                  |
| Badge        | Click Webhook URL beside the Beta badge.                                                                          |
| Input Group  | Edit the domain after the fixed prefix. Hover the info icon for a hint.                                           |
| Button Group | Search with a button joined to the editor.                                                                        |
| Form         | Edit the contact details, select a country and choose Cancel to restore the initial values.                       |

Search and Submit report activation locally. The examples send no requests. Focus and validation use borders without outer shadows. The Form preview is 512 logical pixels high to fit all its controls.

### Textarea

[Six examples](../gallery/examples/textarea) adapt to narrow columns. Each editable example keeps its own text and height. [Textarea usage](GUIDE.md#use-textarea)

| Preview  | What to try                                                                                       |
| -------- | ------------------------------------------------------------------------------------------------- |
| Basic    | Type a long line, press Enter and drag the lower-right grip.                                      |
| Field    | Click Message to focus the editor below the helper text.                                          |
| Disabled | Try typing or dragging the dimmed grip. Both are disabled.                                        |
| Invalid  | Enter non-whitespace text to clear the red label and border.                                      |
| Button   | Use the full-width Send message action. The gallery counts activations locally and sends no data. |
| Output   | Search the read-only output and press Enter to select a match.                                    |

### Input Group

The [13 previews](../gallery/examples/input_group) include four placements grouped under **Align** in the example picker. [Input Group usage](GUIDE.md#use-input-group)

| Preview              | What to try                                                                                                                                                                                                                        |
| -------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Basic                | Filter a local list of 12 component names.                                                                                                                                                                                         |
| Align / inline-start | Click the search icon to focus the editor.                                                                                                                                                                                         |
| Align / inline-end   | Use the eye button to reveal or hide a test password.                                                                                                                                                                              |
| Align / block-start  | Compare the name header with the C++ editor toolbar. Copy the sample or your own text.                                                                                                                                             |
| Align / block-end    | Enter an amount or write a comment. Post disables above 280 Unicode code points.                                                                                                                                                   |
| Icon                 | Compare leading, trailing, paired and multiple icons.                                                                                                                                                                              |
| Text                 | Edit a value between fixed affixes. The message footer counts down from 120.                                                                                                                                                       |
| Button               | Copy the link, open the connection warning, toggle the star or press Search. The pill uses circular icon buttons and a filled blue star marks a favorite. The warning is sample text. The gallery does not inspect the connection. |
| Kbd                  | Use Command+K on macOS or Ctrl+K elsewhere while the preview is visible. The 20-pixel keycaps use a 6-pixel trailing inset, independent of the search icon.                                                                        |
| Dropdown             | Copy a sample path under `Documents/` or choose Documentation, Blog Posts or Changelog as the search scope. Settings and Open location record local activations.                                                                   |
| Spinner              | Compare four animated placements. Loading states are illustrative.                                                                                                                                                                 |
| Textarea             | Move the caret to update the line and column, copy the C++ snippet or reset it.                                                                                                                                                    |
| Custom Input         | Type or paste multiple lines. The editor grows to six lines, then scrolls.                                                                                                                                                         |

Search, Post, Run and Submit record activations locally. The gallery sends no requests and executes no code from the editor. The two custom control examples each use a 4 KiB buffer including the terminator. The host chooses the capacity when supplying its own editor. The code editor toolbar uses Lucide FileCode2 for the file glyph. The standard Textarea retains its fixed and draggable height options.

### Input OTP

The [nine previews](../gallery/examples/input_otp) use a single keyboard stop per code. [Input OTP usage](GUIDE.md#use-input-otp)

| Preview      | What to try                                                                                 |
| ------------ | ------------------------------------------------------------------------------------------- |
| Basic        | Click a digit in 123456 to replace it. Paste a complete code into any slot.                 |
| Pattern      | Click Digits Only to focus the editor. Letters and punctuation are filtered out.            |
| Separator    | Drag across three pairs and copy the selection without the separators.                      |
| Disabled     | Tab skips the prefilled code.                                                               |
| Controlled   | Type a code to update the caption, then clear it to restore the hint.                       |
| Invalid      | Each group uses the same red border as an invalid Input. Replace a zero to clear the error. |
| Four Digits  | Enter a four-digit PIN.                                                                     |
| Alphanumeric | Mix upper- and lowercase letters with numbers in two groups of three.                       |
| Form         | Verify with 123456 or press Enter. Resend Code clears the field and focuses it again.       |

The form simulates verification locally. Resend, recovery and support show local feedback. The gallery sends no email or network requests.

### Field

The [11 examples](../gallery/examples/field) use caller-owned values and synchronous callbacks. [Field usage](GUIDE.md#use-field)

| Preview        | What to try                                                                                                                                                                           |
| -------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Payment Method | Use fictional details. Choose a month and year, toggle the billing checkbox, then cancel or submit to reset the local draft. Submit also reports activation. No payment is processed. |
| Input          | Click Username or Password to focus the corresponding editor. Compare the two helper positions.                                                                                       |
| Textarea       | Drag the corner to resize Feedback from 64 to 192 logical pixels.                                                                                                                     |
| Select         | Pick a department or return to Choose department to clear it.                                                                                                                         |
| Slider         | Drag either handle or focus it and use Left and Right in $10 steps. This is a custom gallery control built with Dear ImGui.                                                           |
| Fieldset       | Edit the street and the two address columns. FieldRow stacks columns at narrow widths.                                                                                                |
| Checkbox       | Choose desktop items independently and toggle sync below the divider.                                                                                                                 |
| Radio          | Move between subscription plans with Up and Down.                                                                                                                                     |
| Switch         | Click the label or the track to toggle multi-factor authentication locally.                                                                                                           |
| Choice Card    | Click the description to select a compute environment. Home and End select the first and last enabled cards.                                                                          |
| Field Group    | Try the disabled Responses checkbox. Manage tasks focuses the task notification controls.                                                                                             |

### Select

The [six examples](../gallery/examples/select) show the closed trigger and its live popup in the same preview. [Select usage](GUIDE.md#use-select)

| Preview                 | What to try                                                                                                                                                 |
| ----------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Basic                   | Pick a fruit and reopen the list. Choose Select a fruit to clear the value.                                                                                 |
| Align Item With Trigger | Start with Banana, then switch off Align Item to open the popup at the trigger edge.                                                                        |
| Groups                  | Move between Fruits and Vegetables. Headings and the divider are skipped during selection.                                                                  |
| Scrollable              | Browse 27 time zones in five groups. Hover either edge arrow, scroll the wheel or type a prefix such as “Japan”. Press End and Enter, then reopen the list. |
| Disabled                | Clicking the trigger has no effect. Tab skips it.                                                                                                           |
| Invalid                 | A red label, border and message identify the error. Choose a fruit to clear it or reset to the placeholder to show it again.                                |

### Combobox

The [ten examples](../gallery/examples/combobox) use the same in-place focus and error borders as Input. Only the suggestions panel casts a shadow. [Combobox usage](GUIDE.md#use-combobox)

| Preview        | What to try                                                                                         |
| -------------- | --------------------------------------------------------------------------------------------------- |
| Basic          | Type “vul” to find Vulkan. Press Enter to select it, then reopen to see all five renderers.         |
| Multiple       | Add Metal alongside OpenGL. Remove a chip by clicking it or pressing Backspace with an empty query. |
| Clear Button   | Click the × to clear OpenGL. Pick another renderer to bring the clear button back.                  |
| Groups         | Type “Europe” to filter by region. Clear the query and scroll through the groups.                   |
| Custom Items   | Look for a country by name. The second line shows its region and country code.                      |
| Invalid        | Choose a renderer to clear the red border.                                                          |
| Disabled       | The dimmed input ignores clicks and keyboard input.                                                 |
| Auto Highlight | Type “1” to highlight Direct3D 11, then “2” to highlight Direct3D 12.                               |
| Popup          | Open the button and type in the search field above the country list.                                |
| Input Group    | Click the globe to focus the time zone search.                                                      |

### Radio Group

The [six examples](../gallery/examples/radio_group) use a single caller-owned index. Select an option by clicking its label or description, or move between enabled options with the arrow keys. [Radio Group usage](GUIDE.md#use-radio-group)

| Preview     | What to try                                                                                      |
| ----------- | ------------------------------------------------------------------------------------------------ |
| Basic       | Comfortable starts selected. Click Compact and press Home to return to Default.                  |
| Description | Click the text below a label to choose that spacing. Descriptions wrap with the available width. |
| Choice Card | Select Plus, Pro or Enterprise by clicking anywhere on the card.                                 |
| Fieldset    | Compare monthly, yearly and lifetime plans under the Subscription Plan legend.                   |
| Disabled    | Only the first choice is disabled. Move between Option 2 and Option 3.                           |
| Invalid     | Choose a different notification preference to clear the red labels and outlines.                 |

### Alert

The [five examples](../gallery/examples/alert) show how to combine an inline message with optional icons and actions. Resize the gallery to see the description wrap and the action move below the text when space is tight. [Alert usage](GUIDE.md#use-alert)

| Preview       | What to try                                                                                       |
| ------------- | ------------------------------------------------------------------------------------------------- |
| Overview      | Compare the payment confirmation and feature announcement with different leading icons.           |
| Basic         | Use the checkmark, title and muted description for a confirmation.                                |
| Destructive   | The icon, title and description use the error color while the border stays neutral.               |
| Action        | Click Enable to preview dark mode inside the alert. Click Disable to return to the gallery theme. |
| Custom Colors | Switch themes to see the amber warning palette change.                                            |

### Attachment

Set `.shimmer = true` on `AttachmentOptions` to animate only the filename, including on cards in an `AttachmentGroup`. Like [Marker](#marker), shimmer defaults to off. Transfer state controls the default icon independently.

The [six examples](../gallery/examples/attachment) use local state and [bundled office thumbnails](../gallery/assets/README.md). When copying the image examples, supply three square texture references in workspace, desk and office order. [Attachment usage](GUIDE.md#use-attachment)

| Preview  | What to try                                                                                                                                        |
| -------- | -------------------------------------------------------------------------------------------------------------------------------------------------- |
| Overview | Compare the three vertical thumbnails with two horizontal files. Remove a file and restore it.                                                     |
| Image    | Remove any thumbnail with its top-right button. Scroll sideways in a narrow window.                                                                |
| States   | Compare the dashed pending card, shimmering upload and processing titles, failed upload and completed report. Retry simulates a successful upload. |
| Sizes    | Compare the 58, 46 and 38 logical pixel heights for Standard, Compact and ExtraSmall.                                                              |
| Group    | Scroll horizontally using a trackpad or Shift and the wheel. The strip fades at the edges and snaps to a card.                                     |
| Trigger  | Click the filename or card to open the dialog. Copy puts the filename on the clipboard. Remove hides the card until restored.                      |

The Trigger example uses the standard ImGida dialog with a dimmed backdrop. Dismiss the dialog with Escape, the close button or a click outside.

### Avatar

The [nine examples](../gallery/examples/avatar) use [bundled portrait textures](../gallery/assets/README.md#avatar-portraits). Each copied example includes an `AvatarImages` structure. Pass `AvatarImages{}` to try the initials or populate the fields with your own textures. [Avatar usage](GUIDE.md#use-avatar)

| Preview                | What to try                                                                                                                                |
| ---------------------- | ------------------------------------------------------------------------------------------------------------------------------------------ |
| Overview               | Compare a portrait, an online badge and a group with a count.                                                                              |
| Basic                  | Leave the texture empty to show the initials CN.                                                                                           |
| Badge                  | Add a green status dot to the lower-right edge.                                                                                            |
| Badge with Icon        | Place a plus glyph inside the badge.                                                                                                       |
| Avatar Group           | Three 32-pixel circles overlap by 8 logical pixels each.                                                                                   |
| Avatar Group Count     | Append a muted +3 circle.                                                                                                                  |
| Avatar Group with Icon | Use a plus icon in the final circle.                                                                                                       |
| Sizes                  | Compare 24, 32 and 40 logical pixels on a shared centerline.                                                                               |
| Dropdown               | Click the avatar or focus it and press Space. Choose a menu action or press Escape to dismiss it. The gallery records activations locally. |

### Empty

The [seven examples](../gallery/examples/empty) use the same panel for different actions and media. Each action increments the local preview counter. The host application handles file selection, messaging, navigation and search. [Empty usage](GUIDE.md#use-empty)

| Preview      | Behavior                                                                                        |
| ------------ | ----------------------------------------------------------------------------------------------- |
| Overview     | Create Project and Import Project stack in narrow panels. Learn More stays centered below them. |
| Error        | A destructive icon on a tinted tile highlights a failed request above the Try Again button.     |
| Outline      | A rounded dashed border surrounds the cloud icon, description and Upload Files button.          |
| Background   | A translucent theme color fills a panel with a minimum height of 384 logical pixels.            |
| Avatar       | A 48 px portrait sits above the offline message and Leave Message button.                       |
| Avatar Group | Three 48 px portraits overlap by 8 px above Invite Members.                                     |
| InputGroup   | Press `/` to focus search and Enter to submit. Contact support is a separate link.              |

### Item

The [ten examples](../gallery/examples/item) use the gallery’s existing [office thumbnails and portraits](../gallery/assets/README.md). In copied examples, pass an array of three square textures for Image and Header. The people examples accept `AvatarImages` and show initials when a portrait is missing. [Item usage](GUIDE.md#use-item)

| Preview  | Behavior                                                                                         |
| -------- | ------------------------------------------------------------------------------------------------ |
| Overview | The Action button has its own target. The verification row activates anywhere.                   |
| Variant  | Compare transparent, outline and muted surfaces.                                                 |
| Size     | Compare Default, Small and ExtraSmall spacing and text.                                          |
| Icon     | A shield marks the security notice. Review is an independent action.                             |
| Avatar   | Use a single portrait with a circular plus button or a group with an Invite button.              |
| Image    | Show a thumbnail, track title, muted album name, artist and duration.                            |
| Group    | Click a plus to mark a person as added. Click the check to undo.                                 |
| Header   | Three cards place square images above their text and switch to compact spacing at narrow widths. |
| Link     | Click either row or focus it and press Space. The preview counts activations locally.            |
| Dropdown | Open Select, type the start of a name and press Enter, or click a row. Escape cancels.           |

### Kbd

`Kbd` displays a keycap with a minimum width and height of 20 logical pixels. `KbdGroup` skips empty labels and spaces the remaining caps 4 pixels apart by default. Set `KbdGroupOptions::gap`, `separator` or `colors` to customize the group.

| [Example](../gallery/examples/kbd) | Interaction                                                             |
| ---------------------------------- | ----------------------------------------------------------------------- |
| Overview                           | Compare modifier symbols with two keys separated by a plus sign.        |
| Group                              | Each shortcut occupies one cap inside the sentence.                     |
| Button                             | Click Accept or its Return keycap. Both activate the same button.       |
| Tooltip                            | Hover Save and Print or focus them with Tab. Escape dismisses the hint. |
| Input Group                        | Press Command+K on macOS or Ctrl+K elsewhere to focus search.           |

The button and tooltip examples display shortcut hints. The search example binds the shortcut with `ImGui::Shortcut` and reserves the suffix width with `KbdGroupWidth`.

### Marker

[`Marker`](../include/ImGida/Marker.hpp) uses muted text and wraps within the available width. Pass `MarkerOptions` for a themed icon or animation. The overload taking a variant and a leading content callback still accepts custom drawing.

| [Example](../gallery/examples/marker) | Behavior                                                                                                                                                |
| ------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Overview                              | Combine a branch change, a spinning status, a divider and a file count.                                                                                 |
| Variants                              | Compare Default, Separator and Border.                                                                                                                  |
| Status                                | Pass SpinnerIcon to an inline note or a separator.                                                                                                      |
| Shimmer                               | Animate only the label while the separator lines stay still.                                                                                            |
| Separator                             | Center a date, elapsed time or conversation note between equal rules.                                                                                   |
| Border                                | Separate left-aligned rows with a bottom rule.                                                                                                          |
| With Icon                             | Place an icon alongside the text or stack it above a centered label.                                                                                    |
| Links and Buttons                     | Click the icon or label, or focus the action with Tab and press Space. The gallery counts activations locally. The host handles navigation and changes. |

### Progress

[`Progress`](../include/ImGida/Progress.hpp) displays the current fraction without taking keyboard focus. The gallery shares its [slider helper](../gallery/examples/Slider.hpp) with Field. The white thumb shows a gray ring only on thumb hover or during dragging.

| [Example](../gallery/examples/progress) | Behavior                                                                                                                 |
| --------------------------------------- | ------------------------------------------------------------------------------------------------------------------------ |
| Overview                                | A 335 px bar shows 66% completion.                                                                                       |
| Label                                   | A 384 px bar shows Upload progress and 56%. The caption shortens to fit beside the percentage.                           |
| Controlled                              | Start at 50%. Drag the slider, click its track or use Left and Right to adjust the value one percentage point at a time. |
| History                                 | The segmented track splits the latest CPU sample into user, system and idle time. Hover for earlier readings.            |

### Table

The [Table component](../include/ImGida/Table.hpp) distributes spare width by column weight after reserving each minimum width. Columns support left, center or right alignment. Body text uses the theme color and a single line by default. Hover over shortened text to see the full value.

Set `TableColumn::textColor` to override the body text color or enable `TableColumn::wrap` to fit long values on multiple lines. Each row grows to fit its tallest cell. The gallery uses both options in its [API reference](../gallery/ExamplePage.cpp).

| [Example](../gallery/examples/table)                 | Behavior                                                                                                                                        |
| ---------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------- |
| Overview                                             | Seven invoice rows show emphasized IDs, right-aligned amounts, a shaded total and a centered caption.                                           |
| Footer                                               | Three sample rows use the same illustrative $2,500 footer as Overview. The display value is independent of the visible rows.                    |
| Actions                                              | Open the menu on a product to edit, duplicate or delete it locally. Editing opens a dialog. Deleting the last product reveals a restore button. |
| Wrapped cells                                        | A muted notes column wraps long text and preserves an explicit line break.                                                                      |
| [Tree rows](../gallery/examples/table/TableTree.cpp) | Expand a folder, select a file and compare its size with the total using an inline bar.                                                         |

### Data Table

The [payments example](../gallery/examples/data_table/DataTableOverview.cpp) uses the native ImGida grid. Type part of an email, click **Email** to sort, or open **Columns** to show or hide fields. A row’s menu can copy its payment ID, show the customer email or open payment details.

- Set `DataTableColumn::sortable` on individual columns or `DataTableOptions::sortAll` for all data columns. Sorting starts ascending and reverses on each subsequent click. Equal values retain input order. The optional `less` callback compares two rows in ascending order.
- Filtering and default text ordering ignore ASCII case. `filterColumn` uses the original zero-based column index. Its default of `-1` searches every cell, including hidden columns. Use `hideable = false` to keep a column visible.
- The header checkbox selects or clears the current page. Its dash indicates a partial selection. The count covers all filtered rows across pages. Selections remain in `DataTableState::selected` by row ID when filtered out.
- The default page holds ten rows, so the five payments fit on one page. Set `pageSize` to a smaller value to exercise the page buttons, or zero to display all matches.
- Rows and cells are borrowed for one call. Apply edits to the source after the table returns. Sorting leaves the original row order intact.

### Breadcrumb

The [Breadcrumb component](../include/ImGida/Breadcrumb.hpp) accepts a path of `Option` values. The last entry is the current page. Disabled ancestors are skipped during keyboard navigation. The return value is the original path index of an activated ancestor, including selections from the overflow menu, or `-1`. On narrow layouts the path can wrap between items.

| [Example](../gallery/examples/breadcrumb) | Behavior                                                                                             |
| ----------------------------------------- | ---------------------------------------------------------------------------------------------------- |
| Overview                                  | Open the ellipsis to reach hidden ancestors. The four visible items include the ellipsis.            |
| Basic                                     | Activate Home or Components with the mouse or keyboard. Breadcrumb is the current page.              |
| Custom separator                          | Pass `Lucide::ImGui::Dot` to replace the default chevron.                                            |
| Dropdown                                  | Open Components to choose Documentation, Themes or GitHub. The menu aligns to the start of the link. |
| Collapsed                                 | Set `overflowMenu` to false to show a passive ellipsis without a tab stop.                           |
| Link component                            | Supply `renderLink` to display a route tooltip on hover or keyboard focus. The host handles routing. |

### Command

[`Command` and `CommandDialog`](../include/ImGida/Command.hpp) filter labels and group names as you type. Up and Down skip disabled entries. Enter invokes the highlighted result. The returned index refers to the original options. The host dispatches actions and binds shortcuts. [Command usage](GUIDE.md#use-command)

| [Example](../gallery/examples/command) | Behavior                                                                                           |
| -------------------------------------- | -------------------------------------------------------------------------------------------------- |
| Overview                               | Search inline. Calculator is disabled. A height of zero reserves space for all unfiltered results. |
| Basic                                  | Open the dialog and type to filter the three suggestions. Escape or a click outside dismisses it.  |
| Shortcuts                              | Profile, Billing and Settings show right-aligned keyboard hints.                                   |
| Groups                                 | A divider separates Suggestions and Settings when both groups have matches.                        |
| Scrollable                             | Use the wheel or arrow keys to reach more results while the search field stays visible.            |

The command dialog fits its results up to a default list height of 280 logical pixels. Its 384-pixel panel has a soft shadow and a dimmed backdrop without blur. The backdrop uses 20% black in the light theme and 55% in the dark theme.

### Menubar

Click a trigger to open its menu, then move across the bar to switch sections. Use Right to enter a submenu and Left to return. Escape dismisses one level. The gallery counts activations locally. Applications handle commands and bind shortcuts. [Menubar usage](GUIDE.md#use-menubar)

| [Example](../gallery/examples/menubar) | Behavior                                                                                          |
| -------------------------------------- | ------------------------------------------------------------------------------------------------- |
| Overview                               | Explore File, Edit, View and Profiles. The disabled New Incognito Window label wraps inside File. |
| Checkbox                               | Toggle independent View and Format settings. Force Reload is disabled.                            |
| Radio                                  | Choose one profile and one theme. The choices stay local to the example.                          |
| Submenu                                | Open File → Share or Edit → Find with the pointer or keyboard.                                    |
| With Icons                             | File shows shortcut hints. Hover Delete under More to see the destructive highlight.              |

The top-level panel has a compact shadow. Each submenu overlaps its parent by 4 logical pixels and casts a wider shadow below it. Both use a single 1 px outline at 10% of the foreground color. ImGida approximates the browser shadows with gradients shared with Dropdown Menu.

### Tabs

Use Left and Right for a horizontal list or Up and Down for a vertical list. Home and End select the first and last enabled tabs. When space is tight, horizontal tabs share the available width. Hover a shortened label to read it in full. [Tabs usage](GUIDE.md#use-tabs)

| [Example](../gallery/examples/tabs) | Behavior                                                                                                           |
| ----------------------------------- | ------------------------------------------------------------------------------------------------------------------ |
| Overview                            | Switch between Overview, Analytics, Reports and Settings. The selected panel wraps its content below the tab list. |
| Line                                | A two-pixel line marks the selected tab.                                                                           |
| Vertical                            | Password starts selected. Every row spans the width of the longest label.                                          |
| Disabled                            | Home stays selected. The disabled tab ignores clicks and keyboard navigation.                                      |
| Icons                               | Switch between Preview and Code using tabs with leading Lucide icons.                                              |

### Alert Dialog

[`AlertDialog`](GUIDE.md#use-alert-dialog) returns `DialogResult::Confirm` or `DialogResult::Cancel` once on dismissal. Cancel gets initial keyboard focus. Press Escape to cancel. Clicking outside keeps the prompt open. The backdrop dims the gallery without blur, using 10% black in light mode and 55% in dark mode.

| [Example](../gallery/examples/alert_dialog) | Behavior                                                                                             |
| ------------------------------------------- | ---------------------------------------------------------------------------------------------------- |
| Overview                                    | The default 384 px panel places Cancel and Continue at the right of the footer.                      |
| Basic                                       | A longer explanation wraps and increases the panel height.                                           |
| Small                                       | A centered 320 px prompt splits the footer evenly between Don't allow and Allow.                     |
| Media                                       | A 40 px icon tile sits beside the project sharing prompt. A square image can replace the icon.       |
| Small with Media                            | A Bluetooth icon sits above the centered accessory prompt.                                           |
| Destructive                                 | Delete Chat uses a red icon and action. Settings shows local guidance and Back restores the message. |

The examples count confirmed actions locally. They do not modify accounts, share data, delete chats or connect devices.

### Context Menu

Right-click the dashed area or focus it and press Menu or Shift+F10. Use arrow keys or type a label prefix to navigate. Escape closes one level at a time. The [Context Menu API](GUIDE.md#use-context-menu) also works on an existing item.

| [Example](../gallery/examples/context_menu) | Behavior                                                                                            |
| ------------------------------------------- | --------------------------------------------------------------------------------------------------- |
| Overview                                    | Open More Tools, toggle bookmarks or full URLs, and choose a person.                                |
| Basic                                       | Back and Reload are enabled. Forward is disabled.                                                   |
| Submenu                                     | Hover More Tools or press Right to open a 144 px panel. Left returns to the parent.                 |
| Shortcuts                                   | Right-aligned key hints follow the enabled state of each action.                                    |
| Groups                                      | Labels and dividers separate file, editing, clipboard and delete actions.                           |
| Icons                                       | Lucide icons identify Copy, Cut, Paste and Delete.                                                  |
| Checkboxes                                  | Toggle three independent settings while the menu stays open.                                        |
| Radio                                       | People and Theme each keep one selection. The theme selection is local to the example.              |
| Destructive                                 | Delete uses red text and a tinted highlight.                                                        |
| Sides                                       | Four targets demonstrate top, right, bottom and left placement. Side panels use centered alignment. |

See [Interaction and layout](#interaction-and-layout) for menu dimensions and submenu positioning.

### Dialog

[`Dialog`](GUIDE.md#use-dialog) keeps the underlying window inactive and uses the same blur-free backdrop as Alert Dialog. The overlay is 10% black in light mode and 55% in dark mode. Escape or a click on the backdrop dismisses the dialog.

| [Example](../gallery/examples/dialog) | Behavior                                                                                                                              |
| ------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------- |
| Overview                              | Edit Name and Username. Save changes keeps the edits locally. Cancel, Escape, the corner button and outside clicks discard the draft. |
| Custom Close Button                   | Select and copy the read-only link. The 448 px panel has a left-aligned Close action.                                                 |
| No Close Button                       | The title and description use the full content width. Escape and outside clicks still work.                                           |
| Sticky Footer                         | Scroll the text while the header and the Close action stay in place.                                                                  |
| Scrollable Content                    | The body grows to 476 logical pixels, then scrolls under a fixed header. Reopening returns to the top.                                |

Use the mouse wheel or Page Up and Page Down to scroll the focused body. Sticky Footer uses a fixed `scrollHeight`. Scrollable Content uses `maxBodyHeight` so shorter content takes less space. Both fit the available viewport. For wide content such as a table, enable `horizontalBodyScroll` to show each scrollbar as needed.

### Dropdown Menu

Activate a [dropdown trigger](GUIDE.md#use-dropdown-menu) with a click, Enter or Space. Use the arrow keys or type the start of a label to navigate. Right opens a submenu. Left or Escape returns to its parent. The root menu flips above the trigger when more room is available there and scrolls if needed.

| [Example](../gallery/examples/dropdown_menu) | Behavior                                                                               |
| -------------------------------------------- | -------------------------------------------------------------------------------------- |
| Overview                                     | Open Invite users to see the nested Email, Message and More actions.                   |
| Basic                                        | My Account groups related actions. API is disabled.                                    |
| Submenu                                      | Open Invite users → More options to reach Calendly, Slack and Webhook.                 |
| Shortcuts                                    | Right-aligned hints show the application’s key bindings.                               |
| Icons                                        | Leading icons identify account actions. Log out uses destructive styling.              |
| Checkboxes                                   | Status Bar and Panel toggle independently. Activity Bar is disabled.                   |
| Checkboxes Icons                             | Each notification preference has a leading icon and a trailing checkmark when enabled. |
| Radio Group                                  | Choose Top, Bottom or Right for the panel position.                                    |
| Radio Icons                                  | Choose one payment method. The checkmark moves while the payment icons stay in place.  |
| Destructive                                  | Edit and Share appear above a divider and a red Delete action.                         |
| Avatar                                       | The menu aligns to the right edge of the avatar button.                                |
| Complex                                      | Explore recent projects, theme choices, and notification toggles under Settings.       |

The examples keep choices and action counts local to the gallery.

### Hover Card

Attach `HoverCard` to the preceding item with a stable ID. The preview opens after 350 ms of hover or immediately on keyboard focus. You have 180 ms to cross the gap. Press Escape to dismiss the preview until the pointer or focus leaves the trigger.

| [Example](../gallery/examples/hover_card) | Interaction                                                                                   |
| ----------------------------------------- | --------------------------------------------------------------------------------------------- |
| Overview                                  | Hover the link or focus it with Tab to preview ImGida. Move into the card to keep it open.    |
| Basic                                     | Pass the preview callback with an explicit width and preferred side.                          |
| Sides                                     | Hover Left, Top, Bottom or Right. The card flips when the preferred side has too little room. |

`HoverCardOptions` uses logical pixels for `width`, `sideOffset` and `alignOffset`. The default width is 256. The card sits 4 pixels from the trigger and shifts 4 pixels right or down along its edge. Set `alignOffset` to zero to center it. Set `openDelay` and `closeDelay` in seconds.

### Popover

`Popover` centers the panel below the trigger by default. Set `PopoverOptions::align` to match either edge. When there is too little room below, the panel opens above if that side offers more space. Click outside or press Escape to dismiss it.

| [Example](../gallery/examples/popover) | Interaction                                                                                                       |
| -------------------------------------- | ----------------------------------------------------------------------------------------------------------------- |
| Overview                               | Edit Width, Max. width, Height and Max. height in a centered 320-pixel panel. Click a label to focus its input.   |
| Basic                                  | Open a 288-pixel panel aligned to the start of its button. `PopoverHeader` draws the title and muted description. |
| Align                                  | Try Start, Center and End. Each compact trigger opens a 160-pixel panel.                                          |
| With Form                              | Change Width and Height in a 256-pixel panel. Close and reopen it to see your edits.                              |

### Tooltip

Call `Tooltip(text, options)` after the item you want to describe. A tooltip takes no layout space and lets pointer events pass through. Use a Popover for interactive content. The gallery uses the same tooltip for shortened labels and for actions in Item, Input and Input Group.

| [Example](../gallery/examples/tooltip) | Interaction                                                                                                     |
| -------------------------------------- | --------------------------------------------------------------------------------------------------------------- |
| Overview                               | Hover the button or focus it with Tab. Escape hides the hint until the pointer or focus leaves.                 |
| Side                                   | Try Top, Right, Bottom and Left. The bubble stays inside the viewport.                                          |
| With Keyboard Shortcut                 | Copy `ImGida` by clicking the button or using the displayed shortcut while focused. The host binds the command. |
| Disabled Button                        | Hover the disabled button to see a wrapped explanation.                                                         |
| Custom                                 | Override the theme colors, spacing, radius, delay and arrow for one hint.                                       |

## Interaction and layout

The gallery’s **Edit profile** [Dialog](../gallery/examples/dialog/DialogOverview.cpp) measures 384 × 305 logical pixels with the bundled fonts. The header uses a 16 px title line and an 8 px gap before the description. The close button sits 8 px from the top and right edges. Each label sits 8 px above its editor, with 20 px between fields. The footer includes a 1 px divider and 16 px padding around the actions.

Editors and Select use a 1.5 px focus border inside the control bounds. Set [`Theme::inputFocusBorder`](GUIDE.md#use-a-theme) to adjust its color. Invalid editors keep their error color. Buttons and grouped actions retain their resting appearance during keyboard focus. Pointer hover and activation still give visual feedback.

In the Menubar [Submenu example](../gallery/examples/menubar/MenubarSubmenu.cpp), choose **File → Share → Notes** or **Edit → Find → Find Next**. The 288 × 32 example has 24 px rounded triggers with 6 px horizontal padding and 2 px gaps. The File popup measures 144 × 73 and Share measures 128 × 92. Native interaction tests check placement, switching sections, nested activation, keyboard traversal, shadow depth, checkbox and radio state, and dismissal at 1×, 1.5× and 2× layout scales.

In **Dropdown Menu**, choose **Open → Invite users**. The gallery’s 160 × 339 panel starts 4 logical pixels below the trigger. The 96 × 101 submenu overlaps the parent by 4 px and starts 3 px above the highlighted row. Longer action labels expand the submenu. Both panels use a one-pixel outer border. The submenu casts a wider downward shadow. [Dropdown Menu example](../gallery/examples/dropdown_menu/DropdownMenuOverview.cpp)

The default ContextMenu is 192 logical pixels wide. The Overview example measures 274 high, including 28 px action rows, a 24 px group heading, two full-width separators and 4 px of outer padding. The 176 × 166 More Tools panel overlaps its parent by 4 px and starts 4 px below the top of its trigger row. When the pointer enters Developer Tools, the highlight follows it into the submenu. [Context Menu example](../gallery/examples/context_menu/ContextMenuOverview.cpp)

Both panels have a one-pixel outer ring at 10% foreground opacity. A rounded gradient draws the two downward shadows along the panel edges.

## Verification

The gallery uses these reference sizes in logical pixels. Button pairs a 66 × 32 text button with a 32 × 32 icon button. Input uses a 320 × 32 field, Badge is 20 high, and the vertical Attachment example uses 120-wide cards.

The native gallery was built and rendered on macOS with Dear ImGui 1.92.7, GLFW and OpenGL. The interaction suite exercises text buffer growth, OTP grouping, filtering, clipboard, selection and deletion, keyboard selection through disabled matches, chip selection/removal, radio navigation, menu activation, modal dismissal, and restoration of host IDs and colors. Source-tree and installed-package consumers also exercised Button, Checkbox and Switch, keyboard focus, state transitions, sizing, and DPI. See the [build and test commands](DEVELOPMENT.md#development-tools).

Native input-event regressions cover focus borders, dialog geometry, blur, checkbox/radio menu persistence, submenu hover and Escape, typeahead plus Enter, Shift+F10, outside dismissal, Select clearing, and Hover Card delay and dismissal. The native interaction suite also ran with AddressSanitizer and UndefinedBehaviorSanitizer. Desktop and narrow gallery renders were exercised at 1060 and 445 logical pixels wide.

The interaction suite checks the size, placement, tint and alpha of custom icons and verifies that missing or zero-size icons consume no space. It also checks that built-in indicators preserve their tint and correctly handle 16-bit index rollover. The compiler validates the triangle indices and contour boundaries of each [built-in icon](DEPENDENCIES.md#updating-built-in-icons).
