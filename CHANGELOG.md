# Changelog

## [Unreleased]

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
