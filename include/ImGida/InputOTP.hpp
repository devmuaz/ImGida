#pragma once

#include <ImGida/Style.hpp>

#include <imgui.h>
#include <string>
#include <string_view>

namespace ImGida {

    /// Character filters for typed and pasted one-time codes.
    namespace OTPPattern {

        /// Test a character for numeric input.
        ///
        /// @param c Character to test.
        /// @return True for ASCII digits 0 through 9.
        constexpr bool Digits(char c) {
            return c >= '0' && c <= '9';
        }

        /// Test a character for alphanumeric input without changing its case.
        ///
        /// @param c Character to test.
        /// @return True for ASCII letters and digits.
        constexpr bool Alphanumeric(char c) {
            return Digits(c) || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
        }
    } // namespace OTPPattern

    /// Rules and layout for a one-time code editor with one keyboard stop.
    struct InputOTPOptions {
        /// Number of visible slots and maximum code length. Valid lengths are 1 through 32.
        int length = 6;

        /// Insert a separator after every group of this many slots. Zero keeps one group.
        int groupSize = 0;

        /// Test each printable ASCII character on entry or paste. Return true to accept it. A null pointer
        /// uses OTPPattern::Digits.
        bool (*pattern)(char) = OTPPattern::Digits;

        /// Dim the control and skip editing and keyboard navigation.
        bool disabled = false;

        /// Highlight the slot borders without modifying the code.
        bool invalid = false;

        /// Preferred width and minimum height of each slot in logical pixels.
        ImVec2 slotSize{32, 32};

        /// Gap in logical pixels between groups, including the dash.
        float separatorWidth = 16;

        /// Override the active theme and enclosing style scopes for this instance.
        Style style{};
    };

    /// Edit a code with a visual slot per character. Slots and gaps shrink to fit the row. Drag or use Shift
    /// with the arrow keys to select a range. Clicking an empty slot resumes at the first empty position.
    ///
    /// @param id Stable ID for the code editor, unique in the current ImGui ID scope.
    /// @param[in,out] value Caller-owned code. Supply at most one accepted ASCII character per slot.
    /// @param options Code length, character filter, grouping, slot dimensions and interaction states.
    /// @return True on an edit. An invalid length submits no item and returns false.
    [[nodiscard]] bool InputOTP(std::string_view id, std::string& value, const InputOTPOptions& options);

    /// Edit a numeric code with an optional single separator.
    ///
    /// @param id Stable ID for the code editor, unique in the current ImGui ID scope.
    /// @param[in,out] value Caller-owned code. Supply at most one accepted ASCII character per slot.
    /// @param digits Number of digit slots, from 1 to 32.
    /// @param split Insert one separator after this many slots when strictly between zero and the digit
    ///     count.
    /// @param disabled Dim the control and prevent input.
    /// @return True on an edit. An invalid length submits no item and returns false.
    [[nodiscard]] bool InputOTP(
        std::string_view id,
        std::string& value,
        int digits = 6,
        int split = 0,
        bool disabled = false
    );

} // namespace ImGida
