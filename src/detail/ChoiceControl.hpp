#pragma once

#include <ImGida/Checkbox.hpp>
#include <ImGida/Switch.hpp>
#include <ImGida/RadioGroup.hpp>

namespace ImGida::Detail {
    enum class ToggleKind { Checkbox, Switch };

    enum class FieldKind { Switch, Radio };

    bool ToggleControl(
        ToggleKind kind,
        std::string_view id,
        std::string_view label,
        CheckState& value,
        const ToggleOptions& options
    );
    bool ToggleBoolean(
        ToggleKind kind,
        std::string_view id,
        std::string_view label,
        bool& checked,
        const ToggleOptions& options
    );
    bool ChoiceField(
        FieldKind kind,
        std::string_view id,
        std::string_view label,
        bool& on,
        const SwitchFieldOptions& options
    );
    bool RadioItem(const Option& option, bool selected, const RadioGroupOptions& group, bool card);
} // namespace ImGida::Detail
