#include <ImGida/Forms.hpp>
#include <ImGida/Layout.hpp>
#include <ImGida/Typography.hpp>

void FormsSearchField() {
    using namespace ImGida;
    static std::string query = "Design";
    Stack([&] {
        (void)SearchField("filter", query, {.placeholder = "Find a project"});
        for (std::string_view name : {"Design system", "Design review", "Research", "Release notes"})
            if (name.find(query) != std::string_view::npos)
                Text(name);
    });
}
