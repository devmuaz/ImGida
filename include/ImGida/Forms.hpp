#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>

#include <optional>
#include <span>
#include <string>

namespace ImGida {

    /// Hint, actions and interaction settings for a single-line search editor.
    struct SearchFieldOptions {
        /// Borrowed, null-terminated UTF-8 hint shown while the query is empty.
        const char* placeholder = "Search...";

        /// Width in logical pixels, limited to the available row. Zero fills the row.
        float width = 0;

        /// Disable editing, focus requests and the clear button.
        bool disabled = false;

        /// Offer a clear button for a nonempty query when space permits. Clearing restores editor focus.
        bool clearable = true;

        /// Request keyboard focus on this frame, for instance after a keyboard shortcut.
        bool focusEditor = false;

        /// Replace the leading magnifying glass. Narrow fields omit the glyph.
        Icon icon = nullptr;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};

        /// Show the validation border while the query is invalid.
        bool invalid = false;

        /// Called once when Enter submits this search, independently of query edits.
        Content onSubmit{};
    };

    /// Edit a search query. The host filters its own results.
    ///
    /// @param id Stable ID for the search field, unique in the current ImGui ID scope.
    /// @param[in,out] query Caller-owned UTF-8 text. Preserve it across frames.
    /// @param options Hint, clear button, focus request and optional submission callback.
    /// @return True on an edit or clear. Pressing Enter alone returns false.
    [[nodiscard]] bool SearchField(
        std::string_view id,
        std::string& query,
        const SearchFieldOptions& options = {}
    );

    /// Appearance and interaction settings for a fixed-capacity password editor.
    struct PasswordFieldOptions {
        /// Borrowed, null-terminated UTF-8 hint displayed when the buffer is empty.
        const char* placeholder = "";

        /// Width in logical pixels, including the visibility button. Zero fills the available row.
        float width = 0;

        /// Disable editing, submission and the visibility button.
        bool disabled = false;

        /// Highlight the field with a validation border. The caller validates the value.
        bool invalid = false;

        /// Icon for revealing the password. Supply both icons to replace the text buttons.
        Icon showIcon = nullptr;

        /// Icon for masking the password again.
        Icon hideIcon = nullptr;

        /// Label for the reveal action. Used as a tooltip with icons.
        std::string_view showLabel = "Show";

        /// Label for the hide action. Used as a tooltip with icons.
        std::string_view hideLabel = "Hide";

        /// Override the active theme and enclosing style scopes for this field.
        Style style{};

        /// Called when Enter submits the editor, independently of text edits.
        Content onSubmit{};

        /// Increment when clearing or replacing the buffer externally to discard active editing state.
        /// This leaves the caller's revealed flag unchanged.
        unsigned revision = 0;
    };

    /// Edit a password in place. Narrow fields omit the visibility button. Masking disables cut and
    /// copy. Undo and redo stay disabled even when the password is visible. The host owns the plain
    /// text and is responsible for clearing it.
    ///
    /// @param id Stable ID for the field, unique in the current ImGui ID scope.
    /// @param[in,out] buffer Writable UTF-8 storage including space for the terminating null byte.
    ///     An empty span or one without a terminator skips the field.
    /// @param[in,out] revealed Keep this flag across frames. Initialize it to false to mask the text.
    /// @param options Width, visibility actions, submission callback and buffer revision.
    /// @return True only when the text changes. Toggling visibility alone returns false.
    [[nodiscard]] bool PasswordField(
        std::string_view id,
        std::span<char> buffer,
        bool& revealed,
        const PasswordFieldOptions& options = {}
    );

    /// Constraints and presentation for a numeric editor. Only edits are clamped. The editor is
    /// disabled if the effective lower bound exceeds the upper bound.
    struct NumberInputOptions {
        /// Inclusive lower bound. Omit to use the lowest finite value of the edited type.
        std::optional<double> min{};

        /// Inclusive upper bound. Omit to use the highest finite value of the edited type.
        std::optional<double> max{};

        /// Increment for the repeatable minus and plus buttons. A nonpositive step hides them.
        /// Narrow fields omit the buttons. Typed values need not be multiples of the step.
        double step = 1;

        /// Total width in logical pixels, including step buttons. Zero fills the available row.
        float width = 0;

        /// Dim the control and prevent input and keyboard navigation.
        bool disabled = false;

        /// Allow selection and copying while preventing changes from typing or stepping.
        bool readOnly = false;

        /// Highlight the border of an enabled editor. The host validates the value.
        bool invalid = false;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Edit an integer. Fractional bounds round inward. A positive step rounds to the nearest
    /// integer with a minimum of one.
    ///
    /// @param id Stable ID for the editor, unique in the current ImGui ID scope.
    /// @param[in,out] value Caller-owned integer. Preserve it across frames.
    /// @param options Inclusive bounds, step size, availability and appearance.
    /// @return True only when the edited value differs from the original after clamping.
    [[nodiscard]] bool NumberInput(std::string_view id, int& value, const NumberInputOptions& options = {});

    /// Edit a single-precision value. Nonfinite edits are ignored.
    ///
    /// @param id Stable ID for the editor, unique in the current ImGui ID scope.
    /// @param[in,out] value Caller-owned number. Preserve it across frames.
    /// @param options Inclusive bounds, step size, availability and appearance.
    /// @return True only when the edited value differs from the original after clamping.
    [[nodiscard]] bool NumberInput(std::string_view id, float& value, const NumberInputOptions& options = {});

    /// Edit a double-precision value. Nonfinite edits are ignored.
    ///
    /// @param id Stable ID for the editor, unique in the current ImGui ID scope.
    /// @param[in,out] value Caller-owned number. Preserve it across frames.
    /// @param options Inclusive bounds, step size, availability and appearance.
    /// @return True only when the edited value differs from the original after clamping.
    [[nodiscard]] bool NumberInput(
        std::string_view id,
        double& value,
        const NumberInputOptions& options = {}
    );

    /// Responsive layout for a label, optional description and trailing control.
    struct FormRowOptions {
        /// Borrowed UTF-8 helper text that wraps below the title.
        std::string_view description{};

        /// Width reserved for the control in logical pixels. Zero stacks unless measureControl overrides it.
        float controlWidth = 160;

        /// Minimum label column width in logical pixels before the control moves below the text.
        float minLabelWidth = 160;

        /// Mute the text and disable all controls submitted by the callback.
        bool disabled = false;

        /// Style the row. The gap sets the horizontal space between the label and the control.
        Style style{};

        /// Measure the preferred width in logical pixels under the row's font and style.
        /// This runs once before layout and takes precedence over controlWidth. Return zero to stack.
        std::function<float()> measureControl{};
    };

    /// Wrap the text beside one trailing control or stack it above the control in narrow rows.
    /// Clicking the text requests focus for the first keyboard target inside the slot.
    ///
    /// @param id Stable ID for the row, unique in the current ImGui ID scope.
    /// @param title Visible UTF-8 label. Leave empty to omit it.
    /// @param control Draw the control and handle changes. A supplied callback runs once per call.
    /// @param options Description, layout, disabled state and optional control measurement.
    void FormRow(
        std::string_view id,
        std::string_view title,
        const Content& control,
        const FormRowOptions& options = {}
    );
} // namespace ImGida
