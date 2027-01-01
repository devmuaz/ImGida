#pragma once

#include <ImGida/Button.hpp>
#include <functional>
#include <optional>
#include <span>
#include <string_view>

namespace ImGida {

    /// Draw one slot synchronously in the calling component. Captures must remain valid for the call. Handle
    /// actions and update caller-owned state inside the callback.
    using Content = std::function<void()>;

    /// Direction in which a component arranges its children.
    enum class Orientation {
        /// Place items from left to right.
        Horizontal,

        /// Stack items from top to bottom.
        Vertical
    };

    /// One borrowed choice. Use non-null, null-terminated UTF-8 strings. Leave optional fields at their
    /// empty defaults when unused.
    struct Option {
        /// Stable identifier, unique across the collection, including all groups.
        const char* id;

        /// Visible text. Buttons and toggles can use an empty label with an icon.
        const char* label;

        /// Keep the choice visible while preventing selection and keyboard traversal.
        bool disabled = false;

        /// Section heading for grouped lists. A change of group starts a new section.
        const char* group = "";

        /// Shortcut hint for command and unchecked choice rows. The application handles the binding.
        const char* shortcut = "";

        /// Optional glyph for controls that support an icon beside the label.
        Icon icon = nullptr;

        /// Muted supporting text in Select, Combobox and radio groups.
        const char* description = "";

        /// Short, non-interactive count shown after the label in Tabs.
        const char* badge = "";

        /// Leading status dot in Select's trigger and choice rows. Takes precedence over the row icon.
        std::optional<Color> dotColor{};
    };

    /// Options in display order. Keep the array and its referenced strings alive until the component returns.
    using Options = std::span<const Option>;

} // namespace ImGida
