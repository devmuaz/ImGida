# Changelog

## [Unreleased]

### Fixed

- Titles in `Dialog` and `AlertDialog` and legends in `FieldSet` now use `Theme::typography.heading.font` at their existing sizes. An explicit component font takes precedence. The fallback remains `Theme::mediumFont`.

### Documentation

- Documented font selection and sizing for headings, dialog titles and field legends.
- Clarified how masking affects clipboard shortcuts, how to reset `PasswordField` after replacing its buffer, and when the `CopyField` confirmation clears.

## [v0.5.0](https://github.com/devmuaz/ImGida/releases/tag/v0.5.0) — 2027-01-02

### Added

- `PasswordField` edits a fixed-size buffer with a visibility button, independent Enter submission and an editor reset when the host replaces the password.
- `CopyField` displays selectable, read-only text with an inline button that copies the entire value and briefly confirms the action.
- `Input` also edits fixed-capacity UTF-8 buffers in place through `std::span<char>`. Typing and pasting respect character boundaries.
- `IsWindowAppearing` lets a window, dialog or scroll area set initial focus or reveal a selection each time it opens.
- `CanCopyToClipboard` and `CopyToClipboard` let custom copy actions use the same host clipboard support as `CopyField`.

## [v0.4.0](https://github.com/devmuaz/ImGida/releases/tag/v0.4.0) — 2027-01-02

### Added

- `Theme::controlSize` sets a shared size for buttons, navigation, tabs, choice controls and single-line fields. Button, button group, toggle and toggle group sizes are now optional. Explicit sizes still take precedence.
- `EmptyMediaVariant::Destructive` gives error states a theme-colored icon and softly tinted tile.
- `TreeTable` displays hierarchical or flat data with a pinned header, virtualized rows, keyboard and pointer controls, icons, tooltips and inline fraction bars.
- `SegmentedProgress` draws proportional color segments from counts or fractions.
- `DialogOptions::maxBodyHeight` lets a dialog fit short content and scroll longer content with a pinned footer. `horizontalBodyScroll` supports wide content such as tables.
- The optional `ImGida/integrations/RichMarkdown.hpp` header renders themed Markdown using the host's imgui_rich_md context.
- `Progress` honors `Style::gap` between the caption and track. The default remains 12 logical pixels.
- `ContainerOptions::minHeight` reserves space on the first frame of an auto-sized container, card or panel.

### Documentation

- Expanded the public C++ reference in the headers, including animation timing, style precedence, drawing coordinates, callback lifetimes and the optional Markdown integration.

### Fixed

- Alerts measure their actions against the full row so longer labels and additional buttons stay visible.
- Dialogs in a `Disabled` group wait until enabled before opening or reopening, so they no longer take focus back from a confirmation. Disabled dialogs ignore Escape and backdrop clicks.

## [v0.3.0](https://github.com/devmuaz/ImGida/releases/tag/v0.3.0) — 2027-01-01

### Added

- `Steps` shows progress through a sequence and switches to compact labels in tight spaces.
- `Container`, `Card`, `Panel` and `ScrollArea` support centering with a minimum outer margin and bounded scrolling.
- `Item` and `ItemButton` can wrap long titles with `ItemOptions::wrapTitle`.
- `AlertDialog` supports inline feedback above its actions. Links in the description stay interactive across line breaks.
- `ItemList` shares row styling and inserts dividers between consecutive items regardless of selection. Divider colors are independent of row outlines.
- `PickerButton` for custom selection dialogs, Unicode input filters and disabled groups.
- Dialogs can show a body scrollbar, reset scroll and control Escape dismissal independently of the backdrop.
- `MainMenubar` with a brand image, menu actions and panel toggles. `Workspace` fills the remaining viewport and `WorkspaceShortcut` routes commands outside editors and popups.
- Splitters with a right or bottom anchor and single-pane views that preserve control identity.
- Neutral list rows with independent actions, status badges, and dropdown triggers with leading and trailing icons.
- Tab counts, tree disclosures with counts, wrapping switch fields and optional gradient fills for sparklines.
- Movable dialogs with optional backdrop dismissal, total height, body padding and a header divider.
- `SelectField`, `SelectTriggerWidth` and `FormRowOptions::measureControl` for responsive forms.
- Independent padding, background, corners and scroll resets on splitter panes. `ScrollArea` supports scroll resets and `ScrollToItem` reveals a submitted row.
- Responsive menubar actions and overflow, plus `MenubarWidth`, `MenubarHeight` and `ButtonWidth`.
- Menu item status slots, activation callbacks and optional dismissal when choosing a checkbox or radio item, including the current choice.
- Selectable item rows with responsive trailing content, `BadgeWidth` and `TextWidth` measurements, and wrapping checkbox and switch labels.
- `Property` rows with automatic stacking and `Sparkline` charts with optional bounds and sample tooltips.
- `TextOutput` for selectable, read-only text with wrapping, scroll requests and UTF-8 range selection. Single-line fields support Enter submission and search fields support validation.
- Native window captions for docking, `AvailableWidth` and `AvailableHeight`, remaining-height empty states and collapsible sections with optional internal state.
- Asynchronous confirmation dialogs with busy feedback and host-controlled dismissal. Icon-only buttons can retain their own glyph while disabled.

### Fixed

- A search field can take keyboard focus from selectable output in a later pane.
- `Color::FromRGB` works with the Windows SDK's `RGB` macro, regardless of include order. Existing `Color::RGB` calls remain valid without the macro.
- Right-aligned dialog footer buttons can grow when their labels change, including after reopening.
- `Empty` content stays vertically centered without shifting between frames when `minHeight` is set, including when a parent scrollbar changes text wrapping.

## [v0.2.0](https://github.com/devmuaz/ImGida/releases/tag/v0.2.0) — 2026-12-31

### Added

- Application windows, callback-based layouts, containers, typography, sidebar navigation and resizable split panes.
- Search and number inputs, responsive form rows, collapsible sections, accordions, skeletons and toasts.
- Six light and dark theme presets, component defaults, scoped styles, state overrides, custom rendering, drawing helpers and headless interactions.
- Float and color animations, reduced motion and an interactive Theme Playground with C++ export.
- 30 illustrated gallery examples, a migration guide and interaction tests for customization, layout and application controls.

### Changed

- Select supports independent content sizing, custom triggers, rows and footers. Tabs can fill the available width. Switch fields can include the description in their hit area.
- Theme colors now use `ImGida::Color` and options carry new style and callback fields. Rebuild all consumers against the updated headers and library. See the [migration guide](docs/MIGRATION.md).

## [v0.1.0](https://github.com/devmuaz/ImGida/releases/tag/v0.1.0) — 2026-12-29

### Added

- 39 C++20 components for Dear ImGui 1.92.7 and newer, including form controls, data tables, menus and dialogs.
- Light and dark themes, keyboard navigation, built-in control icons and custom icon callbacks.
- An interactive native gallery and 266 illustrated examples with copyable C++ source.
- An `ImGida::ImGida` CMake target for source builds and installed packages, with compile-time version constants in `<ImGida/Version.hpp>`.
- Headless interaction tests, development presets and versioned source archives.

### Fixed

- CMake detects MSVC before applying UTF-8 compiler options on Windows.
- Checkbox and focus tests account for subpixel rounding in antialiased borders on x86.
