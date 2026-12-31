#include <ImGida/Disclosure.hpp>
#include <ImGida/Navigation.hpp>

#include "detail/Icons.hpp"
#include "detail/Primitives.hpp"

namespace ImGida {
    namespace {
        bool Section(const AccordionItem& item, bool& open, const Style& style, bool toggleImmediately) {
            Detail::Skin skin(item.id);
            ImGui::BeginGroup();
            auto header = style;
            // The outer disclosure already faded the entire group.
            header.opacity.reset();
            header.normal.opacity.reset();
            const bool activated = NavigationItem(
                "header", item.title, open,
                {.icon = item.icon,
                 .trailingIcon = open ? Detail::Icons::Expand : Detail::Icons::Submenu,
                 .disabled = item.disabled,
                 .style = header}
            );
            if (toggleImmediately && activated)
                open = !open;
            if (item.body && open) {
                ImGui::BeginDisabled(item.disabled);
                item.body();
                ImGui::EndDisabled();
            }
            ImGui::EndGroup();
            return activated;
        }
    } // namespace

    bool Collapsible(
        std::string_view id,
        std::string_view title,
        bool& open,
        const Content& body,
        const CollapsibleOptions& options
    ) {
        const ComponentScope scope(Component::Collapsible, options.style);
        return Section({id, title, body, options.disabled, options.icon}, open, scope.GetStyle(), true);
    }

    bool Accordion(
        std::string_view id,
        int& expanded,
        std::span<const AccordionItem> items,
        const AccordionOptions& options
    ) {
        const ComponentScope scope(Component::Accordion, options.style);
        Detail::Skin skin(id);
        // Snapshot the selection. A lower heading can activate after the old body has already run.
        const int current = expanded;
        int next = current;
        ImGui::BeginGroup();
        for (std::size_t i = 0; i < items.size(); ++i) {
            bool open = static_cast<int>(i) == current;
            if (Section(items[i], open, scope.GetStyle(), false))
                next = open && options.collapsible ? -1 : static_cast<int>(i);
        }
        ImGui::EndGroup();
        if (next == current)
            return false;
        expanded = next;
        return true;
    }
} // namespace ImGida
