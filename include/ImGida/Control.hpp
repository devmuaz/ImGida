#pragma once

#include <ImGida/Style.hpp>
#include <optional>

/// Immediate-mode components for Dear ImGui. Submit controls in an active window each frame.
/// Keep IDs stable across frames and unique within their enclosing ImGui ID scope. Enable
/// ImGuiConfigFlags_NavEnableKeyboard in the host to navigate controls with the keyboard.
namespace ImGida {

    /// Control size presets. Heights below are the default minimums in logical pixels. A larger font can
    /// increase the actual height.
    enum class Size {
        /// Use the compact 28-pixel preset.
        Compact,

        /// Use the standard 32-pixel preset.
        Standard,

        /// Use the roomiest 40-pixel preset.
        Comfortable,

        /// Use the smallest 24-pixel preset.
        ExtraSmall,

        /// Use the 36-pixel preset between Standard and Comfortable.
        Large
    };

    /// Shared settings for Checkbox, Switch and Toggle.
    struct ToggleOptions {
        /// Override Theme::controlSize for the hit target and indicator.
        std::optional<Size> size{};

        /// Dim the control, suppress activation and skip keyboard navigation.
        bool disabled = false;

        /// Mark an enabled checkbox or switch as invalid. Toggle ignores this flag.
        bool invalid = false;

        /// Replace the visual presentation while retaining input, focus and ID handling.
        Renderer render{};

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};

        /// Fill the available row and wrap a checkbox or switch label. All lines toggle the control.
        bool wrapLabel = false;
    };

} // namespace ImGida
