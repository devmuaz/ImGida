#include <ImGida/Disclosure.hpp>
#include <ImGida/Typography.hpp>

bool DisclosureAccordion() {
    using namespace ImGida;
    static int expanded = 0;
    return Accordion(
        "help", expanded,
        {{"undo", "Can I restore a previous version?",
          [] { Paragraph("Open Version history and choose the copy you want to restore."); }},
         {"export", "How can I export a project?",
          [] { Paragraph("Choose Export in the File menu and pick a destination."); }},
         {"access", "Who can see my drafts?",
          [] { Paragraph("Your drafts stay private until you invite someone."); }}}
    );
}
