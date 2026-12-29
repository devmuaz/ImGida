#pragma once

#include "Primitives.hpp"
#include <ImGida/Popover.hpp>

namespace ImGida::Detail {
    void AnchoredPopup(
        Skin& skin,
        bool activated,
        const Content& body,
        bool menu,
        const PopoverOptions& options
    );
    void PopupTrigger(
        std::string_view id,
        std::string_view label,
        const Content& body,
        bool menu,
        PopoverOptions placement,
        ButtonOptions trigger
    );
    void PanelHeader(std::string_view title, std::string_view description, bool muted);
} // namespace ImGida::Detail
