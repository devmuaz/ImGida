#include <ImGida/Popover.hpp>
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
        Detail::Skin skin(id);
        Detail::AnchoredPopup(skin, activated, items, false, options);
    }

    void PopoverHeader(std::string_view title, std::string_view description) {
        Detail::PanelHeader(title, description, true);
    }
} // namespace ImGida
