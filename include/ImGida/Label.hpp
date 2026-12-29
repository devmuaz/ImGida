#pragma once

#include <string_view>

namespace ImGida {

    /// Draw wrapping text in the medium font without adding a keyboard stop. Use separate ImGui ID scopes for
    /// repeated labels. To focus an editor on a press, call ImGui::SetKeyboardFocusHere() before submitting
    /// it.
    ///
    /// @param text Literal UTF-8 label text. Empty text submits no item.
    /// @param disabled Mute the label and ignore presses. Disable the associated control separately.
    /// @return True on a left mouse press over an enabled, nonempty label.
    bool Label(std::string_view text, bool disabled = false);

} // namespace ImGida
