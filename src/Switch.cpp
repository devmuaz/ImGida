#include <ImGida/Switch.hpp>
#include "detail/ChoiceControl.hpp"

namespace ImGida {
    bool Switch(std::string_view id, std::string_view label, bool& on, const ToggleOptions& options) {
        return Detail::ToggleBoolean(Detail::ToggleKind::Switch, id, label, on, options);
    }

    bool SwitchField(
        std::string_view id,
        std::string_view label,
        bool& on,
        const SwitchFieldOptions& options
    ) {
        return Detail::ChoiceField(Detail::FieldKind::Switch, id, label, on, options);
    }
} // namespace ImGida
