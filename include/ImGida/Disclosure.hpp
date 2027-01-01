#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>
#include <initializer_list>

namespace ImGida {
    enum class CollapsibleVariant {
        Default,
        /// Leading disclosure arrow, optional icon and an indented body with a guide.
        Tree
    };

    struct CollapsibleOptions {
        bool disabled = false;
        Icon icon = nullptr;
        Style style{};
        /// Initial state for the overload that remembers it by ID.
        bool defaultOpen = false;
        CollapsibleVariant variant = CollapsibleVariant::Default;
        /// Short count displayed on the trailing edge of a tree heading.
        std::string_view badge{};
    };

    /// Draw a disclosure header with a caller-owned open state. An open body runs once
    /// inside the section's ID scope. Returns true when activation changes the state.
    [[nodiscard]] bool Collapsible(
        std::string_view id,
        std::string_view title,
        bool& open,
        const Content& body,
        const CollapsibleOptions& options = {}
    );

    /// Keep the expanded state in the current window, scoped to the stable ID.
    /// The title can be translated or changed without resetting the section.
    [[nodiscard]] bool Collapsible(
        std::string_view id,
        std::string_view title,
        const Content& body,
        const CollapsibleOptions& options = {}
    );

    struct AccordionItem {
        std::string_view id;
        std::string_view title;
        Content body;
        bool disabled = false;
        Icon icon = nullptr;
    };

    struct AccordionOptions {
        /// Allow activating the current heading again to close all sections.
        bool collapsible = true;
        Style style{};
    };

    /// Show a group of disclosures with one expanded index or -1 for none.
    /// Returns true when the user changes the expanded index.
    [[nodiscard]] bool Accordion(
        std::string_view id,
        int& expanded,
        std::span<const AccordionItem> items,
        const AccordionOptions& options = {}
    );

    [[nodiscard]] inline bool Accordion(
        std::string_view id,
        int& expanded,
        std::initializer_list<AccordionItem> items,
        const AccordionOptions& options = {}
    ) {
        return Accordion(id, expanded, std::span<const AccordionItem>{items.begin(), items.size()}, options);
    }
} // namespace ImGida
