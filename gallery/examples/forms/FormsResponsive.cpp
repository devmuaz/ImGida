#include <ImGida/Forms.hpp>
#include <ImGida/Input.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Select.hpp>

void FormsResponsive() {
    using namespace ImGida;
    static std::string project = "Workspace";
    static int copies = 3;
    static int access = 0;
    constexpr Option choices[] = {{"private", "Private"}, {"team", "Entire team"}};
    Stack({.gap = 16}, [&] {
        FormRow(
            "project", "Project name", [&] { (void)Input("name", project); },
            {.description = "Shown on shared links."}
        );
        FormRow(
            "history", "Saved copies", [&] { (void)NumberInput("copies", copies, {.min = 1, .max = 10}); },
            {.description = "Keep up to ten backup versions."}
        );
        (void)SelectField(
            "access", "Project access", choices, access, {.description = "Choose who can open the link."}
        );
    });
}
