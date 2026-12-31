#include <ImGida/Checkbox.hpp>
#include <ImGida/Theme.hpp>
#include "detail/ChoiceControl.hpp"

namespace ImGida {
    bool Checkbox(std::string_view id, std::string_view label, bool& checked, const ToggleOptions& options) {
        ComponentScope componentScope(Component::Checkbox, options.style);
        return Detail::ToggleBoolean(Detail::ToggleKind::Checkbox, id, label, checked, options);
    }

    bool Checkbox(
        std::string_view id,
        std::string_view label,
        CheckState& checked,
        const ToggleOptions& options
    ) {
        ComponentScope componentScope(Component::Checkbox, options.style);
        return Detail::ToggleControl(Detail::ToggleKind::Checkbox, id, label, checked, options);
    }
} // namespace ImGida
