#include <ImGida/DropdownMenu.hpp>
#include <ImGida/Theme.hpp>
#include "detail/MenuSurface.hpp"
#include "detail/Popup.hpp"

namespace ImGida {
    namespace {
        constexpr float dropdownWidth = 160;
    } // namespace

    void Detail::DropdownAtAnchor(Skin& skin, bool activated, const Content& items, bool alignEnd) {
        Detail::AnchoredPopup(
            skin, activated, items, true,
            {
                .width = dropdownWidth,
                .align = alignEnd ? PopoverAlign::End : PopoverAlign::Start,
            }
        );
    }

    void DropdownMenu(std::string_view id, std::string_view label, const Content& items, Icon icon) {
        DropdownMenu(id, label, items, dropdownWidth, icon);
    }

    void DropdownMenu(
        std::string_view id,
        std::string_view label,
        const Content& items,
        float width,
        Icon icon
    ) {
        DropdownMenu(
            id, label, items, {.width = width, .align = PopoverAlign::Start},
            {.variant = ButtonVariant::Outline, .icon = icon}
        );
    }

    void DropdownMenu(
        std::string_view id,
        std::string_view label,
        const Content& items,
        const PopoverOptions& placement,
        const ButtonOptions& trigger
    ) {
        ComponentScope componentScope(Component::DropdownMenu, placement.style);
        Detail::PopupTrigger(id, label, items, true, placement, trigger);
    }

    void DropdownMenu(
        std::string_view id,
        const std::function<bool(bool)>& trigger,
        const Content& items,
        const PopoverOptions& placement
    ) {
        ComponentScope componentScope(Component::DropdownMenu, placement.style);
        if (!trigger)
            return;
        Detail::Skin skin(id);
        const bool activated = trigger(ImGui::IsPopupOpen("content"));
        Detail::AnchoredPopup(skin, activated, items, true, placement);
    }

    void DropdownMenuAtLastItem(std::string_view id, bool activated, const Content& items) {
        ComponentScope componentScope(Component::DropdownMenu, {}, false);
        Detail::Skin skin(id);
        Detail::DropdownAtAnchor(skin, activated, items);
    }
} // namespace ImGida
