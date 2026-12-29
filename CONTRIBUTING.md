# Contributing to ImGida

For a bug report, include a small example, the ImGida and Dear ImGui versions, your platform and compiler, and the behavior you expected. For a rendering issue, include the theme, display scale and a screenshot.

For a new component or a change to a public signature, describe the use case and show the call site you have in mind. Check the [component catalog](docs/COMPONENTS.md) and [design principles](docs/ARCHITECTURE.md#six-design-principles) for existing ways to solve the problem.

## Build and test

Start with the [gallery prerequisites](docs/DEVELOPMENT.md#build-the-native-gallery), Ninja and clang-format 23. Run these commands from the repository root.

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
cmake --build --preset dev --target imgida-format-check
```

The interaction tests run without a display. To check appearance and keyboard navigation, launch `./build/dev/gallery/ImGidaGallery` and try both themes. The [development guide](docs/DEVELOPMENT.md) covers offline builds, sanitizers and individual test suites.

## Make a change

- Keep state in the host application. Document ownership, defaults and return values in the public header. Use Dear ImGui’s public API.
- Pair fixes with a [regression test](docs/DEVELOPMENT.md#add-an-interaction-case). For a new component, follow the [source layout](docs/DEVELOPMENT.md#source-layout) and [review checklist](docs/ARCHITECTURE.md#component-review-checklist).
- Edit gallery examples in `gallery/examples/` and their descriptions in `gallery/pages/`. For visible changes, [regenerate the previews](docs/DEVELOPMENT.md#refresh-the-usage-previews) and include the affected PNGs and generated guide. Update the README index and component catalog when adding a component.
- Add a short entry under **Unreleased** in the [changelog](CHANGELOG.md) for user-facing changes. Include a migration example if existing calls need to change.

## Open a pull request

Explain what changed, how you tested it and any compatibility implications. Include a screenshot for visual changes. Keep unrelated cleanup separate. CI builds the library and gallery, runs the interaction tests and checks an installed package on Linux, macOS and Windows.

Maintainers can follow the [release checklist](docs/DEVELOPMENT.md#prepare-a-release) to version and publish a source release.
