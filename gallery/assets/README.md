The [Attachment examples](../examples/attachment) use 160 × 160 center crops of three office photographs. The three consecutive RGB8 images in `office-previews.rgb` are ordered workspace, desk, office. The library itself has no image assets or texture loader. [Unsplash license](https://unsplash.com/license)

- [Workspace photograph](https://images.unsplash.com/photo-1497366754035-f200968a6e72)
- [Desk photograph](https://images.unsplash.com/photo-1497215728101-856f4ea42174)
- [Office photograph](https://images.unsplash.com/photo-1497366811353-6870744d04b2)

## Avatar portraits

The [Avatar examples](../examples/avatar) use four original, fictional portraits drawn for ImGida. Both the [editable SVG](avatars.svg) and the gallery texture are covered by the project's [MIT license](../../LICENSE).

The SVG stacks Casey, Morgan, Eli and Priya from top to bottom. To update `avatars.rgb`, render the sheet at 96 × 384 pixels and export the rows in order as raw RGB8, with no header, padding or alpha channel. The gallery embeds this file directly, so building it requires no SVG renderer.

The gallery prepares grayscale textures at startup and keeps Casey in color for the badge and dropdown examples. Applications supply their own textures.
