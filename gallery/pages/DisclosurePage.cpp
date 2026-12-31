#include "ExampleSources.hpp"

namespace Gallery {
    namespace {
        constexpr Example examples[] = {
            {"Collapsible", "Toggle the section to reveal the auto-save interval.",
             Samples::DisclosureCollapsible, 368},
            {"Accordion", "Open a question to read its answer. Click it again to close every section.",
             Samples::DisclosureAccordion, 390},
        };
        constexpr Parameter parameters[] = {
            {"open", "bool&", "Required", "Keep the open state between frames."},
            {"body", "Content", "Required", "Draw the contents of an open section."},
            {"expanded", "int&", "Required", "Use the active index or -1 for none."},
            {"items", "AccordionItem[]", "Required", "Give each section an ID, title and body callback."},
            {"collapsible", "bool", "true", "Allow closing the only expanded section."},
            {"disabled", "bool", "false", "Disable both header activation and contents."},
        };
    } // namespace

    void DrawDisclosurePage(const ImGida::Theme& theme, ImFont* codeFont, float scale) {
        static const ExamplePage page{
            "Disclosure",
            "Reveal details on demand or show one section at a time.",
            examples,
            "namespace ImGida {\n"
            "    bool Collapsible(std::string_view id, std::string_view title, bool& open, const Content& "
            "body, const CollapsibleOptions& options = {});\n"
            "    bool Accordion(std::string_view id, int& expanded, std::span<const AccordionItem> items, "
            "const AccordionOptions& options = {});\n"
            "}",
            "Both controls return true when a heading changes the open state. Accordion draws at most one "
            "body per frame.",
            parameters,
            264};
        page.Draw(theme, codeFont, scale);
    }
} // namespace Gallery
