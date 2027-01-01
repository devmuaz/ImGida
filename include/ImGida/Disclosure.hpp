#pragma once

#include <ImGida/Composition.hpp>
#include <ImGida/Theme.hpp>
#include <initializer_list>

namespace ImGida {
    /// Placement of the disclosure arrow and the expanded body.
    enum class CollapsibleVariant {
        /// Trailing arrow and a body aligned with the heading's left edge.
        Default,

        /// Leading disclosure arrow, optional icon and an indented body with a guide.
        Tree
    };

    /// Appearance, availability and initial expansion of a single disclosure.
    struct CollapsibleOptions {
        /// Prevent activation of the header and disable controls in an open body.
        bool disabled = false;

        /// Optional glyph before the title.
        Icon icon = nullptr;

        /// Override the appearance of this section and its header.
        Style style{};

        /// Initial state for the overload that remembers it by ID. Ignored with caller-owned state.
        bool defaultOpen = false;

        /// Choose the standard heading or an indented tree section.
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
    /// The title can be translated or changed without resetting the section. Returns true
    /// when the user toggles the section this frame.
    [[nodiscard]] bool Collapsible(
        std::string_view id,
        std::string_view title,
        const Content& body,
        const CollapsibleOptions& options = {}
    );

    /// One section of an accordion. Keep the strings and callback captures valid through the call.
    struct AccordionItem {
        /// Stable ID unique within the accordion, also used to scope the body.
        std::string_view id;

        /// Single-line heading, shortened to fit the available width.
        std::string_view title;

        /// Submit the section's contents while expanded.
        Content body;

        /// Prevent header activation and disable controls in the expanded section.
        bool disabled = false;

        /// Optional glyph before the heading.
        Icon icon = nullptr;
    };

    /// Shared behavior and styling for all sections in an accordion.
    struct AccordionOptions {
        /// Allow activating the current heading again to close all sections.
        bool collapsible = true;

        /// Override the appearance of the accordion and its headers.
        Style style{};
    };

    /// Show at most one expanded section. The current body is submitted before a new selection
    /// takes effect, so switching sections displays the new body on the next frame.
    ///
    /// @param id Stable ID for the group.
    /// @param[in,out] expanded Caller-owned zero-based section index, or -1 for none.
    /// @param items Borrowed sections in display order.
    /// @param options Collapse policy and shared style.
    /// @return True when the user changes the expanded index.
    [[nodiscard]] bool Accordion(
        std::string_view id,
        int& expanded,
        std::span<const AccordionItem> items,
        const AccordionOptions& options = {}
    );

    /// Define sections inline. Returns true when the user's selection updates expanded.
    [[nodiscard]] inline bool Accordion(
        std::string_view id,
        int& expanded,
        std::initializer_list<AccordionItem> items,
        const AccordionOptions& options = {}
    ) {
        return Accordion(id, expanded, std::span<const AccordionItem>{items.begin(), items.size()}, options);
    }
} // namespace ImGida
