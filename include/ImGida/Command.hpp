#pragma once

#include <ImGida/Composition.hpp>
#include <string>

namespace ImGida {

    /// Draw an inline command list filtered by label or group. Click a command or use the arrow keys and
    /// Enter to invoke an enabled match.
    ///
    /// @param id Stable ID for the command list, unique in the current ImGui ID scope.
    /// @param commands Commands in display order. The host binds shortcuts shown alongside the labels.
    /// @param[in,out] query Caller-owned search text. Keep it across frames and clear it to reset the filter.
    /// @param placeholder Null-terminated hint shown when the search field is empty.
    /// @param height Height of the results area in logical pixels. Zero reserves space for all unfiltered
    ///     rows.
    /// @return Original zero-based index of the invoked command, or -1 if none was invoked.
    [[nodiscard]] int Command(
        std::string_view id,
        Options commands,
        std::string& query,
        const char* placeholder = "Type a command...",
        float height = 200.0f
    );

    /// Draw a centered command palette each frame. Opening focuses the search field. Invoking a command,
    /// pressing Escape or clicking the backdrop closes the palette.
    ///
    /// @param id Stable ID for the palette, unique in the current ImGui ID scope.
    /// @param commands Commands in display order. The host binds shortcuts shown alongside the labels.
    /// @param[in,out] query Caller-owned search text. Keep it across frames and clear it to reset the filter.
    /// @param[in,out] open Set true to present the dialog. Dismissal sets it to false.
    /// @param placeholder Null-terminated hint shown when the search field is empty.
    /// @param maxHeight Maximum height of the results area in logical pixels. Short lists shrink to fit.
    /// @param width Requested panel width in logical pixels.
    /// @return Original zero-based index of the invoked command, or -1 if none was invoked.
    [[nodiscard]] int CommandDialog(
        std::string_view id,
        Options commands,
        std::string& query,
        bool& open,
        const char* placeholder = "Type a command or search...",
        float maxHeight = 280.f,
        float width = 384.f
    );

} // namespace ImGida
