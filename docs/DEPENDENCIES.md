# ImGida dependencies

The application owns one Dear ImGui build. Every target that uses Dear ImGui must use the same revision, configuration, compile definitions and backend setup. This keeps the host and its controls on the same context and avoids linking duplicate implementations.

| Target           | Requirements                                                                                  |
| ---------------- | --------------------------------------------------------------------------------------------- |
| `ImGida::ImGida` | C++20 and a host Dear ImGui 1.92.7 or newer. Built-in indicators ship in the library.         |
| `Lucide::Core`   | Optional C++20 icon geometry for applications that supply a renderer.                         |
| `Lucide::ImGui`  | Optional adapter for application icons. Links Lucide geometry and the host Dear ImGui target. |
| `ImGidaGallery`  | ImGida, the Lucide adapter, GLFW 3.4, OpenGL, and the GLFW and OpenGL3 Dear ImGui backends.   |

## Host applications

For ImGida alone, follow [Link from a host application](DEVELOPMENT.md#link-from-a-host-application). With the gallery disabled (the default), ImGida never downloads dependencies. The interaction tests also work with just the host Dear ImGui target.

The host chooses how to obtain each source tree. An application that uses Git submodules can keep them at the application level. Pin each checkout to a reviewed revision. A package manager or a local checkout works too. ImGida has no required submodules.

## Optional Markdown

Applications that already link [imgui_rich_md](https://github.com/pthom/imgui_rich_md) can include the [RichMarkdown adapter](../include/ImGida/integrations/RichMarkdown.hpp) directly. It is distributed separately from the umbrella header, so the core library and gallery have no Markdown dependency.

```cpp
#include <ImGida/integrations/RichMarkdown.hpp>

void ReleaseNotes(const std::string& notes) {
    ImGida::Markdown(notes);
}
```

Create a RichMd context with the application's fonts and callbacks before rendering and destroy it at shutdown. The adapter uses `RenderRaw` to leave file transclusion disabled, applies the active theme and restores the previous RichMd style after rendering. The host controls which links and images can open. Without a current context, the text appears as a wrapping paragraph.

To run the optional adapter test, define the `RichMd::RichMd` CMake target before adding ImGida with `IMGIDA_BUILD_TESTS=ON`. Run `ctest -R ImGida.RichMarkdown` from the build directory.

## Application icons

Applications can provide their own [icon callbacks](GUIDE.md#use-icons). To use icons from [Lucide C++](https://github.com/devmuaz/lucide-cpp), link the adapter directly. In this example, the host already defines `my_app` and `my_imgui`.

```cmake
set(IMGIDA_IMGUI_TARGET my_imgui)
set(LUCIDE_IMGUI_TARGET my_imgui)
set(LUCIDE_BUILD_IMGUI ON)

add_subdirectory(extern/lucide-cpp EXCLUDE_FROM_ALL)
add_subdirectory(extern/imgida EXCLUDE_FROM_ALL)
target_link_libraries(my_app PRIVATE ImGida::ImGida Lucide::ImGui)
```

Both target settings default to `imgui::imgui`. For installed packages, keep the host target settings and replace the two subdirectories with these calls. Build both archives against the host's Dear ImGui configuration. The Lucide installation must include its ImGui component.

```cmake
find_package(Lucide 0.1 CONFIG REQUIRED COMPONENTS ImGui)
find_package(ImGida CONFIG REQUIRED)
```

### Migrating from bundled icons

Replace each bundled icon with the corresponding Lucide C++ header and callback. For example, include `<Lucide/ImGui/Download.hpp>` and use `Lucide::ImGui::Download`. Link `Lucide::ImGui` on the target using the icon. The [button example](../gallery/examples/button/ButtonWithIcon.cpp) shows two icons. Custom callbacks work with `ImGida::Icon` and `ImGida::DrawIcon`.

## Gallery dependencies

Only `IMGIDA_BUILD_GALLERY=ON` enables [gallery dependency discovery](../cmake/GalleryDependencies.cmake). The [standard build](../README.md#build-the-gallery) can fetch all required source dependencies.

The gallery resolves the adapter in this order.

1. Reuse a host-provided `Lucide::ImGui` target.
2. Use `IMGIDA_LUCIDE_SOURCE_DIR`, or the `FETCHCONTENT_SOURCE_DIR_IMGIDA_LUCIDE` override.
3. Look for an installed Lucide 0.1 package with its ImGui component. Set `CMAKE_PREFIX_PATH` to the installation prefix if needed.
4. Download the source archive from [Lucide C++ v0.1.0](https://github.com/devmuaz/lucide-cpp/releases/tag/v0.1.0) and verify its SHA-256 before extraction.

For local development, add `-DIMGIDA_LUCIDE_SOURCE_DIR=../lucide-cpp` when configuring. CMake remembers the path per build directory. Clear it with `-UIMGIDA_LUCIDE_SOURCE_DIR` to resume automatic discovery.

To use a different archive, set `IMGIDA_LUCIDE_URL` and `IMGIDA_LUCIDE_SHA256` together. To update the default, verify the release asset against its `.sha256` file, then change `lucide_tag` and the matching digest together in [GalleryDependencies.cmake](../cmake/GalleryDependencies.cmake).

If the installed Lucide v0.1.0 package only provides Core, the gallery falls back to the release archive. A host that already defines `Lucide::Core` must also enable the adapter in that same build. The gallery excludes the local Lucide project from the ImGida install rules.

The standalone gallery pins Dear ImGui 1.92.7 and uses an existing `glfw` target or an installed GLFW 3.4 package when available. Its fallback GLFW 3.4 and Dear ImGui downloads have pinned SHA-256 hashes. A host supplying Dear ImGui must provide either `IMGIDA_IMGUI_BACKENDS_TARGET` with both backend implementations and their include paths, or `FETCHCONTENT_SOURCE_DIR_IMGIDA_IMGUI` with matching sources for the gallery to compile. Define just one copy of each backend.

### Offline build

With all three source trees available, configure a fresh build from the ImGida root. Omit the GLFW override if GLFW 3.4 is installed.

```sh
cmake --preset dev \
  -DIMGIDA_LUCIDE_SOURCE_DIR=../lucide-cpp \
  -DFETCHCONTENT_SOURCE_DIR_IMGIDA_IMGUI="$PWD/../imgui" \
  -DFETCHCONTENT_SOURCE_DIR_IMGIDA_GLFW="$PWD/../glfw" \
  -DFETCHCONTENT_FULLY_DISCONNECTED=ON
cmake --build --preset dev
ctest --preset dev
```

## Updating built-in icons

ImGida maintains 15 control icons directly in [Icons.cpp](../src/detail/Icons.cpp). [Icons.hpp](../src/detail/Icons.hpp) declares the private callbacks and identifies shared shapes. For example, Close, Clear and Remove use the same cross. Updating the gallery's `lucide-cpp` dependency leaves these icons unchanged.

To change a shape, edit its callback in `Icons.cpp`. Each callback receives the draw list, center, scaled diameter and tint. You can use Dear ImGui drawing primitives directly or keep the existing mesh. The mesh uses a 24 × 24 view box with 256 units per coordinate and normal. Each group of three indices defines a triangle. Each contour ends at the exclusive vertex index listed in `contours`. Compile-time checks validate the indices and contour boundaries.

To change only one use of a shared shape, give that role a separate callback in the private header and implementation. Run the [interaction checks](DEVELOPMENT.md#run-the-interaction-checks) and check the affected controls in both gallery themes.

The original artwork comes from Lucide 0.468.0. ImGida ships the [Lucide](../licenses/Lucide-ISC.txt) and [Feather](../licenses/Feather-MIT.txt) notices with its library.
