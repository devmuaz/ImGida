#include <ImGida/Switch.hpp>
#include <ImGida/Theme.hpp>
#include "detail/ChoiceControl.hpp"

namespace ImGida {
    bool Switch(std::string_view id, std::string_view label, bool& on, const ToggleOptions& options) {
        ComponentScope componentScope(Component::Switch, options.style);
        return Detail::ToggleBoolean(Detail::ToggleKind::Switch, id, label, on, options);
    }

    bool SwitchField(
        std::string_view id,
        std::string_view label,
        bool& on,
        const SwitchFieldOptions& options
    ) {
        ComponentScope componentScope(Component::SwitchField, options.style);
        return Detail::ChoiceField(Detail::FieldKind::Switch, id, label, on, options);
    }
} // namespace ImGida
