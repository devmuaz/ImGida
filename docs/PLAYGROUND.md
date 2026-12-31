# Theme Playground

Open **Customization → Theme Playground** in the [native gallery](DEVELOPMENT.md#build-the-native-gallery). To launch it directly after building with the `dev` preset, run

```sh
./build/dev/gallery/ImGidaGallery --playground
```

![The Soft preset in the Theme Playground, with color and spacing controls beside a live workspace form](gallery/playground.png)

## Compare presets

Choose **Default**, **Compact**, **Soft**, **Minimal**, **Industrial** or **High Contrast**. Use the sun or moon beside the preset to change the preview independently of the gallery. Try typing in the workspace name, changing access or toggling email updates. The form keeps its values as you switch presets. Creating a workspace only shows a confirmation in the preview.

The gallery keeps a separate draft for each preset and appearance until you close it. **Reset** restores the selected draft. Drag the divider between the controls and preview to adjust their widths. Double-click the line to restore the default widths. In a narrow window, switch between **Edit**, **Preview** and **C++**.

## Tune the form

- **Colors** — Select a swatch or edit its hex value. The last two digits in `#RRGGBBAA` control opacity.
- **Shape & spacing** — Adjust control height, corner radius, border width, padding, spacing and icon dimensions in logical pixels. Drag the slider or the numeric value beside it.
- **Typography** — Change the heading, body and caption sizes. Larger text can raise the minimum height of a control.
- **Interaction** — Hover, press or focus controls to check their colors. Use the **Interactive** menu to preview a disabled or busy action or an invalid name. On a narrow screen, this menu sits at the top of **Edit**.
- **Motion** — Choose an easing curve and durations in milliseconds. **Test motion** runs the fast, normal and slow transitions together. Turn off animations to compare instant updates.

## Use the theme in an application

The **C++** tab shows the selected preset and your overrides. **Copy C++** copies a self-contained `CreateTheme` function. The example form, its contents and the interaction menu stay in the gallery.

Paste the function into a source file and keep the returned theme alive for the duration of each scope. Pass a loaded medium-weight font to `CreateTheme` to match the gallery’s label weight, or omit it to use the current font.

```cpp
#include <ImGida/Button.hpp>

// Place the copied CreateTheme function above this code.

bool DrawWorkspaceButton() {
    static const auto theme = CreateTheme();
    const ImGida::ThemeScope scope(theme);
    return ImGida::Button("create", "Create workspace");
}
```

See [customization examples](USAGE.md#use-customization) for component overrides, custom rendering and interaction behavior.
