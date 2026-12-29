# Changelog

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
