#include <ImGida/Popover.hpp>
#include <ImGida/Theme.hpp>
#include "detail/Popup.hpp"

namespace ImGida {
    void Popover(std::string_view id, std::string_view label, const Content& items, float width, Icon icon) {
        Popover(id, label, items, {.width = width}, {.variant = ButtonVariant::Outline, .icon = icon});
    }

    void Popover(
        std::string_view id,
        std::string_view label,
        const Content& items,
        const PopoverOptions& placement,
        const ButtonOptions& trigger
    ) {
        ComponentScope componentScope(Component::Popover, placement.style);
        Detail::PopupTrigger(id, label, items, false, placement, trigger);
    }

    void PopoverAtLastItem(std::string_view id, bool activated, const Content& items, float width) {
        PopoverAtLastItem(id, activated, items, {.width = width});
    }

    void PopoverAtLastItem(
        std::string_view id,
        bool activated,
        const Content& items,
        const PopoverOptions& options
    ) {
        ComponentScope componentScope(Component::Popover, options.style, false);
        Detail::Skin skin(id);
        Detail::AnchoredPopup(skin, activated, items, false, options);
    }

    void PopoverHeader(std::string_view title, std::string_view description) {
        ComponentScope componentScope(Component::Popover);
        Detail::PanelHeader(title, description, true);
    }
} // namespace ImGida
