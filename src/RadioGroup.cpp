#include <ImGida/RadioGroup.hpp>
#include "detail/ChoiceStrip.hpp"

namespace ImGida {
    bool RadioGroup(
        std::string_view id,
        Options choices,
        int& selected,
        Orientation orientation,
        const RadioGroupOptions& options
    ) {
        const int picked = Detail::Strip(
            id, choices, selected, orientation, Detail::StripKind::Radio, ButtonVariant::Ghost, {},
            {.radio = &options}
        );
        return Detail::UpdateSelection(selected, picked);
    }

    bool RadioCards(std::string_view id, Options choices, int& selected, const RadioGroupOptions& options) {
        const int picked = Detail::Strip(
            id, choices, selected, Orientation::Vertical, Detail::StripKind::Radio, ButtonVariant::Ghost, {},
            {.radio = &options, .radioCards = true}
        );
        return Detail::UpdateSelection(selected, picked);
    }
} // namespace ImGida
