# ImGida

[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus&logoColor=white)](docs/DEVELOPMENT.md#link-from-a-host-application)
[![Dear ImGui 1.92.7 or newer](https://img.shields.io/badge/Dear%20ImGui-1.92.7%2B-6366f1)](docs/DEPENDENCIES.md#host-applications)
[![GitHub release downloads](https://img.shields.io/github/downloads/devmuaz/ImGida/total?label=downloads&color=15803d)](https://github.com/devmuaz/ImGida/releases)
[![GitHub stars](https://img.shields.io/github/stars/devmuaz/ImGida?style=flat&color=d97706)](https://github.com/devmuaz/ImGida/stargazers)
[![Open issues](https://img.shields.io/github/issues-raw/devmuaz/ImGida?label=open%20issues&color=2563eb)](https://github.com/devmuaz/ImGida/issues)

ImGida is an independent C++20 UI kit for Dear ImGui with callback-based layouts, customizable controls, six theme presets in light and dark, and an interactive gallery.

The design of ImGida's components was heavily inspired by [shadcn/ui](https://ui.shadcn.com/).

## Gallery preview

|                                                  Dark mode                                                   |                                                   Light mode                                                    |
| :----------------------------------------------------------------------------------------------------------: | :-------------------------------------------------------------------------------------------------------------: |
| [![ImGida Gallery showing the Button Group menu in dark mode](docs/gallery/dark.png)](docs/gallery/dark.png) | [![ImGida Gallery showing the Button Group menu in light mode](docs/gallery/light.png)](docs/gallery/light.png) |

## From clay tablets to immediate mode

ImGida takes its name from the Sumerian word [_imgida_ (𒅎𒁍𒁕)](https://oracc.museum.upenn.edu/epsd2/cbd/sux/o0030964.html), meaning “long tablet.” In [Old Babylonian schools](https://oracc.museum.upenn.edu/obmc/SchoolTablets/index.html), students copied short passages onto clay tablets in a single column.

The name honors Iraq’s scribal tradition. In **ImGida**, the first two letters also stand for _immediate mode_. Pronounce the **g** as in _Git_.

## Documentation

**[Browse all 301 examples](docs/USAGE.md)** or choose a component below. Expand **Show C++** under any preview to copy the code without cloning or building the gallery.

| Category          | Components                                                                                                                                                                                                                                                                                                                                                                         |
| ----------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Customization** | [Styles, rendering and motion](docs/USAGE.md#use-customization)                                                                                                                                                                                                                                                                                                                    |
| **Foundations**   | [Rows, stacks, grids and containers](docs/USAGE.md#use-layout) · [Typography](docs/USAGE.md#use-typography) · [Window](docs/USAGE.md#use-window) · [Splitter](docs/USAGE.md#use-splitter)                                                                                                                                                                                          |
| **Controls**      | [Button](docs/USAGE.md#use-button) · [Button Group](docs/USAGE.md#use-button-group) · [Toggle](docs/USAGE.md#use-toggle) · [Toggle Group](docs/USAGE.md#use-toggle-group) · [Checkbox](docs/USAGE.md#use-checkbox) · [Switch](docs/USAGE.md#use-switch) · [Radio Group](docs/USAGE.md#use-radio-group)                                                                             |
| **Forms**         | [Search, passwords, numbers and form rows](docs/USAGE.md#use-forms) · [Label](docs/USAGE.md#use-label) · [Field](docs/USAGE.md#use-field) · [Input](docs/USAGE.md#use-input) · [Textarea](docs/USAGE.md#use-textarea) · [Input Group](docs/USAGE.md#use-input-group) · [Input OTP](docs/USAGE.md#use-input-otp) · [Select](docs/USAGE.md#use-select) · [Combobox](docs/USAGE.md#use-combobox) |
| **Feedback**      | [Alert](docs/USAGE.md#use-alert) · [Badge](docs/USAGE.md#use-badge) · [Skeletons and toasts](docs/USAGE.md#use-feedback) · [Marker](docs/USAGE.md#use-marker) · [Progress](docs/USAGE.md#use-progress) · [Spinner](docs/USAGE.md#use-spinner)                                                                                                                                      |
| **Content**       | [Attachment](docs/USAGE.md#use-attachment) · [Avatar](docs/USAGE.md#use-avatar) · [Collapsibles and accordions](docs/USAGE.md#use-disclosure) · [Empty](docs/USAGE.md#use-empty) · [Item](docs/USAGE.md#use-item) · [Kbd](docs/USAGE.md#use-kbd) · [Separator](docs/USAGE.md#use-separator) · [Table and tree rows](docs/USAGE.md#use-table) · [Data Table](docs/USAGE.md#use-data-table)        |
| **Navigation**    | [Sidebar](docs/USAGE.md#use-navigation) · [Breadcrumb](docs/USAGE.md#use-breadcrumb) · [Command](docs/USAGE.md#use-command) · [Menubar](docs/USAGE.md#use-menubar) · [Tabs](docs/USAGE.md#use-tabs)                                                                                                                                                                                |
| **Overlays**      | [Alert Dialog](docs/USAGE.md#use-alert-dialog) · [Context Menu](docs/USAGE.md#use-context-menu) · [Dialog](docs/USAGE.md#use-dialog) · [Dropdown Menu](docs/USAGE.md#use-dropdown-menu) · [Hover Card](docs/USAGE.md#use-hover-card) · [Popover](docs/USAGE.md#use-popover) · [Tooltip](docs/USAGE.md#use-tooltip)                                                                 |

- [Theme Playground](docs/PLAYGROUND.md) — Edit a live form and copy its theme as C++.
- [Customization](docs/CUSTOMIZATION.md) — Set defaults, style individual states, replace renderers or build your own controls.
- [Windows, layout and typography](docs/LAYOUT.md) — Compose a screen with callbacks and responsive layouts.
- [Settings workspace](docs/PATTERNS.md) — Put navigation, forms, resizable panes and feedback together.
- [Migrating from v0.1.0](docs/MIGRATION.md) — Rebuild against this revision and adopt the new APIs incrementally.
- [Integration guide](docs/GUIDE.md) — Manage state, apply themes, add icons and compose forms.
- [Component catalog](docs/COMPONENTS.md) — Check supported options, interaction behavior and current limitations.
- [Dependencies](docs/DEPENDENCIES.md) — Configure Dear ImGui, optional Lucide icons and offline builds.
- [Architecture](docs/ARCHITECTURE.md) — Learn how ImGida draws controls and works with Dear ImGui.

## Install with CMake

ImGida requires CMake 3.24 or newer, C++20 and Dear ImGui 1.92.7 or newer. Once your project defines `my_app` and the `imgui::imgui` target, use FetchContent to build ImGida alongside your application.

```cmake
include(FetchContent)
FetchContent_Declare(ImGida
    GIT_REPOSITORY https://github.com/devmuaz/ImGida.git
    GIT_TAG v0.1.0  # Example pin. Choose the release you want.
)
FetchContent_MakeAvailable(ImGida)
target_link_libraries(my_app PRIVATE ImGida::ImGida)
```

The new layout and customization APIs are unreleased. The example pin above installs v0.1.0. Choose a tag from [Releases](https://github.com/devmuaz/ImGida/releases). To try a local checkout before publishing, configure your app with `-DFETCHCONTENT_SOURCE_DIR_IMGIDA=/absolute/path/to/ImGida`. To use a different Dear ImGui target, set `IMGIDA_IMGUI_TARGET` before `FetchContent_MakeAvailable`.

The gallery stays off by default. See [other installation options](docs/DEVELOPMENT.md#link-from-a-host-application) for vendored sources and installed packages. Check the [changelog](CHANGELOG.md) before updating the tag.

## Build

The repository presets configure the gallery too. Install CMake 3.24 or newer, Ninja, a C++20 compiler and OpenGL development libraries. Run the commands below from the repository root.

CMake fetches pinned versions of Dear ImGui and [Lucide C++](https://github.com/devmuaz/lucide-cpp). It uses an installed GLFW 3.4 or newer when available and fetches GLFW otherwise. For local checkouts, see [offline builds](docs/DEPENDENCIES.md#offline-build).

### Build the library

```sh
cmake --preset release
cmake --build --preset release --target ImGida
```

### Build the gallery

The gallery target builds the library too. Launch it to try the components, switch themes and inspect the code behind each example. Append `--playground` to open the theme editor directly.

```sh
cmake --preset release
cmake --build --preset release --target ImGidaGallery
./build/release/gallery/ImGidaGallery
```

## Development and testing

The [contributing guide](CONTRIBUTING.md) covers bug reports, new components and pull requests. Run the interaction tests without opening a gallery window.

```sh
cmake --preset dev
cmake --build --preset dev --target ImGidaInteractionTests
ctest --preset dev
```

[Development guide](docs/DEVELOPMENT.md) · [Quality checks](docs/DEVELOPMENT.md#warnings-and-quality-checks) · [Sanitizers](docs/DEVELOPMENT.md#sanitizers) · [Refresh the previews](docs/DEVELOPMENT.md#refresh-the-usage-previews)

## License

ImGida is available under the [MIT License](LICENSE). The built-in icons include work from [Lucide](licenses/Lucide-ISC.txt) and [Feather](licenses/Feather-MIT.txt). The gallery also includes [Geist fonts](gallery/fonts/OFL-Geist.txt) and [sample images](gallery/assets/README.md).
