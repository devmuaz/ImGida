# Building and developing ImGida

Run the commands below from the repository root. For the quickest way to launch the gallery, see the [README](../README.md#build-the-gallery).

## Link from a host application

The host supplies the Dear ImGui target, active context, frame loop, fonts and backends. Submit the UI inside [ImGida windows](LAYOUT.md#compose-a-window) or existing Dear ImGui windows. ImGida uses Dear ImGui's public API and requires version 1.92.7 or newer. Use the same Dear ImGui build and configuration throughout the application.

The [FetchContent example](../README.md#install-with-cmake) builds a pinned version. For a fully reproducible checkout, use the full commit hash of the reviewed release as `GIT_TAG`. To use vendored sources with an existing target named `my_imgui`, add the source directory directly.

```cmake
set(IMGIDA_IMGUI_TARGET my_imgui) # Defaults to imgui::imgui
add_subdirectory(path/to/imgida)
target_link_libraries(my_app PRIVATE ImGida::ImGida)
```

The gallery is off by default. Only Dear ImGui is required for ImGida itself. See [Dependencies](DEPENDENCIES.md) to add the optional Lucide adapter or share dependencies with the gallery.

To use an installed archive, install a configured build with `cmake --install build --prefix <prefix>`. In the consuming project, define the Dear ImGui target before calling `find_package(ImGida CONFIG REQUIRED)` and link the same `ImGida::ImGida` target. Set `IMGIDA_IMGUI_TARGET` before `find_package` when using a different target name. Build and consume the archive with compatible compiler settings and the same Dear ImGui revision and configuration.

### Check the version

CMake generates `<ImGida/Version.hpp>` and installs it with the public headers. The umbrella header includes it too.

```cpp
#include <ImGida/Version.hpp>

constexpr int major = ImGida::VersionMajor;
constexpr int minor = ImGida::VersionMinor;
constexpr int patch = ImGida::VersionPatch;
constexpr auto version = ImGida::Version; // std::string_view
```

The [version resolver](../cmake/Version.cmake) uses the first available source.

1. An explicit `IMGIDA_VERSION_OVERRIDE`. The release workflow passes the pushed tag to every build.
2. The nearest reachable version tag in ImGida’s own Git checkout. A vendored copy ignores the host application’s tags.
3. The tag saved in the source archive. Use the `ImGida-vX.Y.Z.tar.gz` release asset for a copy with the exact tag embedded, even when a package manager unpacks it into a different directory.
4. The initial development version `0.1.0` for an untagged copy with no version metadata.

Reconfigure after switching tags. For `v0.2.0-beta.1`, both `ImGida::Version` and the installed package’s `ImGida_VERSION_FULL` report `0.2.0-beta.1`. CMake uses `0.2.0` for numeric version checks, so check the full string if you need to distinguish prereleases. The installed package uses `SameMinorVersion`. For example, `find_package(ImGida 0.1.0 CONFIG REQUIRED)` accepts `0.1.1` but requires an explicit update to use `0.2.0`.

## Build the native gallery

Use CMake 3.24 or newer, a C++20 compiler, and an OpenGL development environment. The gallery uses GLFW 3.4 or newer. On Linux, a source build of GLFW also needs the development packages for its enabled window-system backends. The gallery pins [Dear ImGui 1.92.7](https://github.com/ocornut/imgui/releases/tag/v1.92.7) and can fetch [GLFW 3.4](https://www.glfw.org/docs/3.4/compile.html) when CMake cannot find GLFW locally. For gallery icons, CMake uses an available Lucide ImGui adapter or downloads a pinned [Lucide C++](https://github.com/devmuaz/lucide-cpp) archive.

```sh
cmake -S . -B build -DIMGIDA_BUILD_GALLERY=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target ImGidaGallery
./build/gallery/ImGidaGallery
```

With a multi-configuration generator, run the executable under `build/gallery/Release/`. Use the moon or sun button in the navigation area to switch themes. Choose a component from the searchable sidebar or the picker in a narrow window.

See [Gallery dependencies](DEPENDENCIES.md#gallery-dependencies) for local source overrides, shared Dear ImGui backends and offline builds.

The gallery embeds its example sources so you can browse and copy them offline. The [component catalog](COMPONENTS.md#gallery-examples) describes the examples and interactions.

The attachment demo also bundles three small offline photo previews. [Photo credits](../gallery/assets/README.md)

The gallery embeds [Geist Sans](../gallery/fonts) 1.10.0 in Light, Regular, Medium and Bold. The [font license](../gallery/fonts/OFL-Geist.txt) ships with the gallery.

## Development tools

With Ninja installed, run these commands from the repository root to build the library, gallery and interaction tests in Debug mode.

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

The first command generates `build/dev/compile_commands.json`. The project’s `.clangd` reads it for include paths, compiler flags and C++20 support. Run the same commands with `release` in place of `dev` for an optimized build in `build/release`. Keep machine-specific settings in the ignored `CMakeUserPresets.json`.

### Refresh the usage previews

Readers can browse [all examples](USAGE.md) directly. To regenerate the screenshots and code after updating the gallery, install the libpng development files and Python 3.8 or newer. Run the following commands in a desktop session with OpenGL support.

```sh
cmake --preset dev -DIMGIDA_BUILD_PREVIEWS=ON
cmake --build --preset dev --target imgida-usage
```

The exporter renders each gallery example in a hidden GLFW window. It saves 2× PNGs in `docs/previews/` and rebuilds `docs/USAGE.md` with the same C++ shown in the gallery’s Code tab. Each preview displays at 760 px wide, with height increasing in 160 px steps to fit the content.

Edit the examples and descriptions in `gallery/examples/` and `gallery/pages/`. For a new interaction, adjust the clicks or hover targets in [Previews.cpp](../gallery/Previews.cpp). Add new components to the index in [usage.py](../tools/usage.py). Check the rendered guide and include the updated PNGs with the Markdown.

### Warnings and quality checks

The `dev` and `sanitize` presets enable `IMGIDA_ENABLE_WARNINGS` and `IMGIDA_ENABLE_TOOLS`. Both options default to `OFF` for other builds. The library, gallery and test sources get `-Wall -Wextra -Wpedantic` on GCC and Clang or `/W4` on MSVC. These flags stay private to ImGida. Compiler warnings remain advisory.

Run the read-only checks explicitly after configuring `dev`. Each command fails if it finds violations. The tidy target uses the compilation database to check the enabled ImGida targets in parallel.

```sh
cmake --build --preset dev --target imgida-format-check
cmake --build --preset dev --target imgida-tidy -j 8
```

To **rewrite all handwritten C++ files in place**, run `cmake --build --preset dev --target imgida-format`. This includes the gallery examples displayed in the Code tab. Build outputs and external dependencies are excluded.

For a single component, run the tools directly.

```sh
clang-format --dry-run --Werror src/Tabs.cpp
clang-tidy -p build/dev src/Tabs.cpp
```

Configure with a recent LLVM toolchain on your path. CMake skips targets for missing tools. To select specific executables, set `IMGIDA_CLANG_FORMAT` and `IMGIDA_CLANG_TIDY` to their full paths. The tidy target requires a Ninja or Makefile generator.

### Sanitizers

Use the `sanitize` preset to check for memory errors and undefined behavior. It requires GCC or Clang (including Apple Clang) with both AddressSanitizer and UndefinedBehaviorSanitizer runtimes.

```sh
cmake --preset sanitize
cmake --build --preset sanitize
ctest --preset sanitize
```

This creates a separate Debug build in `build/sanitize`. The library, interaction tests, gallery and bundled Dear ImGui are instrumented. A sanitizer finding stops the affected process and fails the test. For manual checks, run `./build/sanitize/gallery/ImGidaGallery` from a terminal to see diagnostics.

`IMGIDA_ENABLE_SANITIZERS` defaults to `OFF`. When explicitly enabled, executables linking ImGida in the build tree also link the sanitizer runtimes. Use the `release` preset for installation and distribution.

## Run the interaction checks

The interaction tests run without a platform window or renderer. CTest runs each source file as a separate suite using the same executable. For example, [Dialog.cpp](../tests/components/Dialog.cpp) becomes `ImGida.Dialog` and covers layout, close controls and dialog options.

Build the test executable and run all suites with the development preset.

```sh
cmake --preset dev
cmake --build --preset dev --target ImGidaInteractionTests
ctest --preset dev
```

Use a name filter to run one suite or a label to run a whole directory. Anchoring the name keeps `ButtonGroup` out of a `Button` run.

```sh
ctest --preset dev -N
ctest --preset dev -R '^ImGida[.]Button$'
ctest --preset dev -L components
ctest --preset dev -L integration
ctest --preset dev --rerun-failed
```

For debugging, run `./build/dev/ImGidaInteractionTests --suite Dialog` directly. Use `--list` to see the available names or omit arguments to run all cases in one process. With a custom build directory, use `-DIMGIDA_BUILD_TESTS=ON` when configuring and `ctest --test-dir <build-dir> --output-on-failure` after building.

CTest shows the case log on failure. The last `[ RUN ]` line identifies the suite, function and arguments, such as the theme and scale. [Check.hpp](../tests/support/Check.hpp) reports the failing check's source file, line and message, including in Release builds. Use `ctest --preset dev -V` to see logs for passing cases too.

### Add an interaction case

1. Keep single-component cases in [tests/components](../tests/components). Put checks that span components in [tests/integration](../tests/integration), such as the [shimmer comparison](../tests/integration/Shimmer.cpp) between Marker and Attachment.
2. For a new suite, add its source to `interaction_suites` in [tests/CMakeLists.txt](../tests/CMakeLists.txt). Choose a filename unique across both directories. CMake derives the suite name from the filename and the label from its directory.
3. Declare the function in [Interactions.hpp](../tests/Interactions.hpp) and register it in [Main.cpp](../tests/Main.cpp). Use the filename without `.cpp` as the first argument, as in `RUN(Dialog, DialogOptionsInteractions, themes)`. The shared `themes` list pairs each theme with a scale. Use `scales` for functions that take only a scale.

Each test creates a [Host](../tests/support/Host.hpp) to simulate frames, clicks and key presses. After each frame's test callback, the host checks the ImGui ID scope, font, item width, opacity, spacing, frame padding and style colors. [Helpers.hpp](../tests/support/Helpers.hpp) provides shared option data, a test icon and a focus border check.

### Measure interaction coverage

Use a separate Debug build with Clang's source-based coverage enabled. These commands use the Apple toolchain on macOS. On Linux, use `clang++` and matching versions of `llvm-profdata` and `llvm-cov` without `xcrun`.

```sh
cmake --preset dev -B build/coverage \
  -DCMAKE_CXX_COMPILER="$(xcrun --find clang++)" \
  -DCMAKE_CXX_FLAGS="-fprofile-instr-generate -fcoverage-mapping"
cmake --build build/coverage --target ImGidaInteractionTests
runner=build/coverage/ImGidaInteractionTests
LLVM_PROFILE_FILE=build/coverage/tests.profraw "$runner"
xcrun llvm-profdata merge -sparse build/coverage/tests.profraw -o build/coverage/tests.profdata
xcrun llvm-cov report "$runner" -instr-profile=build/coverage/tests.profdata src
```

The direct run collects all suites in one profile. The report covers `src/`, including shared helpers. To inspect a particular control, replace `report` with `show` and `src` with a path such as `src/DataTable.cpp`. For each uncovered path, identify an observable result to check, such as which record a menu action receives after sorting. A line can run without a test verifying its behavior.

## Source layout

Use the [six design principles](ARCHITECTURE.md#six-design-principles) when adding or changing a component. The [review checklist](ARCHITECTURE.md#component-review-checklist) covers behavior, composition, interoperability and API stability.

Each component pairs a public header in [include/ImGida](../include/ImGida) with a matching implementation in [src](../src). For example, [Tooltip.hpp](../include/ImGida/Tooltip.hpp) declares the API and [Tooltip.cpp](../src/Tooltip.cpp) implements it. Keep helpers used by only one component in its implementation file.

[src/detail](../src/detail) holds private code shared across components, including table layout, text editing, menu surfaces and modal behavior. `Composition.hpp` defines shared types and `ImGida.hpp` collects the public headers. ImGida maintains its [built-in icons](DEPENDENCIES.md#updating-built-in-icons) in [Icons.cpp](../src/detail/Icons.cpp).

When adding a component, register its name once in `ImGida_components` in [CMakeLists.txt](../CMakeLists.txt) and include its header in [ImGida.hpp](../include/ImGida/ImGida.hpp). CMake builds the matching source and installs the header.

## Prepare a release

Use [semantic versioning](https://semver.org/). While ImGida is in initial development, reserve patch releases for compatible fixes and increment the minor version for new components or breaking changes. Describe breaking changes and migration steps in the changelog. Starting at 1.0, incompatible changes require a major release.

The Git tag sets the release version. The README shows an example pin for consumers. It can stay unchanged across releases.

1. Follow the [contributing guide](../CONTRIBUTING.md) to build, test and check formatting. For release-specific notes, add a heading such as `## [v0.2.0]` to the [changelog](../CHANGELOG.md). The workflow uses the matching section, then **Unreleased** if available, then a link to the tagged changelog.
2. Build and test the release locally using the commands below. The separate build directory keeps the version override out of your normal builds.
3. When ready to publish, push a new tag such as `v0.2.0` or `v0.2.0-beta.1` on the reviewed commit. The [release workflow](../.github/workflows/release.yml) passes it to [CI](../.github/workflows/ci.yml) on Linux, macOS and Windows.
4. After the checks pass, the workflow verifies that the tag still points to the tested commit and publishes the GitHub release with a versioned source archive. Tags with a suffix create prereleases. Leave published tags in place and use a new tag for corrections.

```sh
cmake --preset release -B build/preview -DIMGIDA_VERSION_OVERRIDE=v0.2.0-beta.1
cmake --build build/preview
ctest --test-dir build/preview --output-on-failure
```

To clear a cached override in an existing build, reconfigure it with `-UIMGIDA_VERSION_OVERRIDE`.
