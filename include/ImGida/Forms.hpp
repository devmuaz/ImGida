#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

#include <optional>
#include <string>

namespace ImGida {
    struct SearchFieldOptions {
        const char* placeholder = "Search...";
        float width = 0;
        bool disabled = false;
        bool clearable = true;
        /// Request keyboard focus on this frame, for instance after a keyboard shortcut.
        bool focusEditor = false;
        /// Override the built-in magnifying glass.
        Icon icon = nullptr;
        Style style{};
    };

    /// A UTF-8 input with a leading icon and optional clear button. Filtering stays in the host.
    /// Returns true on an edit, including clearing a non-empty query.
    [[nodiscard]] bool SearchField(
        std::string_view id,
        std::string& query,
        const SearchFieldOptions& options = {}
    );

    struct NumberInputOptions {
        std::optional<double> min{};
        std::optional<double> max{};
        /// Positive steps show repeatable minus/plus buttons when there is room.
        double step = 1;
        float width = 0;
        bool disabled = false;
        bool readOnly = false;
        bool invalid = false;
        Style style{};
    };

    /// Edit a number using the native text editor. Clamp on edits only. An empty range
    /// disables editing. A nonpositive step hides the buttons without restricting typed values.
    [[nodiscard]] bool NumberInput(std::string_view id, int& value, const NumberInputOptions& options = {});
    [[nodiscard]] bool NumberInput(std::string_view id, float& value, const NumberInputOptions& options = {});
    [[nodiscard]] bool NumberInput(
        std::string_view id,
        double& value,
        const NumberInputOptions& options = {}
    );

    struct FormRowOptions {
        std::string_view description{};
        /// Width reserved for the trailing editor, in logical pixels. Zero always stacks.
        float controlWidth = 160;
        /// Stack the control below the text when its column would be narrower than this.
        float minLabelWidth = 160;
        bool disabled = false;
        Style style{};
    };

    /// Wrap the title and optional description beside one trailing control. The callback
    /// runs once. Clicking the text focuses the next keyboard target inside the slot.
    void FormRow(
        std::string_view id,
        std::string_view title,
        const Content& control,
        const FormRowOptions& options = {}
    );
} // namespace ImGida
