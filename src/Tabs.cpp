#include <ImGida/Tabs.hpp>
#include "detail/ChoiceStrip.hpp"

namespace ImGida {
    bool Tabs(std::string_view id, Options options, int& selected, Orientation o, TabVariant variant) {
        const auto kind = variant == TabVariant::Line ? Detail::StripKind::LineTab : Detail::StripKind::Tab;
        const int picked = Detail::Strip(id, options, selected, o, kind, ButtonVariant::Ghost);
        return Detail::UpdateSelection(selected, picked);
    }
} // namespace ImGida
