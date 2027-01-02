#pragma once

#include <string_view>

namespace ImGida {
    /// Return whether the current Dear ImGui context has a clipboard writer.
    /// Use this to disable copy actions when the host has no clipboard support.
    [[nodiscard]] bool CanCopyToClipboard();

    /// Send a borrowed UTF-8 text range to the host's clipboard writer. The range
    /// need not be null-terminated. Empty text and embedded nulls leave the clipboard alone.
    ///
    /// @return True when the writer was called. The platform provides no success status.
    bool CopyToClipboard(std::string_view text);
} // namespace ImGida
