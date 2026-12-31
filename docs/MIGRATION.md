# Migrating from v0.1.0

The customization and layout APIs are in the working tree. The published v0.1.0 archive predates them. Use the [local source override](DEVELOPMENT.md#link-from-a-host-application) to try this revision.

## Rebuild the application

Keep the C++20 target `ImGida::ImGida` and the same host Dear ImGui 1.92.7+ target. Rebuild the library and every consumer together. Public structures changed size and are binary-incompatible with v0.1.0. Mixing a new header with a stale static library can crash at runtime.

Existing simple calls like `Button("save", "Save")`, `Input("name", name)` and `ThemeScope scope(theme)` still work. No changes are required to the host's backend, frame loop or texture ownership.

| Existing code                                    | Update                                                                                                                                        |
| ------------------------------------------------ | --------------------------------------------------------------------------------------------------------------------------------------------- |
| Direct `ImVec4` theme colors                     | Theme fields now use `Color`. Passing existing `ImVec4` values works. For mixed conditional expressions, convert both branches to `Color`.    |
| `constexpr` options containing a new callback    | Use `const` for options that now contain `std::function`. Arrays of plain `Option` remain suitable for `constexpr`.                           |
| Aggregate options initialized by position        | Prefer named initializers in declaration order. Use the public headers to check newly added fields.                                           |
| Manual `SameLine`, groups and column positioning | Move a section at a time to `Row`, `Stack`, `Grid`, `Wrap` or `Flex`. ImGida components advance these layouts automatically.                  |
| A custom-painted widget                          | Keep the native interop path or move input to `Behavior` and paint through `Draw`. Keep existing IDs stable and preserve keyboard focus cues. |

## Adopt the new APIs incrementally

1. Copy a theme or use the [Theme Playground](PLAYGROUND.md) to export one. Set the display scale once per scope.
2. Replace individual color and size overrides with [component defaults and sparse styles](CUSTOMIZATION.md).
3. Build a small [window and layout](LAYOUT.md). Use application-owned state and synchronous callbacks. A collapsed or clipped container may skip its callback.
4. Compose a [settings workspace](PATTERNS.md) with an adjustable sidebar, forms and feedback. Check narrow windows, keyboard navigation, disabled controls and reduced motion.
5. Compare against the [illustrated examples](USAGE.md). Keep application-specific actions, persistence and platform services in the host.
